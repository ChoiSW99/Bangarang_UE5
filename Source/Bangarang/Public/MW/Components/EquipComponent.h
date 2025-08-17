// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Components/InputBaseComponent.h"
#include "MW/Weapon/WeaponBase.h"
#include "EquipComponent.generated.h"

/**
 * 
 */
 

UCLASS()
class BANGARANG_API UEquipComponent : public UInputBaseComponent
{
	GENERATED_BODY()

public:
	UEquipComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void InitializeComponent () override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void SetupInputBinding(class UEnhancedInputComponent* Input) override;

public:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Equip;


	FORCEINLINE bool GetIsEquip() { return bIsEquip; }
	FORCEINLINE EWeaponType GetWeaponType() { return weaponType; }
	FORCEINLINE AWeaponBase* GetWeapon() { return Weapon;}

private:
	friend class UBTTask_EquipWeapon;
	friend class UBTService_CheckSight;

	void ToggleEquip();

	void TryFindWeapon();

	void Equip(AWeaponBase* actor);

	UFUNCTION(Server, Reliable)
	void ServerRPC_Eqiup();

	void UnEquip();

public:
	UFUNCTION(Server, Reliable)
	void ServerRPC_UnEquip();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_UnEquipShotgun();

private:
	//UFUNCTION(NetMulticast, Reliable)
	//void MulticastRPC_Equip(AWeaponBase* actor);

	void ChangeWeaponType(EWeaponType InType);

	FName SetSocketName(AWeaponBase* InWeapon);

	UPROPERTY(ReplicatedUsing = "OnRep_bIsEquipChanged", VisibleAnywhere, Category = "Equip")
	bool bIsEquip = false;

	UFUNCTION()
	void OnRep_bIsEquipChanged();

	UPROPERTY(Replicated, VisibleAnywhere, Category = "Equip")
	EWeaponType weaponType;

	UFUNCTION(Server, Reliable)
	void ServerRPC_WeaponTypeChanged(EWeaponType InType);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_WeaponTypeChanged(EWeaponType InType);


	UPROPERTY(ReplicatedUsing = "OnRep_WeaponChanged")
	AWeaponBase* Weapon;

	UFUNCTION()
	void OnRep_WeaponChanged();


	void LocalPredictiveEquip();

	void LocalPredictiveUnEquip();



public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
