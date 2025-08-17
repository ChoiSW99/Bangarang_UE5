// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/ComboAttackComponent.h"
#include "MW/MW_Character.h"
#include "MW/PlayerAnimInstance.h"
#include "MW/Components/EquipComponent.h"
#include "MW/Components/AttackComponent.h"
#include "MW/Components/StateComponent.h"
#include "Net/UnrealNetwork.h"
#include "Bangarang.h"
#include "GameFramework/CharacterMovementComponent.h"

UComboAttackComponent::UComboAttackComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

void UComboAttackComponent::BeginPlay()
{
	Super::BeginPlay();
	this->animInstance = OwnerPlayer->animInstance;
	
}

void UComboAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); 
}

void UComboAttackComponent::SetupInputBinding(class UEnhancedInputComponent* Input)
{

}
void UComboAttackComponent::ComboAttack()
{	
	if (OwnerPlayer->StateComp->GetMainState() != EPlayerMainState::Attack) return;

	PRINTLOG(Error, TEXT("isAttacking : %d"), isAttacking ? 1 : 0);

	
	if (isAttacking == false)
	{
		LocalPredictiveAttack ();

		if (OwnerPlayer->HasAuthority())
		{
			MulticastRPC_ComboAttack (WeaponTypeInt, ComboCount);
		}
		else
		{
			ServerRPC_ComboAttack ();
		}
		
	}

}

void UComboAttackComponent::LocalPredictiveAttack()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		isAttacking = true;
		WeaponTypeInt = (int8)OwnerPlayer->EquipComp->GetWeaponType();
		PRINTLOG(Warning, TEXT("ComboCount : %d\tWeaponTypeInt : %d"), ComboCount, WeaponTypeInt);

		if (WeaponTypeInt != 8)
		{
			OwnerPlayer->PlayAnimMontage(OwnerPlayer->AttackComp->Data->NormalAtt.ActionMontage[ComboCount], OwnerPlayer->AttackComp->Data->NormalAtt.AnimMultiply);
		}
		else
		{
			OwnerPlayer->PlayAnimMontage(OwnerPlayer->AttackComp->NoHandData->NormalAtt.ActionMontage[ComboCount], OwnerPlayer->AttackComp->NoHandData->NormalAtt.AnimMultiply);
		}

		ComboCount++;

		if (ComboCount > ComboData[WeaponTypeInt]->MaxComboCount - 1)
			ComboCount = 0;

	}
}

void UComboAttackComponent::ServerRPC_ComboAttack_Implementation()
{
	isAttacking = true;
	WeaponTypeInt = (int8)OwnerPlayer->EquipComp->GetWeaponType();

	MulticastRPC_ComboAttack(WeaponTypeInt, ComboCount);

	ComboCount++;

	if (ComboCount > ComboData[WeaponTypeInt]->MaxComboCount - 1)
		ComboCount = 0;

}

void UComboAttackComponent::MulticastRPC_ComboAttack_Implementation(int8 TypeInt, int32 idx)
{
	ComboCount = idx;

	if (TypeInt != 8)
	{
		OwnerPlayer->PlayAnimMontage(OwnerPlayer->AttackComp->Data->NormalAtt.ActionMontage[ComboCount], OwnerPlayer->AttackComp->Data->NormalAtt.AnimMultiply);
	}
	else
	{	
		if (OwnerPlayer->AttackComp->NoHandData)
		{
			
			OwnerPlayer->PlayAnimMontage(OwnerPlayer->AttackComp->NoHandData->NormalAtt.ActionMontage[ComboCount], OwnerPlayer->AttackComp->NoHandData->NormalAtt.AnimMultiply);
		}
	}
}

void UComboAttackComponent::InitializeCombo()
{
	ComboCount = 0;
	isAttacking = false;
}

void UComboAttackComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UComboAttackComponent, ComboCount);
	DOREPLIFETIME(UComboAttackComponent, isAttacking);
	DOREPLIFETIME(UComboAttackComponent, WeaponTypeInt);
}

