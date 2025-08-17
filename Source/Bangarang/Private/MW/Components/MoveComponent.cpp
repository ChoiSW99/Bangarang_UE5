// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/MoveComponent.h"

#include "Bangarang.h"
#include "../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h"
#include "MW/MW_Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MW/Components/StateComponent.h"
#include "MW/Components/MontageComponent.h"
#include "MW/PlayerAnimInstance.h"
#include "Net/UnrealNetwork.h"

// Sets default values for this component's properties
UMoveComponent::UMoveComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	
}


// Called when the game starts
void UMoveComponent::BeginPlay()
{
	Super::BeginPlay();

	MoveComp = OwnerPlayer->GetCharacterMovement ();
	animInstance = Cast<UPlayerAnimInstance>(OwnerPlayer->GetMesh ()->GetAnimInstance ());
}


// Called every frame
void UMoveComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	Direction = FTransform(OwnerPlayer->GetControlRotation()).TransformVector (Direction);
	OwnerPlayer->AddMovementInput (Direction);
	Direction = FVector::ZeroVector;

	if (GetWorld()->GetTimerManager().IsTimerActive(DodgeCoolDownTimerHandle))
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Yellow, FString::Printf(TEXT("LeftTime: %.2f"), GetWorld()->GetTimerManager().GetTimerRemaining(DodgeCoolDownTimerHandle)));
	}
	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Yellow, FString::Printf(TEXT("Dodge cooldown state updated: %s"), bCanUseDodge ? TEXT("Ready") : TEXT("On Cooldown")));

	UpdateDodgeLeftCoolDown();
}

void UMoveComponent::SetupInputBinding(class UEnhancedInputComponent* Input)
{
	Super::SetupInputBinding(Input);

	Input->BindAction(IA_Move, ETriggerEvent::Triggered, this, &UMoveComponent::Move);
	Input->BindAction(IA_Dodge, ETriggerEvent::Started, this, & UMoveComponent::Dodge);
	Input->BindAction(IA_Move, ETriggerEvent::Completed,this, &UMoveComponent::Stop);
}

void UMoveComponent::Move(const struct FInputActionValue& values)
{
	//if (OwnerPlayer->animInstance->IsAnyMontagePlaying()) return;
	if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Casting) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Attack) return;
	PRINTLOG(Warning, TEXT("State : %d"), (int)OwnerPlayer->StateComp->GetMainState());

	FVector2D input = values.Get<FVector2D>();
	
	Direction.X = input.X;
	Direction.Y = input.Y;

	LocalPredictiveMove ();

	if (OwnerPlayer->HasAuthority())
	{
		MulticastRPC_UpdateMovement(Direction);
	}
	else
	{
		ServerRPC_UpdateMovement (Direction);
	}

}

void UMoveComponent::LocalPredictiveMove()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetMoveState ();
	}
}

void UMoveComponent::ServerRPC_UpdateMovement_Implementation(const FVector& NewDirection)
{
	Direction = NewDirection;
	OwnerPlayer->StateComp->SetMoveState();

	MulticastRPC_UpdateMovement (Direction);
}

void UMoveComponent::MulticastRPC_UpdateMovement_Implementation(const FVector& NewDirection)
{
	Direction = NewDirection;
	OwnerPlayer->StateComp->SetMoveState();
}

void UMoveComponent::Dodge(const struct FInputActionValue& value)
{
	//OwnerPlayer->LaunchCharacter (OwnerPlayer->GetActorForwardVector () * launchPower, true, false);
	if (OwnerPlayer->StateComp->GetSubState () == EPlayerSubState::Stun) return;
	if (OwnerPlayer->StateComp->GetMainState () == EPlayerMainState::Casting) return;

	if (!bCanUseDodge) return;

	LocalPredictiveDodge ();

	if (OwnerPlayer->HasAuthority())
	{
		OwnerPlayer->StateComp->SetDodgeState();

		if (bCanUseDodge)
		{
			bCanUseDodge = false;
			UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), DodgeCoolTime);
			GetWorld()->GetTimerManager().SetTimer(
				DodgeCoolDownTimerHandle,
				this,
				&UMoveComponent::OnDodgeCoolDownFinished,
				DodgeCoolTime,
				false
			);
		}


		MulticastRPC_PlayDodge();
	}
	else
	{
		ServerRPC_PlayDodge ();
	}
}

void UMoveComponent::LocalPredictiveDodge()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetDodgeState();
		OwnerPlayer->MontageComp->PlayDodgeMontage ();
	}
}

void UMoveComponent::ServerRPC_PlayDodge_Implementation()
{
	OwnerPlayer->StateComp->SetDodgeState();

	if (bCanUseDodge)
	{
		bCanUseDodge = false;
		UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), DodgeCoolTime);
		GetWorld()->GetTimerManager().SetTimer(
			DodgeCoolDownTimerHandle,
			this,
			&UMoveComponent::OnDodgeCoolDownFinished,
			DodgeCoolTime,
			false
		);
	}

	MulticastRPC_PlayDodge ();
}

void UMoveComponent::MulticastRPC_PlayDodge_Implementation()
{
	OwnerPlayer->StateComp->SetDodgeState();
	OwnerPlayer->MontageComp->PlayDodgeMontage();
}

void UMoveComponent::Stop()
{
	if (OwnerPlayer->StateComp->GetMainState() != EPlayerMainState::Move) return;
	OwnerPlayer->StateComp->SetIdleState ();
}

void UMoveComponent::OnRep_CanUseDodge()
{
	UE_LOG(LogTemp, Log, TEXT("Dodge cooldown state updated: %s"), bCanUseDodge ? TEXT("Ready") : TEXT("On Cooldown"));
}


void UMoveComponent::OnDodgeCoolDownFinished()
{
	bCanUseDodge = true;
}

void UMoveComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UMoveComponent, bCanUseDodge);
	DOREPLIFETIME(UMoveComponent, LeftDogdeCoolDown);
}

float UMoveComponent::UpdateDodgeLeftCoolDown()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(DodgeCoolDownTimerHandle))
	{
		LeftDogdeCoolDown = GetWorld()->GetTimerManager().GetTimerRemaining(DodgeCoolDownTimerHandle); 
		return LeftDogdeCoolDown;
	}
	return 0.f;
}
