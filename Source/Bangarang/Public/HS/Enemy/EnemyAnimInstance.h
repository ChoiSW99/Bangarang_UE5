// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "NeutralFSM.h"
#include "EnemyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UEnemyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FSM")
	ENeutralState animState = ENeutralState::Idle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FSM")
	bool bIsRoaring = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FSM")
	bool bCanAttack = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FSM")
	bool bIsAttacked = false;

protected:
	UFUNCTION()
	void AnimNotify_OnRoarEnd();
	UFUNCTION()
	void AnimNotify_OnAttackEvent();
	UFUNCTION()
	void AnimNotify_OnAttackEnd();

private:
	UPROPERTY()
	class AEnemyNeutral* me;
	UPROPERTY()
	class UNeutralFSM* fsm;
};
