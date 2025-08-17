// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_MoveAStar.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HS/Enemy/EnemyAStar.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HS/BTNodes/BlackboardKeyObject.h"
#include "Components/CapsuleComponent.h"
#include "Bangarang.h"
#include "MW/MW_Character.h"
#include "MW/Components/StateComponent.h"

UBTTask_MoveAStar::UBTTask_MoveAStar() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Move With A* Path");
	// Tick 함수 호출 여부 지정
	bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_MoveAStar::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// 그 AI Controller가 조종하고 있는 Pawn 받아오기
	ControlledCharacter = Cast<AMW_Character>(AICon->GetPawn());
	if (!ControlledCharacter) return EBTNodeResult::Failed;

	CharMoveComp = ControlledCharacter->GetCharacterMovement();
	if (!CharMoveComp) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	// Blackboard에서 경로 배열 받아오기
	UBlackboardKeyObject* PathObject = Cast<UBlackboardKeyObject>(blackboard->GetValueAsObject(MovePathKey.SelectedKeyName));
	if (!PathObject) return EBTNodeResult::Failed;

	Paths = PathObject->MovePaths;
	CurrentIndex = Paths.Num() - 1;

	ControlledCharacter->StateComp->SetMoveState();
	return EBTNodeResult::InProgress;
}

