// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FogOfWarVisionComponent.generated.h"


class UCanvasRenderTarget2D;

/**
 * 서버RPC로 OwnerCharacter의 정보를 이용해서 FogOfWarPlane에 시야를 그리는 역할
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UFogOfWarVisionComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UFogOfWarVisionComponent();
	//virtual void InitializeComponent() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	virtual void BeginPlay() override;

protected:
	bool FindFogOfWarPlane();
	void CalculateFogOfWarPlaneSize();
	void SetupMaterial();
	void UpdateFogOfWarVision(FVector2D uv);
	bool FindCollisionUV(FVector2D& UV) const;

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	class ACharacter* OwnerCharacter {nullptr};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	class AFogOfWarPlane* FogOfWarPlane {nullptr};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	FVector FogOfWarPlaneSize {1,1,1};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	TEnumAsByte<ECollisionChannel> TraceChannels { ECC_GameTraceChannel1 };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	UMaterial* M_FogOfWarVision {nullptr};	// 생성자에서 에셋 불러오기

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	UMaterialInstanceDynamic* MI_FogOfWarVision {nullptr};	// BeginPlay에서 생성

	 // 동적으로 생성해줌,
	 // 팀마다 각각 하나씩 & 팀원 간에는 공유되어야한다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	UTextureRenderTarget2D* RenderTarget {nullptr};
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	FVector ForwardDirection {0, 0, 0};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	float SightAngle { 120.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	float SightDistance {700.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	float SightSphereRadius {200.f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="FogOfWar")
	FLinearColor ClearColor { 0.1, 0.1, 0.1, 1 };
};
