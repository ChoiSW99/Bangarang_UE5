// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CheckObstacle.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTService_CheckObstacle : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTService_CheckObstacle();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	// LineTrace의 도착점이 될 상대
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorKey;
	// 장애물 확인 결과값을 저장할 Blackboard Key
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector HasObstacleKey;
};
