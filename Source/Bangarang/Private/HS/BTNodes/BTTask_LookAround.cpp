// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_LookAround.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Bangarang.h"

UBTTask_LookAround::UBTTask_LookAround() {
	bNotifyTick = true;
	NodeName = TEXT("Look Around");
}

EBTNodeResult::Type UBTTask_LookAround::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	ControlledCharacter = Cast<ACharacter>(AICon->GetPawn());
	if (!ControlledCharacter) return EBTNodeResult::Failed;

	Blackboard = AICon->GetBlackboardComponent();
	if (!Blackboard) return EBTNodeResult::Failed;

	SpeedMultiplier = Blackboard->GetValueAsFloat(MoveSpeedMultiplierKey.SelectedKeyName);

	InitialForward = Blackboard->GetValueAsVector(InitialBackDirectionKey.SelectedKeyName);
	if (InitialForward.IsNearlyZero()) {
		InitialForward = ControlledCharacter->GetActorForwardVector();
		InitialForward.Z = 0.0;
		InitialForward.Normalize();

		Blackboard->SetValueAsVector(InitialBackDirectionKey.SelectedKeyName, InitialForward);
	}

	PRINTLOG(Log, TEXT("Initial Forward Vector: X = %f, Y = %f)"), InitialForward.X, InitialForward.Y);

	float angle = bIsLeft ? -TurnAngle : TurnAngle;
	TurnDirection = InitialForward.RotateAngleAxis(angle, ControlledCharacter->GetActorUpVector());
	TurnDirection.Z = 0.0;
	TurnDirection.Normalize();

	PRINTLOG(Log, TEXT("Turn Direction: X = %f, Y = %f)"), TurnDirection.X, TurnDirection.Y);

	return EBTNodeResult::InProgress;
}

void UBTTask_LookAround::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) {
	if (!AICon || !ControlledCharacter) {
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// 만약 적 관측 위치가 초기화되어 있지 않다면 회전 중에 위험한 적을 다시 발견한 것
	if (!Blackboard->GetValueAsVector(EnemyLastPositionKey.SelectedKeyName).IsNearlyZero()) {
		PRINTLOG(Log, TEXT("Enemy Found Again"));

		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	FVector currentDirection = ControlledCharacter->GetActorForwardVector();
	currentDirection.Z = 0.0;
	currentDirection.Normalize();

	PRINTLOG(Log, TEXT("Initial Direction: X = %f, Y = %f"), InitialForward.X, InitialForward.Y);
	PRINTLOG(Log, TEXT("Current Direction: X = %f, Y = %f"), currentDirection.X, currentDirection.Y);

	float crossZ = FVector::CrossProduct(InitialForward, currentDirection).Z;

	if ((bIsLeft && crossZ < 0) || (!bIsLeft && crossZ > 0)) {
		PRINTERROR(TEXT("ERROR: Incorrect Turn"));

		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	float dotCos = FVector::DotProduct(InitialForward, currentDirection);
	float dotThreshold = FMath::Cos(FMath::DegreesToRadians(TurnAngle - AcceptanceAngleOffset));

	PRINTLOG(Log, TEXT("dotCos: %f, threshold: %f"), dotCos, dotThreshold);

	// 원래 방향 벡터와 겹치면 1이니, 작아질 수록 회전을 더 했다는 의미
	// 따라서 오차 각도를 cos으로 변환한 것보다 작아지면 원하는 만큼 회전을 수행했다고 판단할 수 있음	
	if (dotCos <= dotThreshold) {
		// 우측 회전까지 완료했는데도 적을 발견하지 못 했다면 더 이상 도망치지 않아도 됨
		if (bIsLeft == false) {
			Blackboard->SetValueAsBool(ShouldRunawayKey.SelectedKeyName, false);
			Blackboard->SetValueAsVector(InitialBackDirectionKey.SelectedKeyName, FVector::ZeroVector);
		}

		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	ControlledCharacter->AddMovementInput(TurnDirection, SpeedMultiplier);
}
