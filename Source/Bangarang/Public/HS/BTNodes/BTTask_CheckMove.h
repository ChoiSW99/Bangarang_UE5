// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CheckMove.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTTask_CheckMove : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_CheckMove();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

	// 이동 확인할 위치 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetLocationKey;
	// 어느 정도 가까워야 이동 안 해도 되는지 확인할 변수
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	float MoveAcceptanceDistance = 50.0f;
};
