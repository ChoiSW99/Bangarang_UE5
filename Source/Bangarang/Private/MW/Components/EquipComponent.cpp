// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/EquipComponent.h"
#include "../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h"
#include "MW/Components/InputBaseComponent.h"
#include "MW/MW_Character.h"
#include "Engine/OverlapResult.h"
#include "Components/PrimitiveComponent.h"
#include "MW/Weapon/W_Shotgun.h"
#include "Components/BoxComponent.h"
#include "MW/Components/AttackComponent.h"
#include "MW/Weapon/W_Hammer.h"
#include "MW/Weapon/W_Shield.h"
#include "MW/Weapon/W_Glove.h"
#include "Components/SphereComponent.h"
#include "MW/Weapon/W_Bat.h"
#include "MW/Weapon/W_Branch.h"
#include "MW/Weapon/W_FryPan.h"
#include "MW/Weapon/W_Staff.h"
#include "MW/Components/StateComponent.h"
#include "MW/Components/ComboAttackComponent.h"
#include "Net/UnrealNetwork.h"
#include "Bangarang.h"
#include "MW/PlayerAnimInstance.h"
#include "UI/OverheadHPWidget.h"
#include "Components/WidgetComponent.h"

UEquipComponent::UEquipComponent()
{
	 PrimaryComponentTick.bCanEverTick = true;
}

void UEquipComponent::BeginPlay()
{
	Super::BeginPlay();

	weaponType = EWeaponType::Max;
}

void UEquipComponent::InitializeComponent()
{
	UInputBaseComponent::InitializeComponent ();
}

void UEquipComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UEquipComponent::SetupInputBinding(class UEnhancedInputComponent* Input)
{
	Super::SetupInputBinding(Input);

	Input->BindAction(IA_Equip, ETriggerEvent::Started, this, &UEquipComponent::ToggleEquip);
}


void UEquipComponent::ToggleEquip()
{
	if(OwnerPlayer->StateComp->GetMainState () == EPlayerMainState::Attack) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;
	else if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Casting) return;

	if (OwnerPlayer->IsLocallyControlled())
	{
		if (!bIsEquip)
		{
			LocalPredictiveEquip ();
		}
		else
		{
			//LocalPredictiveUnEquip ();
		}
			
	}

	if (!bIsEquip)
	{
		ServerRPC_Eqiup ();
	}
	else
	{
		ServerRPC_UnEquip ();
	}
}

void UEquipComponent::TryFindWeapon()
{
	FVector PlayerLocation = OwnerPlayer->GetActorLocation();
	TArray<FOverlapResult> HitObjects;

	FCollisionQueryParams params;
	params.AddIgnoredActor(OwnerPlayer);

	bool bHit = GetWorld()->OverlapMultiByChannel(HitObjects, PlayerLocation, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(100.f), params);

	DrawDebugSphere(GetWorld(), PlayerLocation, 100.f, 32, FColor::Yellow);

	if (!bHit) return;

	int Closest = -1;

	for (int i = 0; i < HitObjects.Num(); ++i)
	{

		auto HitComp = HitObjects[i].GetComponent();
		if (!HitComp->IsSimulatingPhysics()) continue;
		if (HitObjects[i].GetActor ()->GetOwner () != nullptr) return;
		if (!Cast<AWeaponBase>(HitObjects[i].GetActor())) return;

		if (!bIsEquip)
		{
			Closest = i;
			bIsEquip = true;
			continue;
		}
		PRINTLOG(Error, TEXT("Closet : %d"), Closest);
		FVector ClosestPos = HitObjects[Closest].GetActor()->GetActorLocation();
		float closestDist = FVector::Distance(ClosestPos, OwnerPlayer->GetActorLocation());

		FVector NextPos = HitObjects[i].GetActor()->GetActorLocation();
		float NextDist = FVector::Distance(NextPos, OwnerPlayer->GetActorLocation());

		if (NextDist < closestDist)
		{
			Closest = i;
		}

	}

	if (bIsEquip && HitObjects[Closest].GetActor()->GetActorNameOrLabel().Contains("_W_"))
	{
		AWeaponBase* foundWeapon = Cast<AWeaponBase>(HitObjects[Closest].GetActor());

		if (!foundWeapon)
		{
			PRINTLOG(Error, TEXT("Fail to Cast to WeaponBase"));
			bIsEquip = false;
			return;
		}

		if (foundWeapon->GetOwner() != nullptr)
		{
			PRINTLOG(Error, TEXT("Already Owned"));
			bIsEquip = false;
			return;
		}

		auto hitComp = HitObjects[Closest].GetComponent();
		hitComp->SetSimulatePhysics(false);
		hitComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);


		Equip(foundWeapon);

		PRINTLOG(Warning, TEXT("Server: Weapon equipped successfully - %s"), *foundWeapon->GetName());
	
	}
}

