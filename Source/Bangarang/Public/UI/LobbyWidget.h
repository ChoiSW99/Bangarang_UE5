// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/BangarangGameInstance.h"
#include "LobbyWidget.generated.h"

class UWidgetSwitcher;
class UStartScreenWidget;
class UTitleScreenWidget;
class USessionSlotWidget;
class UScrollBox;
class UEditableText;
class UBangarangGameInstance;
class UButton;
/**
 * 
 */

UENUM(BlueprintType)
enum class EScreenState : uint8
{
	TitleScreen,
	StartScreen
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScreenChanged, EScreenState, state);

UCLASS()
class BANGARANG_API ULobbyWidget : public UUserWidget/*, public ILevelUI*/
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	// 
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UTitleScreenWidget> TitleScreenWidget;
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UStartScreenWidget> StartScreenWidget;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UWidgetSwitcher> WidgetSwitcher;
	
	UPROPERTY(VisibleAnywhere, Category = "UI")
	TObjectPtr<UBangarangGameInstance> GI;

	UFUNCTION()
	void ShowStartScreen();

	UFUNCTION()
	void ShowTitleScreen();
};
