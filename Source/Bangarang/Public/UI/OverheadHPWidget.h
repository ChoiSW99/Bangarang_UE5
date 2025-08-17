// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/TeamInfo.h"
#include "MW/Components/StatusComponent.h"
#include "OverheadHPWidget.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UOverheadHPWidget : public UUserWidget
{
	GENERATED_BODY()


	UOverheadHPWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual bool Initialize() override;

public:
	void InitializeDivider(UStatusComponent* StatusComp);
	void UpdatePlayerName(FText newName);
	void UpdateHP(float health, float maxHealth);
	void InitializeColor(FLinearColor Color);
	bool UpdateDivider(float maxHealth, float dividerAmount);

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStatusComponent> StatusComponentRef;
	bool bDividerInitialized {false};
	FTimerHandle TimerHandle;
	virtual void BeginDestroy() override;

	void UpdateMagazineAndColor(int num);
	void SetMagazinUIVisibility(bool visible);

protected:
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* HealthBar;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Txt_PlayerName;
	
	UPROPERTY(meta = (BindWidget))
	class UHorizontalBox* HorizontalBox_Divider;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UHPDividerWidget> HPDividerWidgetClass;

	UPROPERTY(meta = (BindWidget))
	class UShotgunMagazineUI* WBP_ShotgunMagazineUI;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	float DivideAmount { 10.f};
};
