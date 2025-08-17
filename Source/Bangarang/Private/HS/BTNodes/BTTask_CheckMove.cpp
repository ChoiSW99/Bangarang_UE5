// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_CheckMove.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_CheckMove::UBTTask_CheckMove() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Check Move or Not");
	// Tick 함수 호출 여부 지정
	bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_CheckMove::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	APawn* me = AICon->GetPawn();
	if (!me) return EBTNodeResult::Failed;

	UBlackboardComponent* blackboard = AICon->GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	FVector targetLocation = blackboard->GetValueAsVector(TargetLocationKey.SelectedKeyName);

	// 충분한 거리만큼 이동했으면 더 이상 이동할 필요가 없음
	if (FVector::DistSquared(me->GetActorLocation(), targetLocation) <= MoveAcceptanceDistance * MoveAcceptanceDistance)
		return EBTNodeResult::Failed;

	return EBTNodeResult::Succeeded;
}
