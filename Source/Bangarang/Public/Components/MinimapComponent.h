// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MinimapComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UMinimapComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMinimapComponent();


public:
	void InitializeMinimap(USceneCaptureComponent2D* InSceneCaptureComp);
	
	UPROPERTY(VisibleAnywhere, Transient, Category = "MiniMap")
	TObjectPtr<UTextureRenderTarget2D> MiniMapRenderTarget;
	
	UPROPERTY(VisibleAnywhere,  Category = "MiniMap")
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	float Width {2048.f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
	float Height {2048.f};
};
