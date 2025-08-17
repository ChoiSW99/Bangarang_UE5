// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LobbyWidget.h"
#include "Blueprint/UserWidget.h"
#include "TitleScreenWidget.generated.h"

class UUIManagerGISubsystem;
class UBangarangGameInstance;
class ULobbyWidget;
class UButton;
class UTextBlock;
class UImage;
/**
 * 
 */



UCLASS()
class BANGARANG_API UTitleScreenWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	FOnScreenChanged onScreenChanged;
	//FOnBtn_Clicked OnBtnOptionClicked;
	//FOnBtn_Clicked OnBtnGameExitClicked;

public:
	//UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	//TObjectPtr<UTextBlock> Txt_Title;
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_GameStart;	// 뛰어들기 버튼

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_Option;		// 설정 버튼

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_GameExit;	// 도망치기 버튼

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UImage> Img_Background;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	TObjectPtr<UUIManagerGISubsystem> UISubsystem;

private:
	void SetupButtonStyles(); 
	
	UFUNCTION() void OnBtn_GameStartClicked();
	UFUNCTION() void OnBtn_OptionClicked();
	UFUNCTION() void OnBtn_GameExitClicked();

};
