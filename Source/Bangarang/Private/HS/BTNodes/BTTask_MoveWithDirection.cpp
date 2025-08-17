// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_MoveWithDirection.h"
#include "AIController.h"
#include "HS/Enemy/EnemyPlayer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HS/Enemy/EnemyAStar.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MW/Components/StateComponent.h"

UBTTask_MoveWithDirection::UBTTask_MoveWithDirection() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Move With Direction");
	// Tick 함수 호출 여부 지정
	bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_MoveWithDirection::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	Me = Cast<AEnemyPlayer>(AICon->GetPawn());
	if (!Me) return EBTNodeResult::Failed;

	Blackboard = AICon->GetBlackboardComponent();
	if (!Blackboard) return EBTNodeResult::Failed;

	AddRandomMoveTime();
	AddRandomCheckTime();

	Me->StateComp->SetMoveState();
	return EBTNodeResult::InProgress;
}

void UBTTask_MoveWithDirection::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) {
	CheckTimer += DeltaSeconds;

	if (CheckTimer >= CheckTime) {
		FVector nextPos = Me->GetActorForwardVector() * Me->GetCapsuleComponent()->GetScaledCapsuleRadius() * 2;
		FVector startPos = Me->GetActorLocation() + nextPos;
		FVector endPos = startPos;
		endPos.Z -= 1000.0f;

		// 1. 전방에 바닥 없으면 return failed
		if (!Me->GetAStarComp()->HasFloorBelow(startPos, endPos)) {
			Me->StateComp->SetIdleState();
			FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
			return;
		}

		CheckTimer = 0.0f;
	}

	MoveTimer += DeltaSeconds;

	// 2. 이동 시간 다 채웠으면 return succeeded
	if (MoveTimer >= MoveTime) {
		MoveTimer = 0.0f;

		Me->StateComp->SetIdleState();
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	FVector targetPos = Blackboard->GetValueAsVector(TargetLocationKey.SelectedKeyName);

	// 3. 이동 다 했으면 return succeeded
	if (FVector::DistSquared(Me->GetActorLocation(), targetPos) <= MoveAcceptanceDistance) {
		Me->StateComp->SetIdleState();
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	// 4. 이동 완료가 안 됐는데 바닥도 있으면 마저 이동
	FVector moveDir = Blackboard->GetValueAsVector(MoveDirectionKey.SelectedKeyName);
	float moveSpeed = Me->GetCharacterMovement()->GetMaxSpeed();

	Me->AddMovementInput(moveDir, moveSpeed);
}

void UBTTask_MoveWithDirection::AddRandomMoveTime() {
	float randTime = FMath::RandRange(-0.5f, 0.5f);

	MoveTime += randTime;
}

void UBTTask_MoveWithDirection::AddRandomCheckTime() {
	float randOffset = CheckTime * 0.05f;
	float randTime = FMath::RandRange(-randOffset, randOffset);

	CheckTime += randTime;
}