// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/MW_Character.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyPlayer.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API AEnemyPlayer : public AMW_Character
{
	GENERATED_BODY()
	
public:
    AEnemyPlayer();

protected:
    virtual void BeginPlay() override;

    virtual void PossessedBy(AController* NewController) override;

    // AI Sight에서 사용할 눈 위치를 받아오는 함수 (참조라서 바로 Set 처리도 가능)
    virtual void GetActorEyesViewPoint(FVector& Location, FRotator& Rotation) const override;

    // Sight 감지 시 호출될 델리게이트 함수
    UFUNCTION()
    void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

    // 눈 높이 조절값
    UPROPERTY(EditDefaultsOnly, Category = "Sight")
    float EyeHeightOffset = -20.0f;

    // Actor 배열을 보관하고 있는 Blackboard Key 이름
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Blackboard")
    FName TargetActorsKey = "TargetActors";

public:
    FORCEINLINE class UEnemyAStar* GetAStarComp() const { return AStarComp; }

    UFUNCTION(BlueprintCallable)
    void SetIdleStateByBlueprint();
    UFUNCTION(BlueprintCallable)
    void SetMoveStateByBlueprint();

private:
    // A* 길 찾기 알고리즘 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
    class UEnemyAStar* AStarComp;
	// Perception 컴포넌트 (감각을 담당)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
    class UAIPerceptionComponent* AIPerception;
    // Sight 설정 구성 요소
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
    class UAISenseConfig_Sight* SightConfig;
    // 시야에 들어온 액터들을 담을 커스텀 UObject 변수
    UPROPERTY()
    class UBlackboardKeyObject* TargetActorsObject;
};
