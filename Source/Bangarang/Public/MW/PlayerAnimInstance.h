// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Components/StateComponent.h"
#include "Weapon/WeaponBase.h"

#include "PlayerAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

	virtual void NativeBeginPlay () override;
	virtual void NativeUpdateAnimation (float DeltaSeconds) override;

public:
	
	class AMW_Character* player;

	UPROPERTY(BlueprintReadOnly, Category = "PlayerState", ReplicatedUsing = "OnRep_AnimMainStateChanged")
	EPlayerMainState AnimMainState;

	UPROPERTY(BlueprintReadOnly, Category = "PlayerState")
	EPlayerSubState AnimSubState;

	UPROPERTY(BlueprintReadOnly, Category = "PlayerState", ReplicatedUsing = "OnRep_AnimWeaponTypeChanged")
	EWeaponType AnimWeaponType;

	FORCEINLINE void SetAnimMainState(EPlayerMainState InState) { AnimMainState = InState;	}
	FORCEINLINE void SetAnimWeaponType(EWeaponType InType) {AnimWeaponType = InType; }


	int32 combo = 0;

private:
	UFUNCTION()
	void AnimNotify_OnDieEnd();

	UFUNCTION()
	void AnimNotify_DodgeEnd();

	UFUNCTION()
	void AnimNotify_AttEnd();

	UFUNCTION()
	void AnimNotify_NextCombo();

	UFUNCTION()
	void AnimNotify_GloveJumpAtt();

	UFUNCTION()
	void AnimNotify_GloveLaunch();

	UFUNCTION()
	void AnimNotify_GloveSkillEnd();

	UFUNCTION()
	void AnimNotify_GloveSkill1Hit();
	

	UFUNCTION()
	void AnimNotify_HammerSkill1Hit();
	
	
	
	UFUNCTION()
	void AnimNotify_HammerSkill2Hit();


	FVector playerForwardVector;
	FVector playerPos;

	void LerpPos();

	FTimerHandle TimerHandle;
	float elapedTime = 0.f;

	TArray<AActor*> IgnoreActor;

	TArray<AActor*> DetactActors;

	UFUNCTION()
	void OnRep_AnimMainStateChanged();

	UFUNCTION()
	void OnRep_AnimWeaponTypeChanged();



public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


	
};
