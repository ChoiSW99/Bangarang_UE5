// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/BaseMapElement.h"

#include "Bangarang.h"
#include "EngineUtils.h"
#include "NiagaraFunctionLibrary.h"
#include "Level/MagneticField.h"

ABaseMapElement::ABaseMapElement()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
	SetRootComponent(StaticMeshComp);
}

void ABaseMapElement::BeginPlay()
{
	Super::BeginPlay();

	FindMagneticField();
	if (!MagneticField)
	{
		PRINTLOG_CSW(Error, TEXT("MagneticField is NULL"));
		return;
	}

	if (HasAuthority())
		MagneticField->onFieldUpdate.AddDynamic(this, &ABaseMapElement::CheckInsideOfMagneticField);

	DynMat = StaticMeshComp->CreateAndSetMaterialInstanceDynamic(0);
	if (!DynMat)
	{
		PRINTLOG_CSW_Level(Error, TEXT("DynMat is NULL"));
		return;
	}
	DynMat->SetScalarParameterValue("MFFallOff", MagneticFieldFallOff);
}

bool ABaseMapElement::FindMagneticField()
{
	for (TActorIterator<AMagneticField> It(GetWorld(), AMagneticField::StaticClass()); It; ++It)
	{
		MagneticField = *It;
		return true;
	}
	return false;
}

// void ABaseMapElement::DestroySelf_Implementation()
// {
// 	//Destroy();
// }

void ABaseMapElement::MultiRPC_SpawnDestroyEffect_Implementation()
{
	if (DestroyEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), DestroyEffect,
			GetActorLocation(), GetActorRotation(),  FVector(1.f));
	}
}

bool ABaseMapElement::IsOutsideMagneticField()
{
	FVector magneticFieldCenter = MagneticField->GetCurrentCenter();
	float magneticFieldRadius = MagneticField->GetCurrentRadius();

	FBox boundingBox = GetComponentsBoundingBox();
	UE::Math::TVector<double> vertices[8];
	boundingBox.GetVertices(vertices);

	for (int i=0; i<8; ++i)
	{
		FVector corner(vertices[i]);
		float distSquare = FVector::DistSquared(corner, magneticFieldCenter);
		if (distSquare <= FMath::Square(magneticFieldRadius))
		{
			return false; // 한 코너라도 자기장 안에 위치하면 Destroy X
		}
	}
	return true;
}

void ABaseMapElement::CheckInsideOfMagneticField()
{
	if (!DynMat || !MagneticField) return;

	if (!HasAuthority()) return;

	DynMat->SetVectorParameterValue("MFCenter", MagneticField->GetCurrentCenter());
	DynMat->SetScalarParameterValue("MFRadius", MagneticField->GetCurrentRadius());
	
	if (IsOutsideMagneticField())
	{
		// 중복 제거 방지
		if (bPendingDestroy || IsPendingKillPending()) return;

		bPendingDestroy = true;

		MultiRPC_SpawnDestroyEffect();

		//DestroySelf();
		FTimerHandle DestroyTimer;
		GetWorldTimerManager().SetTimer(DestroyTimer, this, &ABaseMapElement::DestroySelf, DestroyDelay, false);
	}
}

void ABaseMapElement::DestroySelf()
{
	Destroy();
}
