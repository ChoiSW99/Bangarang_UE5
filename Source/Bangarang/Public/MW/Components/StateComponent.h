// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputBaseComponent.h"
#include "StateComponent.generated.h"

UENUM(BlueprintType)
enum class EPlayerMainState : uint8
{
	Idle = 0	UMETA(DisplayName = "Idle"),
	Move		UMETA(DisplayName = "Move"),
	Attack		UMETA(DisplayName = "Attack"),
	Dodge		UMETA(DisplayName = "Dodge"),
	Casting		UMETA(DisplayName = "Casting"),
	Healing		UMETA(DisplayName = "Healing"),
	Groggy		UMETA(DisplayName = "Groggy"),
	Max
};

UENUM(BlueprintType)
enum class EPlayerSubState : uint8
{
	None = 0	UMETA(DisplayName = "None"),
	Stun		UMETA(DisplayName = "Stun"),
	Slow		UMETA(DisplayName = "Slow"),
	Burn		UMETA(DisplayName = "Burn"),
	Max
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UStateComponent : public UInputBaseComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStateComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	FORCEINLINE EPlayerMainState GetMainState() { return MainState; }
	FORCEINLINE EPlayerSubState GetSubState() { return SubState; }

	FORCEINLINE bool IsIdleState() { return MainState == EPlayerMainState::Idle; }
	FORCEINLINE bool IsMoveState() { return MainState == EPlayerMainState::Move; }
	FORCEINLINE bool IsAttackState() { return MainState == EPlayerMainState::Attack; }
	FORCEINLINE bool IsDodgeState() { return MainState == EPlayerMainState::Dodge; }
	FORCEINLINE bool IsCastingState() { return MainState == EPlayerMainState::Casting; }
	FORCEINLINE bool IsHealingState() { return MainState == EPlayerMainState::Healing; }
	FORCEINLINE bool IsGroggyState() { return MainState == EPlayerMainState::Groggy; }

	FORCEINLINE bool IsNoneState() { return SubState == EPlayerSubState::None; }
	FORCEINLINE bool IsStunState() { return SubState == EPlayerSubState::Stun; }
	FORCEINLINE bool IsSlowState() { return SubState == EPlayerSubState::Slow; }
	FORCEINLINE bool IsBurnState() { return SubState == EPlayerSubState::Burn; }

public:
	void SetIdleState();
	void SetMoveState();
	void SetAttackState();
	void SetDodgeState();
	void SetCastingState();
	void SetHealingState();
	void SetGroggyState();

	void SetNoneState();
	void SetStunState();
	void SetSlowState();
	void SetBurnState();

	virtual void GetLifetimeReplicatedProps (TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	void ChangeMainState(EPlayerMainState InState);
	void ChangeSubState(EPlayerSubState InState);

	//UPROPERTY(ReplicatedUsing = "OnRep_MainStateChanged")
	UPROPERTY(Replicated, VisibleAnywhere, meta = (AllowPrivateAccess = true))
	EPlayerMainState MainState;

	UFUNCTION(Server, Reliable)
	void ServerRPC_MainStateChanged(EPlayerMainState InState);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_MainStateChanged(EPlayerMainState InState);

	UFUNCTION()
	void OnRep_MainStateChanged();

	EPlayerSubState SubState;

	class UPlayerAnimInstance* animInstance;
	
	void LocalPredictiveStateChange(EPlayerMainState InState);
};
