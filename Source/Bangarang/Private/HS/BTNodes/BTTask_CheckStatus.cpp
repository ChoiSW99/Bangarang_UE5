// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_CheckStatus.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HS/BTNodes/BlackboardKeyObject.h"
#include "MW/MW_Character.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "MW/Weapon/WeaponBase.h"
#include "HS/Enemy/EnemyPlayer.h"
#include "MW/Components/StatusComponent.h"

UBTTask_CheckStatus::UBTTask_CheckStatus() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Check Status");
	// Tick 함수 호출 여부 지정
	bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_CheckStatus::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// AI Controller가 조종하고 있는 pawn을 형 변환
	AEnemyPlayer* me = Cast<AEnemyPlayer>(AICon->GetPawn());
	if (!me) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	// 체력이 일정 이하면
	if (me->StatusComp->Health <= 25.0f) {
		// 도망 활성화 및 기존 변수들 초기화
		blackboard->SetValueAsBool(ShouldRunawayKey.SelectedKeyName, true);
		blackboard->SetValueAsBool(ShouldEquipKey.SelectedKeyName, false);
		blackboard->SetValueAsBool(ShouldAttackKey.SelectedKeyName, false);

		return EBTNodeResult::Failed;
	}
	
	// 어떻게 공격할지 판단을 얘가 넣어주는게 나을 듯

	return EBTNodeResult::Succeeded;
}
