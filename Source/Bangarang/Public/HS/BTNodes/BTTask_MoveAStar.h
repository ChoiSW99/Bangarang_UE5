// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_MoveAStar.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_MoveAStar : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_MoveAStar();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	// 움직일 경로 키, FindPath Task에서 계산을 담당함
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector MovePathKey;
	// Behaviour Tree에서 조절할 수 있는 이동속도 배율
	// CharacterMovement에서만 이동속도를 제어해서 따로 둠
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector MoveSpeedMultiplierKey;

	// 목표에 얼마나 가까워야 도착으로 간주할지
	UPROPERTY(EditAnywhere, Category = "Movement")
	float AcceptanceDistance = 50.0f;
	// 이 거리보다 적게 움직이면 막힌 상태로 간주, 경로 재탐색 준비
	UPROPERTY(EditAnywhere, Category = "Movement")
	float BlockedMovementThreshold = 10.0f;
	// 이 시간보다 길게 이동을 못 하는 경우 경로 재탐색
	UPROPERTY(EditAnywhere, Category = "Movement")
	float BlockedMovementTime = 0.4f;

private:
	// 경로를 담아둘 배열
	TArray<FVector> Paths;
	// 현재 이동 목표 인덱스
	int32 CurrentIndex;

	// 이동 전 위치, 현재 위치와 거리 비교에 사용됨
	FVector PreviousLocation;
	// 이동이 막힌 시간 타이머
	float BlockedMovementTimer = 0.0f;

	// 기본적으로 필요한 변수들, TickTask가 있기 때문에 전역으로 사용
	class AMW_Character* ControlledCharacter;
	AAIController* AICon;
	UBlackboardComponent* blackboard;
	class UCharacterMovementComponent* CharMoveComp;

	// 두 노드 사이에 장애물이 있는지 확인하는 함수
	// 중간에 장애물이 끼어드는 경우를 방지함
	bool HasObstacleBetweenNodes();

	bool HasObstacleNearby();
};
