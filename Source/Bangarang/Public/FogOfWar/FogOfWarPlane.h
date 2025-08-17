// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FogOfWarPlane.generated.h"

UCLASS()
class BANGARANG_API AFogOfWarPlane : public AActor
{
	GENERATED_BODY()
	
public:	
	AFogOfWarPlane();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "FogOfWar")
	class UStaticMeshComponent* PlaneMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "FogOfWar")
	TEnumAsByte<ECollisionChannel> FogChannel {ECC_GameTraceChannel1};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FogOfWar")
	float PlaneWidth {30.f};
};