void UEquipComponent::Equip(AWeaponBase* actor)
{
	
	FName WeaponSocket = SetSocketName(actor);
	actor->SetOwnerPlayer(OwnerPlayer);
	if (actor->GetWeaponType() == EWeaponType::Glove)
	{
		if (OwnerPlayer->GetMesh()->DoesSocketExist(WeaponSocket))
		{
			AW_Glove* glove = Cast<AW_Glove>(actor);

			glove->BoxComp->AttachToComponent(OwnerPlayer->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName(TEXT("GloveBoxSocket")));

			glove->RSphereComp->AttachToComponent(OwnerPlayer->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, WeaponSocket);

			glove->LSphereComp->AttachToComponent(OwnerPlayer->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName(TEXT("LGloveSocket")));
			Weapon = actor;
			ChangeWeaponType(Weapon->GetWeaponType());

			//OwnerPlayer->AttackComp->SetTruebNeedInitialized();
			OwnerPlayer->AttackComp->WeaponSetting ();
		}
		return;
	}

	if (OwnerPlayer->GetMesh()->DoesSocketExist(WeaponSocket))
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Blue, FString::Printf(TEXT("Found Socket!")));
		UE_LOG(LogTemp, Log, TEXT("Attach!"));
		Weapon = actor;
		Weapon->AttachToComponent(OwnerPlayer->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, WeaponSocket);
		ChangeWeaponType(Weapon->GetWeaponType());

		//OwnerPlayer->AttackComp->SetTruebNeedInitialized();
		OwnerPlayer->AttackComp->WeaponSetting();
		if (Weapon->GetWeaponType() == EWeaponType::Shotgun and OwnerPlayer->HPBarWidgetComp)
		{
			UOverheadHPWidget* widget = Cast<UOverheadHPWidget>(OwnerPlayer->HPBarWidgetComp->GetUserWidgetObject());
			if (widget)
			{
				AW_Shotgun* shotgun = Cast<AW_Shotgun>(Weapon);
				widget->UpdateMagazineAndColor(shotgun->GetMagazine ());
				widget->SetMagazinUIVisibility (true);
			}
		}
	}

}

void UEquipComponent::UnEquip()
{
	PRINTLOG(Log, TEXT("WeaponType : %d"), weaponType);
	switch (weaponType)
	{
		case EWeaponType::Hammer:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_Hammer* hammer = Cast<AW_Hammer>(Weapon);
			hammer->SetOwnerPlayer(nullptr);
			hammer->MeshComp->SetSimulatePhysics(true);
			hammer->MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			hammer->BoxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			break;

		}
		case EWeaponType::Bat:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_Bat* bat = Cast<AW_Bat>(Weapon);
			bat->SetOwnerPlayer(nullptr);
			bat->MeshComp->SetSimulatePhysics(true);
			bat->MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			break;

		}
		case EWeaponType::Shield:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_Shield* shield = Cast<AW_Shield>(Weapon);
			shield->SetOwnerPlayer(nullptr);
			shield->MeshComp->SetSimulatePhysics(true);
			shield->MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			break;

		}
		case EWeaponType::Glove:
		{
			AW_Glove* glove = Cast<AW_Glove>(Weapon);
			glove->LSphereComp->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			glove->LSphereComp->AttachToComponent(glove->BoxComp, FAttachmentTransformRules::KeepWorldTransform);

			glove->RSphereComp->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			glove->RSphereComp->AttachToComponent(glove->BoxComp, FAttachmentTransformRules::KeepWorldTransform);

			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			glove->SetOwnerPlayer(nullptr);
			glove->BoxComp->SetSimulatePhysics(true);
			glove->BoxComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			glove->LSphereComp->SetCollisionEnabled (ECollisionEnabled::NoCollision);
			glove->RSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			break;

		}
		case EWeaponType::FryPan:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_FryPan* frypan = Cast<AW_FryPan>(Weapon);
			frypan->SetOwnerPlayer(nullptr);
			frypan->MeshComp->SetSimulatePhysics(true);
			frypan->MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			break;
		}
		case EWeaponType::Shotgun:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_Shotgun* shotgun = Cast<AW_Shotgun>(Weapon);
			shotgun->SetOwnerPlayer(nullptr);
			shotgun->BoxComp->SetSimulatePhysics(true);
			shotgun->BoxComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

			if (OwnerPlayer->HPBarWidgetComp)
			{
				UOverheadHPWidget* widget = Cast<UOverheadHPWidget>(OwnerPlayer->HPBarWidgetComp->GetUserWidgetObject());
				if (widget)
				{
					widget->SetMagazinUIVisibility(false);
				}
			}

			break;
		}
		case EWeaponType::Branch:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_Branch* branch = Cast<AW_Branch>(Weapon);
			branch->SetOwnerPlayer(nullptr);
			branch->MeshComp->SetSimulatePhysics(true);
			branch->MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			break;
		}
		case EWeaponType::Staff:
		{
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
			AW_Staff* staff = Cast<AW_Staff>(Weapon);
			staff->SetOwnerPlayer(nullptr);
			staff->MeshComp->SetSimulatePhysics(true);
			staff->MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			break;

		}

	}

	if (OwnerPlayer->HasAuthority())
	{
		MulticastRPC_UnEquipShotgun();
	}

	bIsEquip = false;
	ChangeWeaponType(EWeaponType::Max);
	Weapon = nullptr;
	OwnerPlayer->ComboComp->InitializeCombo();


}

