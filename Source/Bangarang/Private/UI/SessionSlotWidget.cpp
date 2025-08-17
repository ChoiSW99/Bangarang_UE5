// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/SessionSlotWidget.h"

#include "Bangarang.h"
#include "Components/Button.h"
#include "Game/BangarangGameInstance.h"
#include "Components/TextBlock.h"


void USessionSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Btn_Join->OnClicked.AddDynamic(this, &USessionSlotWidget::OnBtn_JoinClicked);
}

void USessionSlotWidget::SetupButtonStyles()
{
	USlateWidgetStyleAsset* SlateAsset = LoadObject<USlateWidgetStyleAsset>(
		nullptr, TEXT("/Game/SW/WBP/WS_DefaultButton.WS_DefaultButton"));

	if (!SlateAsset)
	{
		PRINTLOG_CSW(Error, TEXT("Error - !SlateAsset"));
		return;
	};
	const FButtonStyle* ButtonStyle = SlateAsset->GetStyle<FButtonStyle>();
	Btn_Join->SetStyle(*ButtonStyle);
}


void USessionSlotWidget::SetSessionInfo(const struct FSessionInfo& sessionInfo)
{
	Txt_RoomName->SetText(FText::FromString(sessionInfo.RoomName));
	//Txt_HostName->SetText(FText::FromString(sessionInfo.HostName));
	Txt_PlayerCount->SetText(FText::FromString(sessionInfo.PlayerCount));
	//Txt_PingSpeed->SetText(FText::FromString(FString::FromInt(sessionInfo.PingSpeed)+"ms"));

	sessionNumber = sessionInfo.Index;
}

void USessionSlotWidget::OnBtn_JoinClicked()
{
	 PRINTLOG(Log, TEXT("방 참여 %d"), sessionNumber);
	auto gi = Cast<UBangarangGameInstance>(GetWorld()->GetGameInstance());
	if (gi)
		gi->JoinOtherSession(sessionNumber); // Join 성공 시, gi의 RoomName 설정됨
	Btn_Join->SetIsEnabled(false);
}
