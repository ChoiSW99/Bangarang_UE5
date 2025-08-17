// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_EquipWeapon.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_EquipWeapon : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_EquipWeapon();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ShouldEquipKey;
};
