// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/StartScreenWidget.h"

#include "Bangarang.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"
#include "Components/Throbber.h"
#include "Game/BangarangGameInstance.h"
#include "PlayerState/BangarangPlayerState.h"
#include "UI/SessionSlotWidget.h"

UStartScreenWidget::UStartScreenWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ConstructorHelpers::FClassFinder<UUserWidget> TempClass(TEXT("/Game/SW/WBP/Lobby/WBP_SessionSlot.WBP_SessionSlot_C"));
	if (TempClass.Succeeded())
	{
		SessionSlotWidgetClass = TempClass.Class;
	}
}

void UStartScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	CanvasPanel_CreateRoom->SetVisibility(ESlateVisibility::Hidden); // 방생성 창 꺼놓기
	
	GI = CastChecked<UBangarangGameInstance>(GetWorld()->GetGameInstance());
	GI->onSearchCompleted.AddDynamic(this, &UStartScreenWidget::OnSearchCompleted);
	GI->onSearchStateChanged.AddDynamic(this, &UStartScreenWidget::OnSearchStateChanged);

	// 버튼 콜백 바인딩
	Btn_RefreshRoomList->OnClicked.AddDynamic(this, &UStartScreenWidget::OnBtn_RefreshRoomListClicked);
	Btn_OpenCreateRoom->OnClicked.AddDynamic(this, &UStartScreenWidget::OnBtn_OpenCreateRoomClicked);
	Btn_CloseCreateRoom->OnClicked.AddDynamic(this, &UStartScreenWidget::OnBtn_CloseCreateRoomClicked);
	Btn_CreateRoom->OnClicked.AddDynamic(this, &UStartScreenWidget::OnBtn_CreateRoomClicked);

	// 텍스트 콜백 바인딩
	//TxtBox_RoomName->OnTextChanged.AddDynamic(this, &UStartScreenWidget::OnTxtBox_RoomNameTextChanged);
	TxtBox_MyName->OnTextChanged.AddDynamic(this, &UStartScreenWidget::OnTxtBox_MyNameTextChanged);

	ScrollBox_RoomList->ClearChildren();

	Throbber_Refresh->SetVisibility(ESlateVisibility::Hidden);

	//Img_Block->SetVisibility(ESlateVisibility::Hidden);
}

void UStartScreenWidget::SetupButtonStyles()
{
	PRINTLOG_CSW(Warning, TEXT("SetupButtonStyles"));
	USlateWidgetStyleAsset* SlateAsset = LoadObject<USlateWidgetStyleAsset>(
		nullptr, TEXT("/Game/SW/WBP/WS_DefaultButton.WS_DefaultButton"));

	if (!SlateAsset)
	{
		PRINTLOG_CSW(Error, TEXT("Error - !SlateAsset"));
		return;
	};
	const FButtonStyle* ButtonStyle = SlateAsset->GetStyle<FButtonStyle>();
	Btn_OpenCreateRoom->SetStyle(*ButtonStyle);
	Btn_CreateRoom->SetStyle(*ButtonStyle);
	Btn_RefreshRoomList->SetStyle(*ButtonStyle);
}

void UStartScreenWidget::OnSearchCompleted(const struct FSessionInfo& sessionInfo)
{
	auto slotWidget = CreateWidget<USessionSlotWidget>(this, SessionSlotWidgetClass);
	slotWidget->SetSessionInfo(sessionInfo);
	
	ScrollBox_RoomList->AddChild(slotWidget);
    Throbber_Refresh->SetVisibility(ESlateVisibility::Hidden);
}

void UStartScreenWidget::OnSearchStateChanged(bool bSearching)
{
	Btn_RefreshRoomList->SetIsEnabled(!bSearching);
	Btn_OpenCreateRoom->SetIsEnabled(!bSearching);
	Throbber_Refresh->SetVisibility(bSearching ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}


void UStartScreenWidget::OnBtn_RefreshRoomListClicked()
{
	PRINTLOG(Log, TEXT("방 목록 새로고침"));

	ScrollBox_RoomList->ClearChildren();
	GI->FindOtherSession();
	Throbber_Refresh->SetVisibility(ESlateVisibility::Visible);
}

void UStartScreenWidget::OnBtn_OpenCreateRoomClicked()
{
	if (CanvasPanel_CreateRoom->GetVisibility() == ESlateVisibility::Hidden
		 && !GI->bFindingOtherSession)
		CanvasPanel_CreateRoom->SetVisibility(ESlateVisibility::Visible);	
}

void UStartScreenWidget::OnBtn_CloseCreateRoomClicked()
{
	CanvasPanel_CreateRoom->SetVisibility(ESlateVisibility::Hidden);
}

void UStartScreenWidget::OnBtn_CreateRoomClicked()
{
	PRINTLOG(Log, TEXT("방 생성 버튼 클릭"));

	GI->currentRoomName = TxtBox_RoomName->GetText().ToString();
	if (GI->currentRoomName.IsEmpty())
	{
		int32 RandomNumber = FMath::RandRange(1000, 9999);
		GI->currentRoomName = FString::Printf(TEXT("방%04d"), RandomNumber);
	}
	PRINTLOG(Log, TEXT("방 제목 : %s"), *TxtBox_RoomName->GetText().ToString());
	GI->CreateMySession(GI->currentRoomName, 8);
}

// void UStartScreenWidget::OnTxtBox_RoomNameTextChanged(const FText& newText)
// {
// 	//GI->currentRoomName = newText.ToString();
// }

void UStartScreenWidget::OnTxtBox_MyNameTextChanged(const FText& newText)
{
	GI->mySessionName = newText.ToString();
}
