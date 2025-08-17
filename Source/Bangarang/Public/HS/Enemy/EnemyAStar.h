// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnemyAStar.generated.h"

// AStar 탐색에서 사용할 그리드 셀 구조체
USTRUCT()
struct FGridNode
{
    GENERATED_BODY()

    // 그리드에서의 셀 위치 (정수형 좌표)
    // FIntPoint: Math/IntPoint.h를 include해서 사용 가능, int32 자료형의 X와 Y로 이루어진 구조체
    FIntPoint GridPosition;

    // 실제 월드 위치
    FVector WorldLocation;

    // F, G, H 비용
    float GCost = 0.f;
    float HCost = 0.f;
    FORCEINLINE float FCost() const { return GCost + HCost; }

    // 경로 역추적용 부모 위치
    FIntPoint Parent;

    // 이동 가능 여부
    bool bIsWalkable = true;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UEnemyAStar : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEnemyAStar();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
    // Quick Access 구조, 이중 배열 대신 Map을 이용해 O(1)에 근접한 성능
    TMap<FIntPoint, FGridNode> NodeMap;

    // Capsule Collider의 지름으로 초기화
    UPROPERTY(VisibleAnywhere)
    float CellSize = 100.0f;
    float CellHeight = 100.0f;

    // 월드 좌표 -> 그리드 좌표 변환
    FORCEINLINE FIntPoint WorldToGrid(const FVector& WorldLocation) {
        return FIntPoint(FMath::RoundToInt(WorldLocation.X / CellSize), FMath::RoundToInt(WorldLocation.Y / CellSize));
    }

    // 그리드 좌표 -> 월드 좌표 변환
    FORCEINLINE FVector GridToWorld(const FIntPoint& GridPosition) {
        return FVector(GridPosition.X * CellSize + WorldOffset.X, GridPosition.Y * CellSize + WorldOffset.Y, me->GetActorLocation().Z);
    }

    // 그리드 변환 중 소실되는 좌표 오차값 기록
    FORCEINLINE void KeepOffset(const FVector& WorldLocation) {
        WorldOffset = FVector2D(FMath::Fmod(WorldLocation.X, CellSize), FMath::Fmod(WorldLocation.Y, CellSize));
    }

    // 노드 생성 또는 조회
    FGridNode& GetOrCreateNode(const FIntPoint& GridPos);
    FGridNode& GetOrCreateNode(const FIntPoint& GridPos, const FIntPoint& ParentPos, const FIntPoint& GoalPos);

    // 주변 8방향 이웃 노드 가져오기 (OutNeighbors에 담아서 반환하는 방식)
    void GetNeighbors(const FIntPoint& Current, const FIntPoint& Goal, TArray<FIntPoint>& OutNeighbors);

    // 이 위는 그리드랑 셀 관련 로직들
    // ====================================================================================================================
    // 이 아래부터는 길찾기 로직들

    // 휴리스틱 계산 (맨해튼 거리 사용)
    // 맨해튼 거리: 대각선 이동을 허용하지 않고 이동할 때의 거리
    FORCEINLINE float Heuristic(const FIntPoint& A, const FIntPoint& B) {
        return FMath::Abs(A.X - B.X) + FMath::Abs(A.Y - B.Y);
    }

    // A* 알고리즘 실행
    bool FindPath(const FVector& StartWorld, const FVector& GoalWorld, TArray<FVector>& OutPath);

    UFUNCTION(BlueprintCallable)
    bool CheckWalkable(const FVector& StartPos, const FVector& EndPos, AActor* Target = nullptr);
    UFUNCTION(BlueprintCallable)
    bool HasFloorBelow(const FVector& StartPos, const FVector& EndPos);

    bool IsValidNode(const FIntPoint& GridPos);

    FORCEINLINE void SetMaxNode(int32 NewMaxNumber) { MaxNodeNum = NewMaxNumber; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FSM")
	class APawn* me;

    // Node of A* grid, too many nodes will cause lag.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AStar")
    int32 MaxNodeNum = 12;

private:
    // 그리드 변환 중 소실되는 소수점 단위 오차
    FVector2D WorldOffset;

    void ReconstructPath(FIntPoint Current, TArray<FVector>& OutPath);

};
