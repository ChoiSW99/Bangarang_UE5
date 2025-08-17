// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShotgunMagazineUI.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UShotgunMagazineUI : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateMagazine(int num);
	void UpdateColor(int num);

protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* txt_Magazine;
	
};
