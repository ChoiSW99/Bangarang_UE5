// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatusComponent.generated.h"


class ABangarangPlayerState;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UStatusComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStatusComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	friend class UBTService_CheckSight;
	friend class UBTTask_CheckStatus;

	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true), Category = "Health")
	float MaxHealth = 200.f;

	UPROPERTY(ReplicatedUsing=OnRep_Health, VisibleAnywhere, meta = (AllowPrivateAccess = true), Category="Health")
	float Health;

	UPROPERTY(Replicated, VisibleAnywhere, meta = (AllowPrivateAccess = true), Category="Health")
	bool bDead {false};

public:
	void UpdateUI();
	
	UFUNCTION()
	void OnRep_Health();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "StatusComp")
	class AMW_Character* OwnerCharacter;

	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_HandleDeath(ABangarangPlayerState* bangarangPS);

public:
	FORCEINLINE float GetMaxHealth() { return MaxHealth; }
	FORCEINLINE bool IsDead() { return Health <= 0.f; }
	FORCEINLINE float GetNowHealth(){ return Health; }

	void Damage(float amount);
	void HealSelf(float healAmount);
};