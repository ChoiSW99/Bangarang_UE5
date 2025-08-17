// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkillBoxWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class BANGARANG_API USkillBoxWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializeSkillSlot(FString skillKey, UObject* InResoueceObject);
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	class UImage* Img_Skill;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	class UImage* Img_Cover;
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	class UTextBlock* Txt_SkillKey;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Txt_Cooltime;

	void UpdateCoolTime(float leftTime, float totalTime);
	void UpdateIsCharged(bool bIsCharged);

private:
	bool bCharged {true};
	void UpdateImg_Skill(float percent);
	void UpdateImg_Cover(float percent);
	void UpdateText_Cooltime(float leftTime);
	void SetCoverMaterialScalarParam(FName paramName, float value);
};
