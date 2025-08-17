// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Bat.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "MW/Components/ComboAttackComponent.h"

AW_Bat::AW_Bat()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject <UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent (MeshComp);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshComp->SetCollisionProfileName(FName("Weapon"));

	CapsuleComp = CreateDefaultSubobject <UCapsuleComponent>(TEXT("CapsuleComp"));
	CapsuleComp->SetupAttachment (RootComponent);

}

void AW_Bat::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType(EWeaponType::Bat);
}

void AW_Bat::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AW_Bat::NormalAtt()
{

	if (OwnerPlayer)
	{
		UE_LOG(LogTemp, Log, TEXT("Player On"));
		OwnerPlayer->ComboComp->ComboAttack();
	}
}

void AW_Bat::Skill1()
{
	OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
}

void AW_Bat::Skill2()
{
	OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
}

