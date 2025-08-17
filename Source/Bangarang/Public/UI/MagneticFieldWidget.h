// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MagneticFieldWidget.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UMagneticFieldWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetProgressBar_TimePercent(bool bShrinking, float percent);
	void SetTxt_Time(FText time);
	
protected:

	UPROPERTY(meta = (BindWidget))
	class UProgressBar* ProgressBar_Time;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Txt_Time;
	
};
