// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputBaseComponent.h"
#include "MontageComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UMontageComponent : public UInputBaseComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMontageComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere)
	class UAnimMontage* MT_Dodge;
	UPROPERTY(EditAnywhere)
	class UAnimMontage* MT_Die;
public:
	void PlayDodgeMontage();
	void PlayDieMontage();
};
