// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindPath.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_FindPath : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_FindPath();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

	// 목표 지점이 기록된 Blackboard Key
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetLocationKey;
	// 찾은 경로를 기록할 Blackboard Key
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector MovePathKey;
};
