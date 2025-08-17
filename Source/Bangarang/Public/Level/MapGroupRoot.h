// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MapGroupRoot.generated.h"

UCLASS()
class BANGARANG_API AMapGroupRoot : public AActor
{
	GENERATED_BODY()
	
public:	
	AMapGroupRoot();
	
	UFUNCTION(CallInEditor, Category = "AMapGroupRoot")
	void ClearBlocks();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AMapGroupRoot")
	USceneComponent* Root;
};
