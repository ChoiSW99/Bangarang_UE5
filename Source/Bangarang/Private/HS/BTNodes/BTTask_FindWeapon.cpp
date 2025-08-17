// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_FindWeapon.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "MW/Weapon/WeaponBase.h"
#include "Engine/OverlapResult.h"
#include "HS/BTNodes/BlackboardKeyObject.h"

UBTTask_FindWeapon::UBTTask_FindWeapon() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Find Nearest Weapon");
	// Tick 함수 호출 여부 지정
	bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_FindWeapon::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// 그 AI Controller가 조종하고 있는 Pawn 받아오기
	APawn* controlledPawn = AICon->GetPawn();
	if (!controlledPawn) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	// 배열을 보관하는 커스텀 UObject 받아오기
	UBlackboardKeyObject* blackboardObject = Cast<UBlackboardKeyObject>(blackboard->GetValueAsObject(ActorArrayKey.SelectedKeyName));
	if (!blackboardObject) return EBTNodeResult::Failed;

	// 배열 받아오고 안 비어있는지 확인
	const TArray<AActor*> actorArray = blackboardObject->TargetActors;
	if (actorArray.IsEmpty()) return EBTNodeResult::Failed;

	// 최소 거리를 float의 최댓값으로 초기화
	float minDist = TNumericLimits<float>::Max();
	AWeaponBase* nearestWeapon = nullptr;

	// foreach로 순회하면서 가장 가까운 무기 탐색
	for (AActor* actor : actorArray) {
		if (!actor || !IsValid(actor)) continue;

		// AI와의 거리 계산인데 Squared로 계산하면 제곱근 연산이 빠져서 최적화가 됨
		float distSquared = FVector::DistSquared(controlledPawn->GetActorLocation(), actor->GetActorLocation());

		// 최소 거리보다 가까운 거리에 있으면
		if (distSquared < minDist) {
			AWeaponBase* weapon = Cast<AWeaponBase>(actor);

			if (!weapon) continue;

			// 최소 거리 갱신하고 탐색한 무기 기록
			minDist = distSquared;
			nearestWeapon = weapon;
		}
	}

	// 만약 무기가 없으면 return failed
	// Service에서 이미 무기 없으면 이 분기로 못 넘어오게 하고 있을 텐데,
	// 약간 로직 갈아엎고 하느라 확신이 안 서서 일단 냅둠
	if (!nearestWeapon || !IsValid(nearestWeapon)) return EBTNodeResult::Failed;

	// Blackboard에 탐색한 무기를 저장한다.
	blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, nearestWeapon->GetActorLocation());
	return EBTNodeResult::Succeeded;

	/*
	* 이전 사용 로직들 나중에 볼 수도 있을 것 같아서 남겨둠
	
	// Blackboard Key Selector를 이용해서 Blackboard에 들어있는 값을 받아온다.
	float searchRadius = blackboard->GetValueAsFloat(SearchRadiusKey.SelectedKeyName);
	FVector searchOrigin = controlledPawn->GetActorLocation();

	// 임시 Sphere Collider를 만들어서 Search Radius 거리에 있는 무기 탐색
	FCollisionShape sphereShape = FCollisionShape::MakeSphere(searchRadius);
	TArray<FOverlapResult> overlapResults;

	FCollisionQueryParams params;
	params.AddIgnoredActor(controlledPawn);

	DrawDebugSphere(GetWorld(), searchOrigin, searchRadius, 12, FColor::Magenta, false, 60.0f);
	bool bHit = GetWorld()->OverlapMultiByChannel(overlapResults, searchOrigin, FQuat::Identity, ECC_Visibility, sphereShape, params);

	// 탐지된 게 없으면 실패
	if (!bHit) return EBTNodeResult::Failed;

	// 최소 거리를 최대치로 초기화
	float minDist = TNumericLimits<float>::Max();
	AWeaponBase* nearestWeapon = nullptr;

	for (const FOverlapResult& result : overlapResults) {
		AActor* actor = result.GetActor();
		if (!actor) continue;

		// 거리 계산인데 Sqaured로 계산하면 제곱근 연산이 빠져서 최적화가 됨
		float distSquared = FVector::DistSquared(searchOrigin, actor->GetActorLocation());

		// 최소 거리보다 가까운 거리에 있으면
		if (distSquared < minDist) {
			AWeaponBase* weapon = Cast<AWeaponBase>(actor);

			if (!weapon) continue;

			// 최소 거리 갱신하고 탐색한 무기 기록
			minDist = distSquared;
			nearestWeapon = weapon;
		}
	}

	if (!nearestWeapon) return EBTNodeResult::Failed;

	// Blackboard에 탐색한 무기를 저장한다.
	blackboard->SetValueAsObject(TargetWeaponKey.SelectedKeyName, nearestWeapon);
	return EBTNodeResult::Succeeded;
	*/
}
