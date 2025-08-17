// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Shield.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "MW/Components/ComboAttackComponent.h"

AW_Shield::AW_Shield()
{
	PrimaryActorTick.bCanEverTick = true;

	/*BoxComp = CreateDefaultSubobject <UBoxComponent>(TEXT("BoxComp"));
	SetRootComponent(BoxComp);
	BoxComp->SetSimulatePhysics(true);
	BoxComp->SetCollisionProfileName (FName("Weapon"));

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment (RootComponent);*/

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionProfileName(FName("Weapon"));

	BoxComp = CreateDefaultSubobject <UBoxComponent>(TEXT("BoxComp"));
	BoxComp->SetupAttachment(MeshComp);

	BoxComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
}

void AW_Shield::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType (EWeaponType::Shield);
}

void AW_Shield::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AW_Shield::NormalAtt()
{
	if (OwnerPlayer)
	{
		UE_LOG(LogTemp, Log, TEXT("Player On"));
		OwnerPlayer->ComboComp->ComboAttack();
	}
}

void AW_Shield::Skill1()
{
	UE_LOG(LogTemp, Log, TEXT("Call Skill1"));
	OwnerPlayer->PlayAnimMontage(Data->Skill1.ActionMontage[0], Data->Skill1.AnimMultiply);
}

void AW_Shield::Skill2()
{
	OwnerPlayer->PlayAnimMontage(Data->Skill2.ActionMontage[0], Data->Skill2.AnimMultiply);
}
