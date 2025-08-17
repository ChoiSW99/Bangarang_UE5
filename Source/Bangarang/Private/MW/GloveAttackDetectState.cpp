// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/GloveAttackDetectState.h"
#include "MW/MW_Character.h"
#include "MW/Components/EquipComponent.h"
#include "MW/Weapon/W_Glove.h"
#include "Components/SphereComponent.h"

void UGloveAttackDetectState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin (MeshComp, Animation, TotalDuration, EventReference);

	if (player)
	{
		glove = Cast<AW_Glove>(player->EquipComp->GetWeapon());
		if (glove)
		{
			glove->HitActorSet.Empty ();
			glove->LSphereComp->SetCollisionEnabled (ECollisionEnabled::QueryOnly);
			glove->RSphereComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}
	}
}

void UGloveAttackDetectState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	/*if (player)
	{
		DrawDebugSphere(MeshComp->GetWorld(), glove->LSphereComp->GetComponentLocation(), 45.f, 20, FColor::Green);
		DrawDebugSphere(MeshComp->GetWorld(), glove->RSphereComp->GetComponentLocation(), 45.f, 20, FColor::Green);
	}*/
}

void UGloveAttackDetectState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (glove and player) 
	{
		if (player->HasAuthority())
		{
			glove->MulticastRPC_OnAttackEnd ();
		}
		else
		{
			glove->ServerRPC_OnAttackEnd ();
		}
	}
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
}
