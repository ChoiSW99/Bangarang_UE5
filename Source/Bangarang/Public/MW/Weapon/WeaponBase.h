// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponDataAsset.h"
#include "MW/MW_Character.h"
#include "WeaponBase.generated.h"

UENUM(BlueprintType)
	 enum class EWeaponType : uint8
 {
	 Hammer = 0		UMETA(DisplayName = "Hammer"),
	 Bat			UMETA(DisplayName = "Bat"),
	 Shield			UMETA(DisplayName = "Shield"),
	 Glove			UMETA(DisplayName = "Glove"),
	 FryPan			UMETA(DisplayName = "FryPan"),
	 Shotgun		UMETA(DisplayName = "Shotgun"),
	 Branch			UMETA(DisplayName = "Branch"),
	 Staff			UMETA(DisplayName = "Staff"),
	 Max

 };

UCLASS()
class BANGARANG_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// AI가 무기를 인식할 수 있게 하는 컴포넌트
    UPROPERTY(VisibleAnywhere, Category = "AI")
    class UAIPerceptionStimuliSourceComponent* AIStimuliComp;

	void SetPerceiveWeapon(bool ShouldAIPerceive);

public:
	FORCEINLINE EWeaponType GetWeaponType() { return WeaponType; }
	FORCEINLINE UWeaponDataAsset* GetData() { return Data; }

	virtual void NormalAtt() ;
	virtual void Skill1() ;
	virtual void Skill2() ;

	void SetOwnerPlayer(AMW_Character* Player);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	TSet<AActor*> HitActorSet;

protected:
	UPROPERTY(EditDefaultsOnly)
	class UWeaponDataAsset* Data;

	UPROPERTY(EditDefaultsOnly, Category = "Combo")
	class UComboDataAsset* ComboData;

	UPROPERTY(Replicated)
	EWeaponType WeaponType;

	FORCEINLINE void SetWeaponType(EWeaponType InType) { WeaponType = InType; }
	
	UPROPERTY(Replicated)
	class AMW_Character* OwnerPlayer;


};
