// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/StateComponent.h"
#include "MW/MW_Character.h"
#include "MW/PlayerAnimInstance.h"
#include "Net/UnrealNetwork.h"
#include "Bangarang.h"

// Sets default values for this component's properties
UStateComponent::UStateComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault (true);
	//bReplicates = true;

	// ...
}


// Called when the game starts
void UStateComponent::BeginPlay()
{
	Super::BeginPlay();
	MainState = EPlayerMainState::Idle;
	SubState  = EPlayerSubState::None;

	animInstance = Cast<UPlayerAnimInstance>(OwnerPlayer->GetMesh()->GetAnimInstance());


	// ...
	
}


// Called every frame
void UStateComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Red, FString::Printf(TEXT("Main : %d, Sub : %d"), MainState, SubState));
}

void UStateComponent::SetIdleState()
{
	ChangeMainState (EPlayerMainState::Idle);
	//animInstance->InitbCanJumpToNextCombo();
	animInstance->combo = 0;
}

void UStateComponent::SetMoveState()
{
	//PRINTLOG(Error, TEXT("Change to Move State"));
	ChangeMainState(EPlayerMainState::Move);
}

void UStateComponent::SetAttackState()
{
	ChangeMainState(EPlayerMainState::Attack);
}

void UStateComponent::SetDodgeState()
{
	ChangeMainState(EPlayerMainState::Dodge);
}

void UStateComponent::SetCastingState()
{
	ChangeMainState(EPlayerMainState::Casting);
}

void UStateComponent::SetHealingState()
{
	ChangeMainState(EPlayerMainState::Healing);
}

void UStateComponent::SetGroggyState()
{
	ChangeMainState(EPlayerMainState::Groggy);
}

void UStateComponent::SetNoneState()
{
	ChangeSubState(EPlayerSubState::None);
}

void UStateComponent::SetStunState()
{
	ChangeSubState(EPlayerSubState::Stun);
}

void UStateComponent::SetSlowState()
{
	ChangeSubState(EPlayerSubState::Slow);
}

void UStateComponent::SetBurnState()
{
	ChangeSubState(EPlayerSubState::Burn);
}

void UStateComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UStateComponent, MainState);
}

void UStateComponent::ChangeMainState(EPlayerMainState InState)
{
	EPlayerMainState prevState = MainState;

	LocalPredictiveStateChange(InState);
	
	if (OwnerPlayer->HasAuthority())
	{
		MainState = InState;
		OwnerPlayer->animInstance->SetAnimMainState(MainState);
		MulticastRPC_MainStateChanged (MainState);
	}
	else
	{
		ServerRPC_MainStateChanged (InState);
	}
}

void UStateComponent::ChangeSubState(EPlayerSubState InState)
{
	EPlayerSubState prevState = SubState;
	//if (prevState == InState) return;
	SubState = InState;
}

void UStateComponent::ServerRPC_MainStateChanged_Implementation(EPlayerMainState InState)
{
	if(!OwnerPlayer or !OwnerPlayer->animInstance) return;
	
	MainState = InState;
	OwnerPlayer->animInstance->SetAnimMainState(MainState);
	MulticastRPC_MainStateChanged(MainState);
}

void UStateComponent::MulticastRPC_MainStateChanged_Implementation(EPlayerMainState InState)
{
	if (!OwnerPlayer or !OwnerPlayer->animInstance) return;

	MainState = InState;
	OwnerPlayer->animInstance->SetAnimMainState(MainState);
}

void UStateComponent::OnRep_MainStateChanged()
{
	OwnerPlayer->animInstance->SetAnimMainState (GetMainState ());
}

void UStateComponent::LocalPredictiveStateChange(EPlayerMainState InState)
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		MainState = InState;
		OwnerPlayer->animInstance->SetAnimMainState (MainState);
	}
}
