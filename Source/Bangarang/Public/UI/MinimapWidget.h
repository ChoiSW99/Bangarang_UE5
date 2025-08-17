// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MinimapWidget.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class BANGARANG_API UMinimapWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> Img_Minimap;
	
public:
	void SetupMinimap(UTextureRenderTarget2D* renderTarget);
};
