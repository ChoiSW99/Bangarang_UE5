// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Weapon/WeaponBase.h"
#include "W_Branch.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API AW_Branch : public AWeaponBase
{
	GENERATED_BODY()

public:
	AW_Branch();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UStaticMeshComponent* MeshComp;

private:
	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UCapsuleComponent* CapsuleComp;

	UFUNCTION(BlueprintCallable)
	virtual void NormalAtt() override;

	UFUNCTION(BlueprintCallable)
	virtual void Skill1() override;

	UFUNCTION(BlueprintCallable)
	virtual void Skill2() override;
	
};
