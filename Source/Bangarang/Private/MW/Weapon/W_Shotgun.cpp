// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Shotgun.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "MW/MW_Character.h"
#include "Kismet/GameplayStatics.h"
#include "MW/Components/StateComponent.h"
#include "Net/UnrealNetwork.h"
#include "UI/OverheadHPWidget.h"
#include "Components/WidgetComponent.h"
#include "Bangarang.h"

AW_Shotgun::AW_Shotgun()
{
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;

	BoxComp = CreateDefaultSubobject <UBoxComponent>(TEXT("BoxComp"));
	SetRootComponent (BoxComp);

	MeshComp = CreateDefaultSubobject <USkeletalMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment (RootComponent);

	MuzzlePosComp = CreateDefaultSubobject <UArrowComponent>(TEXT("MuzzlePosComp"));
	MuzzlePosComp->SetupAttachment (RootComponent);
	MuzzlePosComp->SetRelativeLocationAndRotation (FVector(-72.f, 0.f, 10.f),FRotator(0.f,180.f,0.f));

}

void AW_Shotgun::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType (EWeaponType::Shotgun);
	ShotgunMagazine = Data->magazine;
}

void AW_Shotgun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(!OwnerPlayer) return;
	//UE_LOG(LogTemp, Log, TEXT("InData : %d\tBP : %d"), Data->magazine, ShotgunMagazine);
}

void AW_Shotgun::NormalAtt()
{
	if (!OwnerPlayer || ShotgunMagazine <= 0) return;
	if (OwnerPlayer->StateComp->GetMainState () == EPlayerMainState::Dodge) return;
	else if (OwnerPlayer->StateComp->GetMainState () == EPlayerMainState::Attack) return;

	OwnerPlayer->StateComp->SetAttackState ();

	LocalPredictiveAtt();

	if (OwnerPlayer->HasAuthority())
	{
		Fire();
		ShotgunMagazine--;

		UOverheadHPWidget* widget = Cast<UOverheadHPWidget>(OwnerPlayer->HPBarWidgetComp->GetUserWidgetObject());
		if (widget)
		{
			widget->UpdateMagazineAndColor (ShotgunMagazine);
		}

		MulticastRPC_Att ();
	}
	else
	{
		ServerRPC_Att();
	}

}

void AW_Shotgun::Fire()
{
	UE_LOG(LogTemp, Log, TEXT("SHOOT!"));
	float BaseAngle = MuzzlePosComp->GetComponentRotation().Yaw;
	float AngleOffset = 5.f;

	TMap<AMW_Character*, int32> HitActorCount;

	for (int i = -2; i < 3; ++i)
	{
		float angle = BaseAngle + (i * AngleOffset);
		FRotator rot(0.f, angle, 0.f);
		//FVector FireDirection = rot.RotateVector (MuzzlePosComp->GetForwardVector ());
		FVector FireDirection = rot.Vector().GetSafeNormal();

		FVector MuzzlePos = MuzzlePosComp->GetComponentLocation();
		FVector TargetPos = MuzzlePos + FireDirection.GetSafeNormal() * Data->NormalAtt.AttRange;

		FHitResult outHit;
		FCollisionQueryParams params;
		params.AddIgnoredActor(this);
		params.AddIgnoredActor(this->GetOwner());

		bool bHit = GetWorld()->LineTraceSingleByChannel(outHit, MuzzlePos, TargetPos, ECC_Visibility, params);

		DrawDebugLine(GetWorld(), MuzzlePos, TargetPos, FColor::Yellow);

		if (bHit)
		{
			AActor* HitActor = outHit.GetActor();
			if (HitActor)
			{
				AMW_Character* player = Cast<AMW_Character>(HitActor);
				if (player)
				{
					int32& HitCount = HitActorCount.FindOrAdd(player);

				}
			}
		}

	}

	for (const TPair<AMW_Character*, int32>& HitPair : HitActorCount)
	{
		AMW_Character* HitPlayer = HitPair.Key;
		int32 HitCount = HitPair.Value;

		float TotalDamage = Data->NormalAtt.AttDamage;
		if (HitCount > 1)
		{
			TotalDamage += (HitCount - 1) * 0.25f;
		}
		UGameplayStatics::ApplyDamage(HitPlayer, TotalDamage, GetOwner()->GetInstigatorController(), GetOwner(), UDamageType::StaticClass());
	}
}

void AW_Shotgun::LocalPredictiveAtt()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetAttackState ();

		OwnerPlayer->PlayAnimMontage(Data->NormalAtt.ActionMontage[0], Data->NormalAtt.AnimMultiply);
	}
}

void AW_Shotgun::ServerRPC_Att_Implementation()
{
	OwnerPlayer->StateComp->SetAttackState();
	Fire();
	ShotgunMagazine--;
	MulticastRPC_Att ();
}

void AW_Shotgun::MulticastRPC_Att_Implementation()
{
	OwnerPlayer->StateComp->SetAttackState();
	UOverheadHPWidget* widget = Cast<UOverheadHPWidget>(OwnerPlayer->HPBarWidgetComp->GetUserWidgetObject());
	if (widget)
	{
		PRINTLOG(Log, TEXT("Update Magazine : %d"), ShotgunMagazine);
		widget->UpdateMagazineAndColor(ShotgunMagazine);
	}
	OwnerPlayer->PlayAnimMontage (Data->NormalAtt.ActionMontage[0], Data->NormalAtt.AnimMultiply );
}

void AW_Shotgun::OnRep_MagazineChanged()
{
	PRINTLOG(Log, TEXT("Magazine Changed Now : %d"), ShotgunMagazine);
	UOverheadHPWidget* widget = Cast<UOverheadHPWidget>(OwnerPlayer->HPBarWidgetComp->GetUserWidgetObject());
	if (widget)
	{
		PRINTLOG(Log, TEXT("Update Magazine : %d"), ShotgunMagazine);
		widget->UpdateMagazineAndColor(ShotgunMagazine);
	}
}

void AW_Shotgun::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AW_Shotgun, ShotgunMagazine);
}
