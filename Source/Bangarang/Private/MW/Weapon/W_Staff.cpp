// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/W_Staff.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"

AW_Staff::AW_Staff()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject <UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshComp->SetCollisionProfileName(FName("Weapon"));
}

void AW_Staff::BeginPlay()
{
	Super::BeginPlay();
	SetWeaponType (EWeaponType::Staff);
}

void AW_Staff::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AW_Staff::NormalAtt()
{
}

void AW_Staff::Skill1()
{
}

void AW_Staff::Skill2()
{
}
