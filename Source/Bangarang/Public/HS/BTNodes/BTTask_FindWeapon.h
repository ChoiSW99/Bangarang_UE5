// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindWeapon.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_FindWeapon : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_FindWeapon();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

	// AI Sight에서 탐지한 Actor 배열
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ActorArrayKey;
	// 찾은 무기를 담아둘 Blackboard Key 변수
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetLocationKey;
};
