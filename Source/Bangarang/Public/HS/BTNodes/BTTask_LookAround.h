// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_LookAround.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_LookAround : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_LookAround();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

protected:
	// 좌우측 회전 목표 각도 (양수여야 함)
	UPROPERTY(EditAnywhere, Category = "Turn")
	float TurnAngle = 30.0f;
	// 허용할 오차 각도
	UPROPERTY(EditAnywhere, Category = "Turn")
	float AcceptanceAngleOffset = 5.0f;
	// 어느 방향으로 회전할지
	UPROPERTY(EditAnywhere, Category = "Turn")
	bool bIsLeft = true;

	// 이동속도 배율
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector MoveSpeedMultiplierKey;
	// 적의 마지막 위치 (Zero Vector면 시야에 적이 없음)
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector EnemyLastPositionKey;
	// 초기 뒤쪽 방향
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector InitialBackDirectionKey;
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ShouldRunawayKey;

private: // TickTask에서 계속 사용할 변수들
	UPROPERTY()
	AAIController* AICon;
	UPROPERTY()
	ACharacter* ControlledCharacter;
	UPROPERTY()
	UBlackboardComponent* Blackboard;
	float SpeedMultiplier;

	// 기존 위치의 앞 방향 벡터
	FVector InitialForward;
	// 회전할 때 쓰는 방향 벡터
	FVector TurnDirection;
};
