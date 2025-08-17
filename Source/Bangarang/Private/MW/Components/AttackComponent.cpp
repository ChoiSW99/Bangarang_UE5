// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/AttackComponent.h"
#include "MW/Components/InputBaseComponent.h"
#include "MW/MW_Character.h"
#include "MW/Components/EquipComponent.h"
#include "MW/Weapon/WeaponDataAsset.h"
#include "MW/Weapon/W_Shotgun.h"
#include "MW/Weapon/W_Hammer.h"
#include "../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h"
#include "MW/Components/StateComponent.h"
#include "MW/PlayerAnimInstance.h"
#include "MW/ComboDataAsset.h"
#include "MW/Components/ComboAttackComponent.h"
#include "MW/Weapon/W_Shield.h"
#include "MW/Weapon/W_Bat.h"
#include "MW/Weapon/W_Glove.h"
#include "MW/Weapon/W_FryPan.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Bangarang.h"
#include "Net/UnrealNetwork.h"
#include "HS/Enemy/EnemyNeutral.h"

UAttackComponent::UAttackComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UAttackComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (OwnerPlayer)
	{
		UE_LOG(LogTemp, Error, TEXT("AttackComp AddDynamic"));
		OwnerPlayer->LeftHandCollision->OnComponentBeginOverlap.AddDynamic(this, &UAttackComponent::OnNohandOverlap);
		OwnerPlayer->RightHandCollision->OnComponentBeginOverlap.AddDynamic(this, &UAttackComponent::OnNohandOverlap);

		OwnerPlayer->LeftHandCollision->SetCollisionEnabled (ECollisionEnabled::NoCollision);
		OwnerPlayer->RightHandCollision->SetCollisionEnabled (ECollisionEnabled::NoCollision);
		
	}
}

void UAttackComponent::InitializeComponent()
{
	UInputBaseComponent::InitializeComponent();
}

void UAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType,ThisTickFunction);
}

void UAttackComponent::SetupInputBinding(class UEnhancedInputComponent* Input)
{
	UInputBaseComponent::SetupInputBinding(Input);

	Input->BindAction(IA_NormalAtt, ETriggerEvent::Triggered, this, &UAttackComponent::DoNormalAtt);
	Input->BindAction(IA_Skill1, ETriggerEvent::Started, this, &UAttackComponent::DoSkill1);
	Input->BindAction(IA_Skill2, ETriggerEvent::Started, this, &UAttackComponent::DoSkill2);
}

void UAttackComponent::DoNormalAtt()
{
	//if (OwnerPlayer->StateComp->GetMainState () == EPlayerMainState::Attack) return;
	//else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;
	if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Casting) return;


	if( bNeedInitialized )
		WeaponSetting ();

	PRINTLOG(Error, TEXT("WeaponType : %d"),(int8) OwnerPlayer->EquipComp->GetWeaponType ());

	PRINTLOG(Error, TEXT("Weapon : %s"), weapon ? *weapon->GetName () : *FString("No Weapon"));
	
	if (OwnerPlayer->EquipComp->GetWeaponType() == EWeaponType::Max)
	{
		Data = NoHandData;
		OwnerPlayer->StateComp->SetAttackState();
		
		NoHandAtt ();

	}
	else if (OwnerPlayer->EquipComp->GetWeaponType() == EWeaponType::Shotgun)
	{
		weapon->NormalAtt();
	}

	else if (weapon)
	{
		//UE_LOG(LogTemp, Log, TEXT("magazine : %d"), magazine);
		OwnerPlayer->StateComp->SetAttackState();
		//OwnerPlayer->PlayAnimMontage(Data->NormalAtt.ActionMontage, Data->NormalAtt.AnimMultiply);
		weapon->NormalAtt();
	}

	
	//if (magazine > 0) // 샷건
	//{
	//	magazine--;
	//}

} 

void UAttackComponent::DoSkill1()
{
	if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Attack) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Casting) return;

	if (bNeedInitialized)
		WeaponSetting();

	if (!weapon) return;
	//OwnerPlayer->PlayAnimMontage (Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
	//OwnerPlayer->StateComp->SetCastingState ();
	UE_LOG(LogTemp, Log, TEXT("Start Skill1"));
	weapon->Skill1();

}

void UAttackComponent::DoSkill2()
{
	if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Attack) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Casting) return;

	if (bNeedInitialized)
		WeaponSetting();

	if (!weapon) return;
	//OwnerPlayer->PlayAnimMontage (Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
	//OwnerPlayer->StateComp->SetCastingState();
	UE_LOG(LogTemp, Log, TEXT("Start Skill1"));
	weapon->Skill2();
}

void UAttackComponent::DownCasting(EWeaponType InType)
{
	switch (InType)
	{
		case EWeaponType::Hammer:
		{
			weapon = Cast<AW_Hammer>(weapon);
			break;
		}
		case EWeaponType::Bat:
		{
			weapon = Cast<AW_Bat>(weapon);
			break;
		}
		case EWeaponType::Shield:
		{
			weapon = Cast<AW_Shield>(weapon);
			break;
		}
		case EWeaponType::Glove:
		{
			weapon = Cast<AW_Glove>(weapon);
			break;
		}
		case EWeaponType::FryPan:
		{
			weapon = Cast<AW_FryPan>(weapon);
			break;
		}
		case EWeaponType::Shotgun:
		{
			weapon = Cast<AW_Shotgun>(weapon);
			break;
		}
	}
}

