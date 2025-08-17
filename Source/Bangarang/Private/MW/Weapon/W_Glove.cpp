// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Glove.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "MW/Components/ComboAttackComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Bangarang.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "Net/UnrealNetwork.h"

AW_Glove::AW_Glove()
{
	PrimaryActorTick.bCanEverTick = true;
	BoxComp = CreateDefaultSubobject<UBoxComponent> (TEXT("BoxComp"));
	SetRootComponent (BoxComp);
	BoxComp->SetSimulatePhysics(true);
	BoxComp->SetCollisionProfileName(FName("Weapon"));

	LSphereComp = CreateDefaultSubobject <USphereComponent>(TEXT("LeftSphereComp"));
	LSphereComp->SetupAttachment (RootComponent);
	//LSphereComp->SetSimulatePhysics(true);
	LSphereComp->SetCollisionProfileName(FName("Weapon"));
	LSphereComp->SetCollisionEnabled (ECollisionEnabled::NoCollision);

	RSphereComp = CreateDefaultSubobject <USphereComponent>(TEXT("RightSphereComp"));
	RSphereComp->SetupAttachment (RootComponent);
	//RSphereComp->SetSimulatePhysics(true);
	RSphereComp->SetCollisionProfileName(FName("Weapon"));
	RSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	LMeshComp = CreateDefaultSubobject<UStaticMeshComponent> (TEXT("LeftMeshComp"));
	LMeshComp->SetupAttachment (LSphereComp);

	RMeshComp = CreateDefaultSubobject<UStaticMeshComponent> (TEXT("RightMeshComp"));
	RMeshComp->SetupAttachment (RSphereComp);

	LSphereComp	->OnComponentBeginOverlap.AddDynamic(this, &AW_Glove::OnGloveOverlap);
	RSphereComp->OnComponentBeginOverlap.AddDynamic(this, &AW_Glove::OnGloveOverlap);

}

void AW_Glove::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType (EWeaponType::Glove);
}

void AW_Glove::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!this->GetOwner()) return;

	if (GetWorld()->GetTimerManager().IsTimerActive(Skill1CoolDownTimerHandle))
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Black, FString::Printf(TEXT("LeftTime: %.2f"), GetWorld()->GetTimerManager().GetTimerRemaining(Skill1CoolDownTimerHandle)));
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

void AW_Glove::OnGloveOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AEnemyNeutral* enemy = Cast<AEnemyNeutral>(OtherActor);

	if (enemy && !HitActorSet.Contains(enemy)) {
		HitActorSet.Add(enemy);
		UGameplayStatics::ApplyDamage(enemy, Data->NormalAtt.AttDamage, OwnerPlayer->GetInstigatorController(), OwnerPlayer, UDamageType::StaticClass());
	}

	AMW_Character* hitPlayer = Cast<AMW_Character>(OtherActor);

	if (!this->GetOwner()) return;

	if (hitPlayer)
	{
		if (hitPlayer->TeamID == OwnerPlayer->TeamID) return;

		if (!HitActorSet.Contains(hitPlayer))
		{
			PRINTLOG(Warning,TEXT("Enemy Detect!"));
			HitActorSet.Add(hitPlayer);
			EPlayerMainState nowState = OwnerPlayer->StateComp->GetMainState();

			if (nowState == EPlayerMainState::Attack)
			{
				UE_LOG(LogTemp, Error, TEXT("Hit! : %s"), *hitPlayer->GetName());
				UGameplayStatics::ApplyDamage(hitPlayer, Data->NormalAtt.AttDamage, OwnerPlayer->GetInstigatorController(), OwnerPlayer, UDamageType::StaticClass());

			}
			else if (nowState == EPlayerMainState::Casting)
			{
				PRINTLOG( Warning, TEXT("Damage with Skill2"));
				UGameplayStatics::ApplyDamage(hitPlayer, Data->Skill2.AttDamage, OwnerPlayer->GetInstigatorController(), OwnerPlayer, UDamageType::StaticClass());
			}
		}
	}
}

