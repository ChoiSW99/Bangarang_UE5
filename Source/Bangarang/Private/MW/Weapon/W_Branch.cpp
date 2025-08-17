// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Branch.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"

AW_Branch::AW_Branch()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject <UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshComp->SetCollisionProfileName(FName("Weapon"));

	CapsuleComp = CreateDefaultSubobject <UCapsuleComponent>(TEXT("CapsuleComp"));
	CapsuleComp->SetupAttachment(RootComponent);
}

void AW_Branch::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType (EWeaponType::Branch);
}

void AW_Branch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AW_Branch::NormalAtt()
{
}

void AW_Branch::Skill1()
{
}

void AW_Branch::Skill2()
{
}
