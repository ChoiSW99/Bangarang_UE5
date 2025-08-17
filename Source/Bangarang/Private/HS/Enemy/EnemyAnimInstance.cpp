// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/EnemyAnimInstance.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "Bangarang.h"

void UEnemyAnimInstance::NativeInitializeAnimation() {
	me = Cast<AEnemyNeutral>(TryGetPawnOwner());

	if (!me) {
		PRINTERROR(TEXT("Class Error: me Should Be Neutral Enemy"));
		return;
	}

	fsm = me->FindComponentByClass<UNeutralFSM>();

	if (!fsm) {
		PRINTERROR(TEXT("Component Error: me Doesn't Have FSM Component"));
	}
}

void UEnemyAnimInstance::NativeUpdateAnimation(float DeltaSeconds) {
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!fsm) return;

	animState = fsm->GetCurrentState();
}

void UEnemyAnimInstance::AnimNotify_OnRoarEnd() {
	if (!me->HasAuthority()) return;

	fsm->Multicast_SetRoar(false);
	//bIsRoaring = false;
}

void UEnemyAnimInstance::AnimNotify_OnAttackEvent() {
	if (!me->HasAuthority()) return;

	me->AttackTarget();
}

void UEnemyAnimInstance::AnimNotify_OnAttackEnd() {
	if (!me->HasAuthority()) return;

	fsm->Multicast_SetAttack(false);
	//bCanAttack = false;
}
