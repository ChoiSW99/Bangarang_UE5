// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MW_Character.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FInputBindingDelegate, class UEnhancedInputComponent*);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDieDelegate, class ABangarangPlayerState*, bangarangPSs); // 누가 사망했는지 전달해주기 위한 OneParam

UCLASS()
class BANGARANG_API AMW_Character : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMW_Character();

	FInputBindingDelegate InputBindingDelegate;

	UPROPERTY(Replicated)
	bool bIsHPBarInitialized {false};

protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	                         class AController* EventInstigator, AActor* DamageCauser) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Camera")
	float ArmLength = 800.f;

private:
	friend class UBTService_CheckSight;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class UCameraComponent* CameraComp;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class USpringArmComponent* SpringArmComp;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputMappingContext* IMC_Player;

public:
	UPROPERTY(EditDefaultsOnly, Category = "Collision")
	class USphereComponent* LeftHandCollision;

	UPROPERTY(EditDefaultsOnly, Category = "Collision")
	class USphereComponent* RightHandCollision;

	UPROPERTY(Replicated, VisibleAnywhere)
	class UStateComponent* StateComp;

	UPROPERTY(VisibleAnywhere)
	class UStatusComponent* StatusComp;

	UPROPERTY(VisibleAnywhere)
	class UMoveComponent* MoveComp;

	UPROPERTY(VisibleAnywhere)
	class UMontageComponent* MontageComp;
	
	UPROPERTY(Replicated, VisibleAnywhere)
	class UEquipComponent* EquipComp;
	
	UPROPERTY(VisibleAnywhere)
	class UAttackComponent* AttackComp;

	UPROPERTY(EditDefaultsOnly)
	class UComboAttackComponent* ComboComp;

	UPROPERTY(EditDefaultsOnly)
	class UPlayerAnimInstance* animInstance;

public:
	UFUNCTION(Server, Reliable)
	void Server_UsePotion(float HealAmount);

	UFUNCTION(Server, Reliable)
	void Server_OnEndAttack();

public: // 미니맵
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class USpringArmComponent* SpringArmCompMinimap;
	
	UPROPERTY(VisibleAnywhere, Category = "MiniMap")
	class UMinimapComponent* MinimapComp;

	UPROPERTY(VisibleAnywhere, Category = "MiniMap")
	class USceneCaptureComponent2D* MiniMapScene2D;

public: // 머리 위 체력바
	UPROPERTY(VisibleAnywhere, Category = "HealthBar")
	class UWidgetComponent* HPBarWidgetComp;

	UPROPERTY(EditAnywhere, Category = "HealthBar")
	TSubclassOf<class UOverheadHPWidget> OverheadHPWidgetClass;

public:
	// 사망 델리게이트
	FOnDieDelegate OnDieDelegate;

	UPROPERTY(ReplicatedUsing = OnRep_TeamID)
	int32 TeamID;

	UFUNCTION()
	void OnRep_TeamID();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
