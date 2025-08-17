// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_MoveWithDirection.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_MoveWithDirection : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_MoveWithDirection();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector MoveDirectionKey;
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetLocationKey;

	// 이동 오차 허용 값
	UPROPERTY(EditAnywhere)
	float MoveAcceptanceDistance = 5.0f;
	// Has ~0.5s Random Offset
	UPROPERTY(EditAnywhere)
	float MoveTime = 1.5f;
	// Has 5% Random Offset
	UPROPERTY(EditAnywhere)
	float CheckTime = 0.2f;

private:
	float MoveTimer = 0.0f;
	float CheckTimer = 0.0f;

	UPROPERTY()
	class AAIController* AICon;
	UPROPERTY()
	class AEnemyPlayer* Me;
	UPROPERTY()
	class UBlackboardComponent* Blackboard;

	void AddRandomMoveTime();
	void AddRandomCheckTime();
};
