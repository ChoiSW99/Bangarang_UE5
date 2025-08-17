// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HPDividerWidget.h"

#include "Components/SizeBox.h"

void UHPDividerWidget::SetFixedWidth(float width)
{
	if (RootSizeBox)
	{
		RootSizeBox->SetWidthOverride(width);
	}
}

