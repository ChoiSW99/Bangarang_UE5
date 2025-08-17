// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Weapon/WeaponBase.h"
#include "W_Shield.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API AW_Shield : public AWeaponBase
{
	GENERATED_BODY()

public:
	AW_Shield();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UBoxComponent* BoxComp;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UStaticMeshComponent* MeshComp;
private:


	UFUNCTION(BlueprintCallable)
	virtual void NormalAtt() override;

	UFUNCTION(BlueprintCallable)
	virtual void Skill1() override;

	UFUNCTION(BlueprintCallable)
	virtual void Skill2() override;

	
};
