// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_FindMagneticField.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameState/TeamBattleGameState.h"
#include "Bangarang.h"

UBTTask_FindMagneticField::UBTTask_FindMagneticField() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Find Magnetic Field");
}

EBTNodeResult::Type UBTTask_FindMagneticField::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// 그 AI Controller가 조종하고 있는 Pawn 받아오기
	ACharacter* ControlledCharacter = Cast<ACharacter>(AICon->GetPawn());
	if (!ControlledCharacter) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	ATeamBattleGameState* gameState = Cast<ATeamBattleGameState>(AICon->GetWorld()->GetGameState());
	// 자기장이 없는 경우 무작위로 이동
	if (!gameState) {
		PRINTWARNING(TEXT("AI Player Warning: There is no Magnetic Field."));

		FVector randPos = FVector(FMath::RandRange(-1.0, 1.0), FMath::RandRange(-1.0, 1.0), 0.0);
		randPos.Normalize();

		blackboard->SetValueAsVector(MoveDirectionKey.SelectedKeyName, randPos);
		blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, FVector::ZeroVector);
		return EBTNodeResult::Succeeded;
	}

	FVector centerPos = gameState->GetMagneticFieldCurrentCenter();
	float centerRadius = gameState->GetMagneticFieldCurrentRadius();

	FVector dir = centerPos - ControlledCharacter->GetActorLocation();
	dir.Z = 0.0;
	dir.Normalize();

	blackboard->SetValueAsVector(MoveDirectionKey.SelectedKeyName, dir);
	blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, centerPos);
	return EBTNodeResult::Succeeded;
}

