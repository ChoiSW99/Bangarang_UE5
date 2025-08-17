// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WaitingRoomWidget.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "PlayerController/WaitingRoomPlayerController.h"
#include "UI/TeamMemberListWidget.h"

void UWaitingRoomWidget::NativeConstruct()
{
	Super::NativeConstruct();

	 // 자식 위젯 중 UTeamMemberListWidget만 찾아서 추가
	TArray<UWidget*> childWidgets;
	this->WidgetTree->GetAllWidgets(childWidgets);

	for (auto childWidget : childWidgets)
	{
		if (UTeamMemberListWidget* memberListWidget = Cast<UTeamMemberListWidget>(childWidget))
		{
			TeamMemberLists.Add(memberListWidget);
		}
	}

	auto pc = GetOwningPlayer();
	if (pc->HasAuthority())
	{
		WidgetSwitcher->SetActiveWidgetIndex(0);
		Btn_GameReady->SetIsEnabled(false);

		Btn_GameStart->SetIsEnabled(true);
		Btn_GameStart->OnClicked.AddDynamic(this, &UWaitingRoomWidget::OnBtn_GameStartClicked);
		
		Btn_AddBot->SetIsEnabled(true);
		Btn_AddBot->OnClicked.AddDynamic(this, &UWaitingRoomWidget::OnBtn_AddBotClicked);
		Btn_LeaveRoom->SetIsEnabled(false);
		Btn_LeaveRoom->SetVisibility(ESlateVisibility::Hidden);
		//Btn_LeaveRoom->OnClicked.AddDynamic(this, &UWaitingRoomWidget::OnBtn_LeaveRoomClicked);
	}
	else
	{
		WidgetSwitcher->SetActiveWidgetIndex(1);
		Btn_GameStart->SetIsEnabled(false);
		Btn_AddBot->SetIsEnabled(false);

		Btn_LeaveRoom->SetIsEnabled(false);
		Btn_LeaveRoom->SetVisibility(ESlateVisibility::Hidden);
		Btn_GameReady->OnClicked.AddDynamic(this, &UWaitingRoomWidget::OnBtn_GameReadyClicked);
	}
	
	Btn_GameReady->SetVisibility(ESlateVisibility::Hidden);
	Btn_AddBot->SetVisibility(ESlateVisibility::Hidden);
	Btn_LeaveRoom->SetVisibility(ESlateVisibility::Hidden);
}

void UWaitingRoomWidget::SetupButtonStyles()
{
	PRINTLOG_CSW(Warning, TEXT("SetupButtonStyles"));
	// USlateWidgetStyleAsset* SlateAsset = LoadObject<USlateWidgetStyleAsset>(
	// 	nullptr, TEXT("/Game/SW/WBP/WS_DefaultButton.WS_DefaultButton"));
	//
	// if (!SlateAsset)
	// {
	// 	PRINTLOG_CSW(Error, TEXT("Error - !SlateAsset"));
	// 	return;
	// };
	// const FButtonStyle* ButtonStyle = SlateAsset->GetStyle<FButtonStyle>();
	// Btn_GameStart->SetStyle(*ButtonStyle);
	// Btn_AddBot->SetStyle(*ButtonStyle);
	// Btn_GameReady->SetStyle(*ButtonStyle);
}

void UWaitingRoomWidget::UpdateWidget(const TArray<FTeamInfo>& teamInfos)
{
	PRINTLOG_CSW(Warning, TEXT("UpdateWidget - Begin"));
	PRINTLOG_CSW(Warning, TEXT("TeamInfos Num: %d"), teamInfos.Num());

	for (int tID = 0; tID < teamInfos.Num(); tID++)
	{
		const FTeamInfo& teamInfo = teamInfos[tID];
		PRINTLOG(Warning, TEXT("TeamID: %d, TeamName: %s, Members: %d"),
			teamInfo.TeamID, *teamInfo.TeamName, teamInfo.MemberInfos.Num());

		if (TeamMemberLists.IsValidIndex(tID))
			TeamMemberLists[tID]->UpdateTeamInfo(teamInfo);
	}

	Txt_RoomName->SetText(FText::FromString(GetGameInstance<UBangarangGameInstance>()->currentRoomName));
	PRINTLOG_CSW(Warning, TEXT("UpdateWidget - End"));
}

void UWaitingRoomWidget::OnBtn_GameStartClicked()
{
	PRINTLOG_CSW(Warning, TEXT("OnBtn_GameStartClicked"));

	AWaitingRoomPlayerController* waitingRoomPC = Cast<AWaitingRoomPlayerController>(GetOwningPlayer());
	if (waitingRoomPC && waitingRoomPC->HasAuthority())
	{
		waitingRoomPC->ServerRPC_StartGame();  // 서버 RPC 호출
	}
}

void UWaitingRoomWidget::OnBtn_GameReadyClicked()
{
}

void UWaitingRoomWidget::OnBtn_AddBotClicked()
{
}

void UWaitingRoomWidget::OnBtn_LeaveRoomClicked()
{
	if (auto bgrGI = GetGameInstance<UBangarangGameInstance>())
	{
		bgrGI->DestroyMySession();
	}
}
