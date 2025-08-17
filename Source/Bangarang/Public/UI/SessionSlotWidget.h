// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LobbyWidget.h"
#include "Blueprint/UserWidget.h"
#include "SessionSlotWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class BANGARANG_API USessionSlotWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
	void SetupButtonStyles();

public:
	void SetSessionInfo(const struct FSessionInfo& sessionInfo);

public:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_RoomName;

	// UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	// TObjectPtr<UTextBlock> Txt_HostName;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_PlayerCount;

	// UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	// TObjectPtr<UTextBlock> Txt_PingSpeed;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_Join;

private:
	int32 sessionNumber; 
	UFUNCTION() void OnBtn_JoinClicked();
};
