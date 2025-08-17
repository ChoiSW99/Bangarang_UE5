// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputBaseComponent.h"
#include "MoveComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UMoveComponent : public UInputBaseComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMoveComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY()
	class UCharacterMovementComponent* MoveComp;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SetupInputBinding(class UEnhancedInputComponent* Input) override;
	

public:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Move;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Dodge;

public:
	void Move(const struct FInputActionValue& value);

	void LocalPredictiveMove();

	UFUNCTION(Server, Reliable)
	void ServerRPC_UpdateMovement(const FVector& NewDirection);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_UpdateMovement(const FVector& NewDirection);

	void Dodge(const struct FInputActionValue& value);

	void LocalPredictiveDodge();

	UFUNCTION(Server, Reliable)
	void ServerRPC_PlayDodge();
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_PlayDodge();

	void Stop();
	
#pragma region DodgeCoolDown
	FTimerHandle DodgeCoolDownTimerHandle;

	UPROPERTY(ReplicatedUsing = "OnRep_CanUseDodge")
    bool bCanUseDodge = true;

	UFUNCTION()
	void OnRep_CanUseDodge();

	void OnDodgeCoolDownFinished();

	UPROPERTY(EditDefaultsOnly)
	float DodgeCoolTime = 2.f;

#pragma endregion DodgeCoolDown

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UPROPERTY(Replicated)
	float LeftDogdeCoolDown;
	float UpdateDodgeLeftCoolDown();
private:
	FVector Direction;

	UPROPERTY(EditAnywhere)
	float launchPower = 2000.f;

	class UPlayerAnimInstance* animInstance;

};
