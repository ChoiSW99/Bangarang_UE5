// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MapElementSpawner.generated.h"

UCLASS()
class BANGARANG_API AMapElementSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	AMapElementSpawner();

public:
	// 생성 및 제거 함수
	UFUNCTION(CallInEditor, Category = "MapTileSpawner")
	void SpawnElements();
	
	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	int32 OuterSize_X {0};
	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	int32 OuterSize_Y {0};
	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	int32 OuterSize_Z {0};
	
	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	int32 InnerSize_X {0};
	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	int32 InnerSize_Y {0};
	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	int32 InnerSize_Z {0};

	UPROPERTY(EditAnywhere, Category = "MapTileSpawner")
	TSubclassOf<AActor> ElementToSpawnClass;
	
private:
	UPROPERTY()
	float BlockSize_X;
	UPROPERTY()
	float BlockSize_Y;
	UPROPERTY()
	float BlockSize_Z;
};
