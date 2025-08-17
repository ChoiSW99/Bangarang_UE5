// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Weapon/WeaponBase.h"
#include "W_Hammer.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API AW_Hammer : public AWeaponBase
{
	GENERATED_BODY()

public:
	AW_Hammer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UStaticMeshComponent* MeshComp;

	UPROPERTY(EditDefaultsOnly, Category = "DefaultSettings")
	class UBoxComponent* BoxComp;


	UFUNCTION()
	void OnHammerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(Server, Reliable)
	void ServerRPC_OnAttackEnd();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_OnAttackEnd();


private:

	UFUNCTION(BlueprintCallable)
	virtual void NormalAtt() override;


	UFUNCTION(BlueprintCallable)
	virtual void Skill1() override;

	void LocalPredictiveSkill1();

	UFUNCTION(Server, Reliable)
	void ServerRPC_Skill1();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_Skill1();


	UFUNCTION(BlueprintCallable)
	virtual void Skill2() override;

	void LocalPredictiveSkill2();

	UFUNCTION(Server, Reliable)
	void ServerRPC_Skill2();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_Skill2();

#pragma region Skill1CoolDown
	FTimerHandle Skill1CoolDownTimerHandle;

	UPROPERTY(ReplicatedUsing = "OnRep_CanUseSkill1")
	bool bCanUseSkill1 = true;

	UFUNCTION()
	void OnRep_CanUseSkill1();

	void OnSkill1CoolDownFinished();

#pragma endregion Skill1CoolDown

#pragma region Skill2CoolDown
	FTimerHandle Skill2CoolDownTimerHandle;

	UPROPERTY(ReplicatedUsing = "OnRep_CanUseSkill2")
	bool bCanUseSkill2 = true;

	UFUNCTION()
	void OnRep_CanUseSkill2();

	void OnSkill2CoolDownFinished();
#pragma endregion Skill2CoolDown


public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UPROPERTY(Replicated)
	float Skill1LeftCoolDown;
	UPROPERTY(Replicated)
	float Skill2LeftCoolDown;
	float UpdateSkill1LeftCoolDown();
	float UpdateSkill2LeftCoolDown();
};
