// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WeaponDataAsset.generated.h"

UENUM(BlueprintType)
enum class ECCType : uint8
{
	None = 0		UMETA(DisplayName = "None"),
	Stun			UMETA(DisplayName = "Stun"),
	KnockBack		UMETA(DisplayName = "KnockBack"),
	Max
};
USTRUCT(BlueprintType)
struct FSkillCoolDown
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float CoolTime;

	float LeftTime;

	bool bCoolTimeLeft = false;

public:
	// 스킬 사용시 호출
	void EnterSkillCoolDown();
	// 스킬 쿨타임 관리
	void CheckSkillCoolTime(float DeltaTime);
		

};
USTRUCT(BlueprintType)
struct FCoolDownManager
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	float coolDownTime;

	UPROPERTY(BlueprintReadOnly, Transient)
	bool bCanUseSkill = true;

	FTimerHandle SkillCoolDownTimerHandle;

public:
	void OnCoolDownFinished();


};

USTRUCT(BlueprintType)
struct FSkillInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float AttDamage;

	UPROPERTY(EditAnywhere)
	float AttRange;
	
	UPROPERTY(EditAnywhere)
	float AnimMultiply = 1;

	UPROPERTY(EditAnywhere)
	TArray <class UAnimMontage*> ActionMontage;

	UPROPERTY(EditAnywhere)
	ECCType ccType = ECCType::None;

	UPROPERTY(EditAnywhere)
	float ccTime = 0.f;

	UPROPERTY(EditAnywhere)
	float CoolTime;
};
/**
 * 
 */
UCLASS()
class BANGARANG_API UWeaponDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "NormalAtt")
	FSkillInfo NormalAtt;

	UPROPERTY(EditAnywhere, Category = "Skill1")
	FSkillInfo Skill1;

	UPROPERTY(EditAnywhere, Category = "Skill2")
	FSkillInfo Skill2;

	UPROPERTY(EditAnywhere)
	int32 magazine = -1;



};

