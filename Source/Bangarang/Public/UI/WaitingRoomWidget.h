// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/TeamInfo.h"
#include "WaitingRoomWidget.generated.h"

class UTextBlock;
class UButton;
class UTeamMemberListWidget;
class UWidgetSwitcher;
/**
 * 
 */
UCLASS()
class BANGARANG_API UWaitingRoomWidget : public UUserWidget/*, public ILevelUI*/
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	void SetupButtonStyles();

public:
	void UpdateWidget(const TArray<FTeamInfo>& teamInfos);
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UWidgetSwitcher> WidgetSwitcher;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_GameStart;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_GameReady;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_AddBot;

	TArray<TObjectPtr<UTeamMemberListWidget>> TeamMemberLists;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_RoomName;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_LeaveRoom;

protected:
	UFUNCTION()
	void OnBtn_GameStartClicked();
	UFUNCTION()
	void OnBtn_GameReadyClicked();
	UFUNCTION()
	void OnBtn_AddBotClicked();
	UFUNCTION()
	void OnBtn_LeaveRoomClicked();
};
