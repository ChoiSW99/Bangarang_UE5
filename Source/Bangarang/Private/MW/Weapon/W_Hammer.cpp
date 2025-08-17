// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Hammer.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "MW/MW_Character.h"
#include "MW/Components/ComboAttackComponent.h"
#include "Kismet/GameplayStatics.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "Bangarang.h"
#include "Net/UnrealNetwork.h"

AW_Hammer::AW_Hammer()
{
	PrimaryActorTick.bCanEverTick = true;
	
	bReplicates = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent> (TEXT("MeshComp"));
	SetRootComponent (MeshComp);
	MeshComp->SetSimulatePhysics (true)	;
	MeshComp->SetCollisionProfileName(FName("Weapon"));

	BoxComp = CreateDefaultSubobject <UBoxComponent>(TEXT("BoxComp"));
	BoxComp->SetupAttachment (MeshComp);

	BoxComp->SetCollisionEnabled (ECollisionEnabled::NoCollision);

	BoxComp->OnComponentBeginOverlap.AddDynamic(this, &AW_Hammer::OnHammerOverlap);

}

void AW_Hammer::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType (EWeaponType::Hammer);
}

void AW_Hammer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!this->GetOwner ()) return;

	if (GetWorld()->GetTimerManager().IsTimerActive(Skill1CoolDownTimerHandle))
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Black, FString::Printf(TEXT("LeftTime: %.2f"), GetWorld()->GetTimerManager().GetTimerRemaining (Skill1CoolDownTimerHandle)));
	}
	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Black, FString::Printf(TEXT("Skill1 cooldown state updated: %s"), bCanUseSkill1 ? TEXT("Ready") : TEXT("On Cooldown")));

	if (GetWorld()->GetTimerManager().IsTimerActive(Skill2CoolDownTimerHandle))
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::White, FString::Printf(TEXT("LeftTime: %.2f"), GetWorld()->GetTimerManager().GetTimerRemaining(Skill2CoolDownTimerHandle)));
	}
	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::White, FString::Printf(TEXT("Skill2 cooldown state updated: %s"), bCanUseSkill2 ? TEXT("Ready") : TEXT("On Cooldown")));

	UpdateSkill1LeftCoolDown();
	UpdateSkill2LeftCoolDown();
}

void AW_Hammer::OnHammerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AEnemyNeutral* enemy = Cast<AEnemyNeutral>(OtherActor);

	if (enemy && !HitActorSet.Contains(enemy)) {
		HitActorSet.Add(enemy);
		UGameplayStatics::ApplyDamage(enemy, Data->NormalAtt.AttDamage, OwnerPlayer->GetInstigatorController(), OwnerPlayer, UDamageType::StaticClass());
	}

	AMW_Character* hitPlayer = Cast<AMW_Character>(OtherActor);
	
	if (!this->GetOwner ()) return;

	if (hitPlayer)
	{
		if (hitPlayer->TeamID == OwnerPlayer->TeamID) return;

		if (!HitActorSet.Contains(hitPlayer))
		{
			HitActorSet.Add (hitPlayer);
			UE_LOG(LogTemp, Error, TEXT("Hit! : %s"), *hitPlayer->GetName ());
			UGameplayStatics::ApplyDamage (hitPlayer, Data->NormalAtt.AttDamage,OwnerPlayer->GetInstigatorController(),OwnerPlayer, UDamageType::StaticClass ());
		}
	}
}

void AW_Hammer::NormalAtt()
{
	//UE_LOG(LogTemp, Log, TEXT("Call NormalAttack"));

	if (OwnerPlayer)
	{
		//UE_LOG(LogTemp, Log, TEXT("Player On"));
		OwnerPlayer->ComboComp->ComboAttack ();
	}
}

void AW_Hammer::ServerRPC_OnAttackEnd_Implementation()
{
	BoxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorSet.Empty();

	MulticastRPC_OnAttackEnd ();
}

void AW_Hammer::MulticastRPC_OnAttackEnd_Implementation()
{
	BoxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorSet.Empty();
}

void AW_Hammer::Skill1()
{
	if (!OwnerPlayer) return;
	if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;

	if (!bCanUseSkill1) return;

	OwnerPlayer->StateComp->SetCastingState ();

	LocalPredictiveSkill1 ();

	if (OwnerPlayer->HasAuthority())
	{
		if (bCanUseSkill1)
		{
			bCanUseSkill1 = false;
			UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), Data->Skill1.CoolTime);
			GetWorld()->GetTimerManager().SetTimer(
				Skill1CoolDownTimerHandle,
				this,
				&AW_Hammer::OnSkill1CoolDownFinished,
				Data->Skill1.CoolTime,
				false
			);
		}
		MulticastRPC_Skill1 ();
	}
	else
	{
		ServerRPC_Skill1 ();
	}

}

