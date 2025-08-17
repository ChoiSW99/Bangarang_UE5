// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_AttackTarget.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "MW/MW_Character.h"
#include "MW/Components/AttackComponent.h"

UBTTask_AttackTarget::UBTTask_AttackTarget() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Attack Target");
	// Tick 함수 호출 여부 지정
	bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_AttackTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// AI Controller가 조종하고 있는 pawn을 형 변환
	AMW_Character* me = Cast<AMW_Character>(AICon->GetPawn());
	if (!me) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	// Blackboard에서 값을 받아와서 actor로 형 변환
	AActor* target = Cast<AActor>(blackboard->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (!target) return EBTNodeResult::Failed;

	me->AttackComp->DoNormalAtt();

	blackboard->SetValueAsBool(ShouldAttackKey.SelectedKeyName, false);
	return EBTNodeResult::Succeeded;
}
