// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LobbyWidget.h"
#include "Blueprint/UserWidget.h"
#include "Game/BangarangGameInstance.h"
#include "StartScreenWidget.generated.h"

class UImage;
class UThrobber;
class UBangarangGameInstance;
class ULobbyWidget;
class UCanvasPanel;
class USessionSlotWidget;
class UScrollBox;
class UEditableTextBox;
class UButton;
class UEditableText;
/**
 * 
 */
UCLASS()
class BANGARANG_API UStartScreenWidget : public UUserWidget
{
	GENERATED_BODY()
	
	UStartScreenWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;
	void SetupButtonStyles();

public:
	//FOnScreenChanged onScreenChanged;

private:
	UPROPERTY()
	TObjectPtr<UBangarangGameInstance> GI;

public:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UEditableTextBox> TxtBox_MyName;
	
	// 방생성
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_OpenCreateRoom;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_CloseCreateRoom;
	
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UEditableTextBox> TxtBox_RoomName;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_CreateRoom;

	// 방 찾기 
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_RefreshRoomList;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category = "UI")
	TObjectPtr<UScrollBox> ScrollBox_RoomList;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<USessionSlotWidget> SessionSlotWidgetClass;

	//
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TObjectPtr<UCanvasPanel> CanvasPanel_CreateRoom;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	TObjectPtr<UThrobber> Throbber_Refresh;

	// UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	// TObjectPtr<UImage> Img_Block;
private:
	 // 콜백 함수
	UFUNCTION() void OnBtn_RefreshRoomListClicked(); // 새로고침
	UFUNCTION() void OnBtn_OpenCreateRoomClicked(); // 방 생성 창 열기
	UFUNCTION()	void OnBtn_CreateRoomClicked(); // 방 생성
	UFUNCTION()	void OnBtn_CloseCreateRoomClicked(); // 방 생성 창 닫기
	
	UFUNCTION()	void OnSearchCompleted(const struct FSessionInfo& sessionInfo);
	UFUNCTION()	void OnSearchStateChanged(bool bSearching);

	//UFUNCTION() void OnTxtBox_RoomNameTextChanged(const FText& newText); // 방 이름 텍스트 변경 시
	UFUNCTION() void OnTxtBox_MyNameTextChanged(const FText& newText); // 내 이름 텍스트 변경 시
};