void AW_Glove::ServerRPC_OnAttackEnd_Implementation()
{
	LSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorSet.Empty();

	MulticastRPC_OnAttackEnd();
}

void AW_Glove::MulticastRPC_OnAttackEnd_Implementation()
{
	LSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorSet.Empty();

}

void AW_Glove::NormalAtt()
{
	if (OwnerPlayer)
	{
		UE_LOG(LogTemp, Log, TEXT("Player On"));
		OwnerPlayer->ComboComp->ComboAttack();
	}
}

void AW_Glove::Skill1()
{
	//OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
	if (!OwnerPlayer) return;
	if ( OwnerPlayer->StateComp->GetMainState () == EPlayerMainState::Dodge) return;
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
				&AW_Glove::OnSkill1CoolDownFinished,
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

void AW_Glove::LocalPredictiveSkill1()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetCastingState ();
		OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
	}
}

void AW_Glove::ServerRPC_Skill1_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState();

	if (bCanUseSkill1)
	{
		bCanUseSkill1 = false;
		UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), Data->Skill1.CoolTime);
		GetWorld()->GetTimerManager().SetTimer(
			Skill1CoolDownTimerHandle,
			this,
			&AW_Glove::OnSkill1CoolDownFinished,
			Data->Skill1.CoolTime,
			false
		);
	}
	MulticastRPC_Skill1 ();
}

void AW_Glove::MulticastRPC_Skill1_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState();
	OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
}

void AW_Glove::Skill2()
{
	//OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
	if(!OwnerPlayer) return;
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
				&AW_Glove::OnSkill2CoolDownFinished,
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

void AW_Glove::LocalPredictiveSkill2()
{
	if (OwnerPlayer->IsLocallyControlled())
	{
		OwnerPlayer->StateComp->SetCastingState();
		OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
	}
}

void AW_Glove::ServerRPC_Skill2_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState ();

	if (bCanUseSkill2)
	{
		bCanUseSkill2 = false;
		UE_LOG(LogTemp, Log, TEXT("CoolTime : %.2f"), Data->Skill2.CoolTime);
		GetWorld()->GetTimerManager().SetTimer(
			Skill2CoolDownTimerHandle,
			this,
			&AW_Glove::OnSkill2CoolDownFinished,
			Data->Skill2.CoolTime,
			false
		);
	}

	MulticastRPC_Skill2 ();
}

void AW_Glove::MulticastRPC_Skill2_Implementation()
{
	OwnerPlayer->StateComp->SetCastingState();
	OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
}

void AW_Glove::OnRep_CanUseSkill1()
{

}

void AW_Glove::OnSkill1CoolDownFinished()
{
	bCanUseSkill1 = true;
}

void AW_Glove::OnRep_CanUseSkill2()
{

}

void AW_Glove::OnSkill2CoolDownFinished()
{
	bCanUseSkill2 = true;
}

void AW_Glove::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AW_Glove, bCanUseSkill1);
	DOREPLIFETIME(AW_Glove, bCanUseSkill2);
	DOREPLIFETIME(AW_Glove, Skill1LeftCoolDown);
	DOREPLIFETIME(AW_Glove, Skill2LeftCoolDown);
}

float AW_Glove::UpdateSkill1LeftCoolDown() 
{
	if (GetWorld()->GetTimerManager().IsTimerActive(Skill1CoolDownTimerHandle))
	{
		Skill1LeftCoolDown = GetWorld()->GetTimerManager().GetTimerRemaining(Skill1CoolDownTimerHandle); 
		return Skill1LeftCoolDown;
	}
	return 0.f;
}

float AW_Glove::UpdateSkill2LeftCoolDown()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(Skill2CoolDownTimerHandle))
	{
		Skill2LeftCoolDown = GetWorld()->GetTimerManager().GetTimerRemaining(Skill2CoolDownTimerHandle);
		return Skill2LeftCoolDown; 
	}
	return 0.f;
}
