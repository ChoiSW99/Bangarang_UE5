// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/HammerAttackDetectState.h"
#include "MW/MW_Character.h"
#include "MW/Weapon/W_Hammer.h"
#include "MW/Components/EquipComponent.h"
#include "Components/BoxComponent.h"

void UHammerAttackDetectState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (player)
	{
		hammer = Cast<AW_Hammer>(player->EquipComp->GetWeapon ());
		if (hammer)
		{
			hammer->HitActorSet.Empty ();
			hammer->BoxComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
			//UE_LOG(LogTemp, Log, TEXT("Hammer Attack start"));

		}
	}
}

void UHammerAttackDetectState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (hammer)
	{
		//UE_LOG (LogTemp, Warning, TEXT("Hammer Att"));
		//DrawDebugBox(MeshComp->GetWorld(), hammer->BoxComp->GetComponentLocation(), hammer->BoxComp->GetScaledBoxExtent(), hammer->BoxComp->GetComponentQuat(), FColor::Red, false);
	}
}

void UHammerAttackDetectState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{

	if (hammer and player)
	{
		////UE_LOG(LogTemp, Log, TEXT("Hammer Att End"));
		//hammer->BoxComp->SetCollisionEnabled (ECollisionEnabled::NoCollision);
		//hammer->HitActorSet.Empty ();

		if (player->HasAuthority())
		{
			hammer->MulticastRPC_OnAttackEnd ();
		}
		else
		{
			hammer->ServerRPC_OnAttackEnd ();
		}
	}
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}
