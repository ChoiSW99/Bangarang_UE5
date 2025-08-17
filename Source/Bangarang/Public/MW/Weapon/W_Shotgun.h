// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Weapon/WeaponBase.h"
#include "W_Shotgun.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API AW_Shotgun : public AWeaponBase
{
	GENERATED_BODY()

public:
	AW_Shotgun();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UBoxComponent* BoxComp;

	UFUNCTION(BlueprintCallable)
	virtual void NormalAtt() override;

	FORCEINLINE int GetMagazine(){ return ShotgunMagazine; }

private:
	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class USkeletalMeshComponent* MeshComp;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UArrowComponent* MuzzlePosComp;

	UPROPERTY(VisibleAnywhere, ReplicatedUsing = "OnRep_MagazineChanged")
	int ShotgunMagazine;

	void Fire();

	void LocalPredictiveAtt();

	UFUNCTION(Server, Reliable)
	void ServerRPC_Att();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_Att();

	UFUNCTION()
	void OnRep_MagazineChanged();

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
};
