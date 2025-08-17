// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/NohandAttackDetectState.h"
#include "MW/MW_Character.h"
#include "Components/SphereComponent.h"
#include "MW/Components/AttackComponent.h"
#include "Bangarang.h"

void UNohandAttackDetectState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (player)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Set"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Player NULL"));
	}

	if (player)
	{
		if (player->AttackComp)
		{
			player->AttackComp->HitActorSet.Empty();
		}
		player->LeftHandCollision->SetCollisionEnabled (ECollisionEnabled::QueryOnly);
		player->RightHandCollision->SetCollisionEnabled (ECollisionEnabled::QueryOnly);
	}
}

void UNohandAttackDetectState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	/*if (player)
	{
		DrawDebugSphere(MeshComp->GetWorld(), player->LeftHandCollision->GetComponentLocation(), 20.f, 20, FColor::Red);
		DrawDebugSphere(MeshComp->GetWorld(), player->RightHandCollision->GetComponentLocation(), 20.f, 20, FColor::Red);
	}*/
}

void UNohandAttackDetectState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	
	if (player && player->AttackComp)
	{
		//player->Server_OnEndAttack();
		
		UE_LOG(LogTemp, Error, TEXT("NotifyEnd Enter"));

		if (player->HasAuthority())
		{

			UE_LOG(LogTemp, Warning, TEXT("NotifyEnd_Server CAll"));
			player->AttackComp->MultiCastRPC_OnAttackEnd();
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("NotifyEnd_Client CAll"));
			player->AttackComp->ServerRPC_OnAttackEnd();

		}
	}
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}
