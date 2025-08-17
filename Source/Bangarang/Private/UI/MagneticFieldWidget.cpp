// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MagneticFieldWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UMagneticFieldWidget::SetProgressBar_TimePercent(bool bShrinking, float percent)
{
	if (bShrinking)
		ProgressBar_Time->SetFillColorAndOpacity(FLinearColor::Red);
	else
		ProgressBar_Time->SetFillColorAndOpacity(FLinearColor::Green);

	ProgressBar_Time->SetPercent(percent);
}

void UMagneticFieldWidget::SetTxt_Time(FText time)
{
	Txt_Time->SetText(time);
}
