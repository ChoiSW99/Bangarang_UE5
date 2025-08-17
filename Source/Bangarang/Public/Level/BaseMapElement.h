// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseMapElement.generated.h"

class UNiagaraComponent;

UCLASS()
class BANGARANG_API ABaseMapElement : public AActor
{
	GENERATED_BODY()
	
public:	
	ABaseMapElement();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BaseMapElement")
	class UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseMapElement")
	class AMagneticField* MagneticField;

	UPROPERTY(EditDefaultsOnly, Category = "BaseMapElement")
	UNiagaraSystem* DestroyEffect;

	UPROPERTY(EditDefaultsOnly, Category = "BaseMapElement")
	float DestroyDelay = 0.2f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseMapElement")
	UMaterialInstanceDynamic* DynMat;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseMapElement")
	float MagneticFieldFallOff  = 120.f;

	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_SpawnDestroyEffect();
	
protected:
	bool IsOutsideMagneticField();
	bool FindMagneticField();

	UFUNCTION()
	void CheckInsideOfMagneticField();

	bool bPendingDestroy {false};
	void DestroySelf();

	
};
