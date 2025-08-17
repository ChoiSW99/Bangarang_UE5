// Fill out your copyright notice in the Description page of Project Settings.


#include "FogOfWar/FogOfWarPlane.h"

AFogOfWarPlane::AFogOfWarPlane()
{
	PrimaryActorTick.bCanEverTick = false; // 틱 끄기
	
	PlaneMesh = CreateDefaultSubobject<UStaticMeshComponent>("PlaneMesh");
	SetRootComponent(PlaneMesh);
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> tempMesh (TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Plane.Plane'"));
	if (tempMesh.Object)
	{
		PlaneMesh->SetStaticMesh(tempMesh.Object);
	}

	// 쿼리만 가능 & Fog Channel만 상호작용
	PlaneMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	PlaneMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	PlaneMesh->SetCollisionResponseToChannel(FogChannel, ECR_Block);

	// 크기 세팅
	SetActorScale3D(FVector(PlaneWidth));

	// 머티리얼 세팅
	static ConstructorHelpers::FObjectFinder<UMaterial> tempMat (TEXT("/Script/Engine.Material'/Game/SW/FogOfWar/M_FogOfWar.M_FogOfWar'"));
	if (tempMat.Object)
	{
		PlaneMesh->SetMaterial(0, tempMat.Object);
	}

}

void AFogOfWarPlane::BeginPlay()
{
	Super::BeginPlay();
	
}

