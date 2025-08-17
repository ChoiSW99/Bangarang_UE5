// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/SkillBoxWidget.h"

#include "Bangarang.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void USkillBoxWidget::InitializeSkillSlot(FString skillKey, UObject* InResoueceObject)
{
	if (!Txt_SkillKey || !Img_Skill)
	{
		PRINTLOG_CSW(Error, TEXT("!Txt_SkillKey || !Img_Skill"));
		return;
	}
	Txt_SkillKey->SetText(FText::FromString(skillKey));

	if (!InResoueceObject)
	{
		PRINTLOG_CSW(Error, TEXT("!InResoueceObject"));
		return;
	}
	//FSlateBrush brush = Img_Skill->GetBrush();
	FSlateBrush newBrush;
	newBrush.SetResourceObject(InResoueceObject);
	newBrush.DrawAs = ESlateBrushDrawType::Image;
	Img_Skill->SetBrush(newBrush);

	//Img_Cover->SetVisibility(ESlateVisibility::Hidden);
}

void USkillBoxWidget::UpdateCoolTime(float leftTime, float totalTime)
{
	float percent = leftTime / totalTime;

	UpdateImg_Skill(percent);
	UpdateImg_Cover(percent);
	
	UpdateText_Cooltime(leftTime);
}

void USkillBoxWidget::UpdateIsCharged(bool bIsCharged)
{
	if (!Img_Skill) return;
	
	if (bIsCharged)
	{
		Img_Skill->SetOpacity(1.f); // 완전 불투명
	}
	else
	{
		Img_Skill->SetOpacity(0.5f);
	}
}

// ======== PRIVATE ============

void USkillBoxWidget::UpdateImg_Skill(float percent)
{
	if (percent <= 0.f)
	{
		if (Img_Skill)
			Img_Skill->SetOpacity(0.f); // 블러X (투명하게)
	}
}

void USkillBoxWidget::UpdateImg_Cover(float percent)
{
	SetCoverMaterialScalarParam("Percent", percent);
	// if (percent <= 0.f)
	// {
	// 	if (Img_Cover)
	// 		Img_Cover->SetOpacity(0.f);
	// }
}

void USkillBoxWidget::UpdateText_Cooltime(float leftTime)
{
}

void USkillBoxWidget::SetCoverMaterialScalarParam(FName paramName, float value)
{
	if (!Img_Cover)
	{
		PRINTLOG_CSW(Error, TEXT("!Img_Cover"));
		return;
	}
	auto dm = Img_Cover->GetDynamicMaterial();
	if (!dm)
	{
		PRINTLOG_CSW(Error, TEXT("!Img_Cover->GetDynamicMaterial()"));
		return;
	}
	dm->SetScalarParameterValue(paramName, value);
}
