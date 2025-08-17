// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HPDividerWidget.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UHPDividerWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	class USizeBox* RootSizeBox;

	void SetFixedWidth(float width);
};
