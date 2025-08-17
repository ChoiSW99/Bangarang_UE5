// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Components/InputBaseComponent.h"
#include "MW/ComboDataAsset.h"
#include "StateComponent.h"
#include "ComboAttackComponent.generated.h"

/**
 * 
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent) )
class BANGARANG_API UComboAttackComponent : public UInputBaseComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UComboAttackComponent();


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetupInputBinding(class UEnhancedInputComponent* Input) override;

	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TArray<UComboDataAsset*> ComboData;

	class UPlayerAnimInstance* animInstance;

	UPROPERTY(Replicated)
	int32 ComboCount = 0;
	UPROPERTY(Replicated)
	bool isAttacking = false;
	UPROPERTY(Replicated)
	int8 WeaponTypeInt;

	void ComboAttack();

	void LocalPredictiveAttack();

	UFUNCTION(Server, Reliable)
	void ServerRPC_ComboAttack();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_ComboAttack(int8 TypeInt, int32 idx);

	void InitializeCombo();


public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	
};
