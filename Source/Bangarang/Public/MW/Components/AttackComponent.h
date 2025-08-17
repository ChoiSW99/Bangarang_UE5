// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MW/Components/InputBaseComponent.h"
#include "MW/Weapon/WeaponBase.h"
#include "AttackComponent.generated.h"

/**
 * 
 * 
 */
UCLASS()
class BANGARANG_API UAttackComponent : public UInputBaseComponent
{
	GENERATED_BODY()

public:
	UAttackComponent();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void InitializeComponent() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void SetupInputBinding(class UEnhancedInputComponent* Input) override;

	class UWeaponDataAsset* Data;

	UPROPERTY(EditDefaultsOnly)
	class UWeaponDataAsset* NoHandData;

private:
	friend class UBTTask_AttackTarget;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_NormalAtt;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Skill1;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Skill2;

	UFUNCTION(BlueprintCallable)
	void DoNormalAtt();
	UFUNCTION(BlueprintCallable)
	void DoSkill1();
	UFUNCTION(BlueprintCallable)
	void DoSkill2();

	void DownCasting(EWeaponType InType);

	UFUNCTION(BlueprintCallable)
	void NoHandAtt();

	UFUNCTION()
	void OnNohandOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	AWeaponBase* weapon;
	

	UPROPERTY(VisibleAnywhere)
	int32 magazine;

	bool bNeedInitialized = false;

public: 
	void WeaponSetting();

	FORCEINLINE bool GetbNeedInitialized() { return bNeedInitialized; }
	FORCEINLINE void SetFalsebNeedInitialized() { bNeedInitialized = false; }
	FORCEINLINE void SetTruebNeedInitialized() { bNeedInitialized = true; }

	UPROPERTY(Replicated, VisibleAnywhere)
	TArray <AActor*> HitActorSet;

	UFUNCTION(Server, Reliable)
	void ServerRPC_AddHitActorSet(AMW_Character* player);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPC_AddHitActorSet(AMW_Character* player);

	UFUNCTION(Server, Reliable)
	void ServerRPC_OnAttackEnd();

	UFUNCTION(NetMulticast, Reliable)
	void MultiCastRPC_OnAttackEnd();

#pragma region Nohand
	UPROPERTY(EditDefaultsOnly)
	class UComboDataAsset* NohandComboData;
	
	void ProcessComboCommand();

	//몽타주 시작시 호출
	void ComboActionBegin();

	//몽타주 끝날때 호출, 몽타주에 설정된 델리게이트를 호출할 수 있도록
	void ComboActionEnd(class UAnimMontage* TargetMontage, bool IsProperlyEnded);

	// 타이머를 발동시킬 함수
	void SetComboCheckTimer();

	// 타이머가 발동되면 입력 여부를 체크하는 함수
	void ComboCheck();

	int32 CurrentCombo = 0;

	FTimerHandle ComboTimerHandle;
	
	// 발동 타이머 이전에 입력 커맨드가 들어왔는지 체크
	bool HasNextComboCommand = false;

#pragma endregion Nohand

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