void UAttackComponent::NoHandAtt()
{
	OwnerPlayer->ComboComp->ComboAttack (); 
}

void UAttackComponent::OnNohandOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AEnemyNeutral* enemy = Cast<AEnemyNeutral>(OtherActor);

	if (enemy && !HitActorSet.Contains(enemy)) {
		HitActorSet.Add(enemy);
		UGameplayStatics::ApplyDamage(enemy, NoHandData->NormalAtt.AttDamage, OwnerPlayer->GetInstigatorController(), OwnerPlayer, UDamageType::StaticClass());
	}

	AMW_Character* hitPlayer = Cast<AMW_Character>(OtherActor);

	if (hitPlayer)
	{
		if (hitPlayer->TeamID == OwnerPlayer->TeamID) return;

		if (!HitActorSet.Contains(hitPlayer))
		{

			if (OwnerPlayer->HasAuthority())
			{
				MulticastRPC_AddHitActorSet (hitPlayer);
			}
			else
			{
				ServerRPC_AddHitActorSet (hitPlayer);
			}
			PRINTLOG(Log, TEXT("Hit With Nohand"));
			UGameplayStatics::ApplyDamage(hitPlayer, NoHandData->NormalAtt.AttDamage, OwnerPlayer->GetInstigatorController(), OwnerPlayer, UDamageType::StaticClass());
		}
	}
}

void UAttackComponent::WeaponSetting()
{
	weapon = OwnerPlayer->EquipComp->GetWeapon();
	if (!weapon) return;

	DownCasting(OwnerPlayer->EquipComp->GetWeaponType());
	Data = weapon->GetData();
	magazine = Data->magazine;

	SetFalsebNeedInitialized ();
}

void UAttackComponent::ServerRPC_AddHitActorSet_Implementation(AMW_Character* player)
{
	HitActorSet.Add(player);
	MulticastRPC_AddHitActorSet (player);
}

void UAttackComponent::MulticastRPC_AddHitActorSet_Implementation(AMW_Character* player)
{
	HitActorSet.Add(player);
}

void UAttackComponent::ServerRPC_OnAttackEnd_Implementation()
{
	OwnerPlayer->LeftHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OwnerPlayer->RightHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorSet.Empty();

	MultiCastRPC_OnAttackEnd ();
}

void UAttackComponent::MultiCastRPC_OnAttackEnd_Implementation()
{
	OwnerPlayer->LeftHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OwnerPlayer->RightHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorSet.Empty();
}

void UAttackComponent::ProcessComboCommand()
{
	// 콤보가 시작되지 않는다면
	if (CurrentCombo == 0)
	{
		ComboActionBegin ();
		return;
	}

	if (!ComboTimerHandle.IsValid())
	{
		HasNextComboCommand = false;
	}
	else
	{
		HasNextComboCommand = true;
	}

}

void UAttackComponent::ComboActionBegin()
{
	CurrentCombo = 1;

	OwnerPlayer->StateComp->SetAttackState ();

	float attackSpeed = NoHandData->NormalAtt.AnimMultiply;
	
	OwnerPlayer->animInstance->Montage_Play (NoHandData->NormalAtt.ActionMontage[0], attackSpeed);

	FOnMontageEnded EndDelegate;

	EndDelegate.BindUObject(this, &UAttackComponent::ComboActionEnd);

	OwnerPlayer->animInstance->Montage_SetEndDelegate(EndDelegate, NoHandData->NormalAtt.ActionMontage[0]);

	ComboTimerHandle.Invalidate ();
	SetComboCheckTimer ();
}

void UAttackComponent::ComboActionEnd(class UAnimMontage* TargetMontage, bool IsProperlyEnded)
{
	ensure(CurrentCombo != 0);
	CurrentCombo = 0;
	OwnerPlayer->StateComp->SetIdleState ();
}

void UAttackComponent::SetComboCheckTimer()
{
	int32 ComboIndex = CurrentCombo - 1;
	ensure(NohandComboData->EffectiveFrameCount.IsValidIndex (ComboIndex));

	const float attackSpeedRate = 1.f;

	float ComboEffectiveTime = (NohandComboData->EffectiveFrameCount[ComboIndex] / NohandComboData->FrameRate) / attackSpeedRate;

	if (ComboEffectiveTime > 0.f)
	{
		GetWorld ()->GetTimerManager ().SetTimer(ComboTimerHandle, this, &UAttackComponent::ComboCheck, ComboEffectiveTime, false);

	}

}

void UAttackComponent::ComboCheck()
{
	ComboTimerHandle.Invalidate ();

	if (HasNextComboCommand)
	{
		CurrentCombo = FMath::Clamp (CurrentCombo + 1, 1, NohandComboData->MaxComboCount);

		FName NextSection = *FString::Printf(TEXT("%s%d"), *NohandComboData->MontageSectionNameProfix, CurrentCombo);
		OwnerPlayer->animInstance->Montage_JumpToSection (NextSection, NoHandData->NormalAtt.ActionMontage[0]);

		SetComboCheckTimer ();
		HasNextComboCommand = false;

	}
}

void UAttackComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	//DOREPLIFETIME(UAttackComponent, HitActorSet);
}