void AW_Hammer::LocalPredictiveSkill1()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetCastingState ();

		OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
	}
}

void AW_Hammer::ServerRPC_Skill1_Implementation()
{	
	OwnerPlayer->StateComp->SetCastingState();

	if (bCanUseSkill1)
	{
		bCanUseSkill1 = false;
		UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), Data->Skill1.CoolTime);
		GetWorld()->GetTimerManager().SetTimer(
			Skill1CoolDownTimerHandle,
			this,
			&AW_Hammer::OnSkill1CoolDownFinished,
			Data->Skill1.CoolTime,
			false
		);
	}
	MulticastRPC_Skill1 ();
}

void AW_Hammer::MulticastRPC_Skill1_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState();
	OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
}

void AW_Hammer::Skill2()
{
	if (!OwnerPlayer) return;
	if (OwnerPlayer->StateComp->GetMainState() == EPlayerMainState::Dodge) return;
	if (!bCanUseSkill2) return;

	OwnerPlayer->StateComp->SetCastingState();
	LocalPredictiveSkill2();

	if (OwnerPlayer->HasAuthority())
	{
		if (bCanUseSkill2)
		{
			bCanUseSkill2 = false;
			UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), Data->Skill2.CoolTime);
			GetWorld()->GetTimerManager().SetTimer(
				Skill2CoolDownTimerHandle,
				this,
				&AW_Hammer::OnSkill2CoolDownFinished,
				Data->Skill2.CoolTime,
				false
			);
		}
		MulticastRPC_Skill2();
	}
	else
	{
		ServerRPC_Skill2();
	}
}

void AW_Hammer::LocalPredictiveSkill2()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetCastingState();
		OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
	}
}

void AW_Hammer::ServerRPC_Skill2_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState();
	if (bCanUseSkill2)
	{
		bCanUseSkill2 = false;
		UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), Data->Skill2.CoolTime);
		GetWorld()->GetTimerManager().SetTimer(
			Skill2CoolDownTimerHandle,
			this,
			&AW_Hammer::OnSkill2CoolDownFinished,
			Data->Skill2.CoolTime,
			false
		);
	}
	MulticastRPC_Skill2 ();
}

void AW_Hammer::MulticastRPC_Skill2_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState();
	OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
}

void AW_Hammer::OnRep_CanUseSkill1()
{
	UE_LOG(LogTemp, Log, TEXT("Skill1 cooldown state updated: %s"), bCanUseSkill1 ? TEXT("Ready") : TEXT("On Cooldown"));
}

void AW_Hammer::OnSkill1CoolDownFinished()
{
	bCanUseSkill1 = true;
}

void AW_Hammer::OnRep_CanUseSkill2()
{
	UE_LOG(LogTemp, Log, TEXT("Skill2 cooldown state updated: %s"), bCanUseSkill1 ? TEXT("Ready") : TEXT("On Cooldown"));
}

void AW_Hammer::OnSkill2CoolDownFinished()
{
	bCanUseSkill2 = true;
}

void AW_Hammer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AW_Hammer, bCanUseSkill1);
	DOREPLIFETIME(AW_Hammer, bCanUseSkill2);
	DOREPLIFETIME(AW_Hammer, Skill1LeftCoolDown);
	DOREPLIFETIME(AW_Hammer, Skill2LeftCoolDown);
}	


float AW_Hammer::UpdateSkill1LeftCoolDown() 
{
	if (GetWorld()->GetTimerManager().IsTimerActive(Skill1CoolDownTimerHandle))
	{
		Skill1LeftCoolDown = GetWorld()->GetTimerManager().GetTimerRemaining(Skill1CoolDownTimerHandle); 
		return Skill1LeftCoolDown;
	}
	return 0.f;
}

float AW_Hammer::UpdateSkill2LeftCoolDown()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(Skill2CoolDownTimerHandle))
	{
		Skill2LeftCoolDown = GetWorld()->GetTimerManager().GetTimerRemaining(Skill2CoolDownTimerHandle);
		return Skill2LeftCoolDown; 
	}
	return 0.f;
}