void UEquipComponent::ServerRPC_Eqiup_Implementation()
{
	////여기는 서버
	TryFindWeapon ();
}

void UEquipComponent::ServerRPC_UnEquip_Implementation()
{
	bIsEquip = false;

	UnEquip ();
	//if (weaponType == EWeaponType::Shotgun)
		

	ChangeWeaponType (EWeaponType::Max);
	Weapon = nullptr;
	
	if (OwnerPlayer)
	{
		if (OwnerPlayer->ComboComp)
			OwnerPlayer->ComboComp->InitializeCombo();
	}
}

void UEquipComponent::MulticastRPC_UnEquipShotgun_Implementation()
{
	if (OwnerPlayer->HPBarWidgetComp)
	{
		UOverheadHPWidget* widget = Cast<UOverheadHPWidget>(OwnerPlayer->HPBarWidgetComp->GetUserWidgetObject());
		if (widget)
		{
			widget->SetMagazinUIVisibility(false);
		}
		else
		{
			PRINTLOG(Log, TEXT("Widget is NULL"));
		}
	}
	else
		PRINTLOG(Log, TEXT("HPBar is NULL"));
}

void UEquipComponent::ChangeWeaponType(EWeaponType InType)
{

	if (OwnerPlayer->HasAuthority())
	{
		weaponType = InType;
		OwnerPlayer->animInstance->SetAnimWeaponType (weaponType);
		MulticastRPC_WeaponTypeChanged (weaponType);
	}
	else
	{
		ServerRPC_WeaponTypeChanged(InType);
	}
}

FName UEquipComponent::SetSocketName(AWeaponBase* InWeapon)
{
	FName WeaponSocket;
	switch (InWeapon->GetWeaponType())
	{
		case EWeaponType::Hammer:
		{
			WeaponSocket = FName(TEXT("HammerSocket"));
			break;
		}
		case EWeaponType::Bat:
		{
			WeaponSocket = FName(TEXT("BatSocket"));
			break;
		}
		case EWeaponType::Shield:
		{
			WeaponSocket = FName(TEXT("ShieldSocket"));
			break;
		}
		case EWeaponType::Glove:
		{
			WeaponSocket = FName(TEXT("RGloveSocket"));
			break;
		}
		case EWeaponType::FryPan:
		{
			WeaponSocket = FName(TEXT("FryPanSocket"));
			break;
		}
		case EWeaponType::Shotgun:
		{
			WeaponSocket = FName(TEXT("ShotgunSocket"));
			break;
		}
		case EWeaponType::Branch:
		{
			WeaponSocket = FName(TEXT("BatSocket"));
			break;
		}
		case EWeaponType::Staff:
		{
			WeaponSocket = FName(TEXT("StaffSocket"));
			break;
		}
	}

	return WeaponSocket;
}

void UEquipComponent::OnRep_WeaponChanged()
{
	if (bIsEquip and Weapon)
	{
		Equip(Weapon);
	}
	else if (!Weapon and !bIsEquip)
	{
		UnEquip();
	}
}

void UEquipComponent::OnRep_bIsEquipChanged()
{
	if (bIsEquip and Weapon)
	{
		Equip(Weapon);
	}
	else if (!bIsEquip)
	{
		UnEquip();
	}
}

void UEquipComponent::ServerRPC_WeaponTypeChanged_Implementation(EWeaponType InType)
{
	if(!OwnerPlayer) return;

	weaponType = InType;
	OwnerPlayer->animInstance->SetAnimWeaponType(weaponType);
	MulticastRPC_WeaponTypeChanged(weaponType);
}

void UEquipComponent::MulticastRPC_WeaponTypeChanged_Implementation(EWeaponType InType)
{
	if(!OwnerPlayer) return;

	weaponType = InType;
	OwnerPlayer->animInstance->SetAnimWeaponType(weaponType);
}

void UEquipComponent::LocalPredictiveEquip()
{
	
}

void UEquipComponent::LocalPredictiveUnEquip()
{
	bIsEquip = false;

	UnEquip();

	ChangeWeaponType(EWeaponType::Max);
	Weapon = nullptr;
	OwnerPlayer->ComboComp->InitializeCombo();
}

void UEquipComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps (OutLifetimeProps);

	DOREPLIFETIME(UEquipComponent, bIsEquip);
	DOREPLIFETIME(UEquipComponent, weaponType);
	DOREPLIFETIME(UEquipComponent, Weapon);
}
