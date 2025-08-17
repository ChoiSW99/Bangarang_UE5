// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CheckSight.generated.h"

class AMW_Character;

/**
 * 
 */
UCLASS()
class BANGARANG_API UBTService_CheckSight : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTService_CheckSight();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	// 시야에 감지된 Actor 배열을 보관하고 있는 Blackboard Key
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorsKey;
	// 공격할 때 사용하는 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorKey;
	// 도망칠 때 사용할 플레이어 마지막 위치 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector EnemyLastPositionKey;
	// 도망칠 때 사용할 초기 도망 위치 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetLocationKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ShouldRunawayKey;
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ShouldAttackKey;
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ShouldEquipKey;

	// 플레이어들의 상태를 판단하는 함수
	// 가장 좋은 상태의 플레이어와 약한 상태의 플레이어를 보관
	void CheckPlayerStatus(UBehaviorTreeComponent& OwnerComp, AMW_Character* Current, AMW_Character*& Weakest, AMW_Character*& Strongest);

	// 더 가까이 있는 플레이어를 반환하는 함수
	// CheckPlayerStatus()에서 호출됨
	AMW_Character* FindCloserPlayer(UBehaviorTreeComponent& OwnerComp, AMW_Character* Player1, AMW_Character* Player2);

	bool IsInDanger(UBehaviorTreeComponent& OwnerComp, const AMW_Character* StrongestPlayer);
};