void UBTTask_MoveAStar::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) {
	// 캐릭터가 없거나(캐스팅 실패 포함)
	// 경로가 없으면 Fail (경로를 지나갈 때에는 index를 늘리기 때문에 빌 수가 없음)
	if (!ControlledCharacter || Paths.IsEmpty()) {
		ControlledCharacter->StateComp->SetIdleState();
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// index가 경로 개수를 넘어갔으면 도착했다는 뜻
	if (CurrentIndex <= 0) {
		// 도착했으니 이동을 중지하고
		CharMoveComp->StopMovementImmediately();
		// 경로를 전부 비워준 다음
		//Paths.Empty();
		ControlledCharacter->StateComp->SetIdleState();
		// Behavior Tree에 성공을 반환
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	FVector currentLocation = ControlledCharacter->GetActorLocation();
	FVector targetLocation = Paths[CurrentIndex];
	// Z축의 영향을 받으면 안 되기 때문에 FVector2D로 변환
	FVector2D toTarget = FVector2D(targetLocation - currentLocation);

	// 목표 위치 근처에 도달했을 경우
	if (toTarget.Size() < AcceptanceDistance) {
		CurrentIndex--;

		// 막힘 판정 타이머 초기화
		BlockedMovementTimer = 0.0f;
		PreviousLocation = currentLocation;
		return;
	}

	// FVector2D를 FVector로 다시 변환
	FVector dir = FVector(toTarget, 0.0f).GetSafeNormal();
	float speedMultiplier = blackboard->GetValueAsFloat(MoveSpeedMultiplierKey.SelectedKeyName);
	ControlledCharacter->AddMovementInput(dir, speedMultiplier);

	// 자연스러운 회전
	FRotator newRot = FMath::RInterpTo(ControlledCharacter->GetActorRotation(), dir.Rotation(), DeltaSeconds, 5.0f);
	ControlledCharacter->SetActorRotation(newRot);

	// 장애물 감지 로직, DistSquared를 사용해 최적화
	float movedDistance = FVector::DistSquared(currentLocation, PreviousLocation);

	// 일정 거리 이하로 움직였다면 무언가에 막힌 것
	if (movedDistance < FMath::Square(BlockedMovementThreshold)) {
		BlockedMovementTimer += DeltaSeconds;

		// 이동이 막힌 상황이 오래 지속되었다면
		if (BlockedMovementTimer >= BlockedMovementTime) {
			// Sweep으로 정말 막힌 건지 확인
			if (HasObstacleNearby()) {
				// 정말 막혔으면 이동을 멈추고 Failed를 반환해 경로 탐색부터 다시 시작하도록 유도
				CharMoveComp->StopMovementImmediately();
				Paths.Empty();
				ControlledCharacter->StateComp->SetIdleState();
				FinishLatentTask(OwnerComp, EBTNodeResult::Failed);

				return;
			}
			// 실제로는 그냥 엄청 느린 것일 뿐이니 Timer 초기화
			BlockedMovementTimer = 0.0f;
		}

		PreviousLocation = currentLocation;
		return;
	}
	
	// 일정 거리 이상 움직였으면 막힌 상태가 아님
	BlockedMovementTimer = 0.0f;
	PreviousLocation = currentLocation;
}

bool UBTTask_MoveAStar::HasObstacleBetweenNodes() {
	// Sweep에 사용하기 위한 정보를 가진 Capsule Component 받아오기
	UCapsuleComponent* capsuleComp = ControlledCharacter->GetCapsuleComponent();
	if (!capsuleComp) {
		PRINTERROR(TEXT("AI Character Doesn't Have Capsule Collider!"));

		return false;
	}

	// 현재 위치와 다음 셀 위치 계산
	// Paths[CurrentIndex] = 내가 다음으로 이동할 경로
	// 로직 상 start는 Paths[CurrentIndex - 1]과 거의 유사한 값을 갖게 됨
	FVector start = ControlledCharacter->GetActorLocation();
	FVector end = Paths[CurrentIndex];

	// Collision 설정
	FCollisionQueryParams params;
	params.AddIgnoredActor(ControlledCharacter);

	// Sweep에 사용할 Capsule 정보
	const float radius = capsuleComp->GetScaledCapsuleRadius();
	const float halfHeight = capsuleComp->GetScaledCapsuleHalfHeight();

	FHitResult hit;
	UWorld* world = ControlledCharacter->GetWorld();
	if (!world) return false;

	bool bHit = world->SweepSingleByChannel(hit, start, end, FQuat::Identity, ECC_Visibility,
											FCollisionShape::MakeCapsule(radius, halfHeight), params);

// #if WITH_EDITOR
// 	// 디버그용 시각화
// 	FColor color = bHit ? FColor::Red : FColor::Green;
// 	DrawDebugCapsule(world, end, halfHeight, radius, FQuat::Identity, color, false, 1.0f);
// 	DrawDebugLine(world, start, end, color, false, 1.0f, 0, 2.0f);
// #endif

	return bHit;
}

bool UBTTask_MoveAStar::HasObstacleNearby() {
	// Sweep에 사용하기 위한 정보를 가진 Capsule Component 받아오기
	UCapsuleComponent* capsuleComp = ControlledCharacter->GetCapsuleComponent();
	if (!capsuleComp) {
		PRINTERROR(TEXT("AI Character Doesn't Have Capsule Collider!"));

		return false;
	}

	// 막혔는지 아닌지를 탐지하기 위함이므로 플레이어 위치 주변만 Sweep
	FVector start = ControlledCharacter->GetActorLocation();
	FVector end = ControlledCharacter->GetActorLocation();

	// Collision 설정
	FCollisionQueryParams params;
	params.AddIgnoredActor(ControlledCharacter);

	// Sweep에 사용할 Capsule 정보
	const float radius = capsuleComp->GetScaledCapsuleRadius() * 1.5f;
	const float halfHeight = capsuleComp->GetScaledCapsuleHalfHeight();

	FHitResult hit;
	UWorld* world = ControlledCharacter->GetWorld();
	if (!world) return false;

	// 플레이어가 가진 Collider의 1.5배의 넓이로 Sweep 시도
	bool bHit = world->SweepSingleByChannel(hit, start, end, FQuat::Identity, ECC_Visibility,
											FCollisionShape::MakeCapsule(radius, halfHeight), params);

#if WITH_EDITOR
	// 디버그용 시각화
	FColor color = bHit ? FColor::Red : FColor::Green;
	DrawDebugCapsule(world, end, halfHeight, radius, FQuat::Identity, color, false, 1.0f);
	DrawDebugLine(world, start, end, color, false, 1.0f, 0, 2.0f);
#endif

	return bHit;
}
