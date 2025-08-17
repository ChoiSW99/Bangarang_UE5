// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/MapGroupRoot.h"

#include "Bangarang.h"

// Sets default values
AMapGroupRoot::AMapGroupRoot()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(Root);
}

void AMapGroupRoot::ClearBlocks()
{
#if WITH_EDITOR
	TArray<AActor*> childBlocks;
	GetAttachedActors(childBlocks);

	PRINTLOG_CSW_Level(Warning, TEXT("childBlocks.Num = %d"), childBlocks.Num());
	for (AActor* childActor: childBlocks)
	{
		if (IsValid(childActor))
			childActor->Destroy();
	}
	Destroy();
#endif
}
