// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_EquipWeapon.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "MW/MW_Character.h"
#include "MW/Components/EquipComponent.h"

UBTTask_EquipWeapon::UBTTask_EquipWeapon() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Equip Weapon");
	// Tick 함수 호출 여부 지정
	bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_EquipWeapon::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	// AI Controller가 조종하고 있는 Pawn을 플레이어 캐릭터로 형 변환
	AMW_Character* controlledCharacter = Cast<AMW_Character>(AICon->GetPawn());
	if (!controlledCharacter) return EBTNodeResult::Failed;

	controlledCharacter->EquipComp->ToggleEquip();
	bool bIsEquipped = controlledCharacter->EquipComp->bIsEquip;

	blackboard->SetValueAsBool(ShouldEquipKey.SelectedKeyName, !bIsEquipped);
	return EBTNodeResult::Succeeded;
}
