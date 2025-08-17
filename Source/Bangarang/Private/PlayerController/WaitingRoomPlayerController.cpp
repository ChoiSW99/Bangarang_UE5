// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerController/WaitingRoomPlayerController.h"

#include "Bangarang.h"
#include "Components/Button.h"
#include "Game/BangarangGameInstance.h"
#include "GameState/WaitingRoomGameState.h"
#include "PlayerState/BangarangPlayerState.h"
#include "UI/TeamMemberListWidget.h"
#include "UI/WaitingRoomWidget.h"

AWaitingRoomPlayerController::AWaitingRoomPlayerController()
{
	ConstructorHelpers::FClassFinder<UUserWidget> temp (TEXT("/Game/SW/WBP/WaitingRoom/WBP_WaitingRoom.WBP_WaitingRoom_C"));
	if (temp.Succeeded())
		WidgetClass = temp.Class;	
}

void AWaitingRoomPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		if (auto gi = Cast<UBangarangGameInstance>(GetGameInstance()))
		{
			PRINTLOG_CSW(Warning, TEXT("gi->mySessionName=%s"), *gi->mySessionName);
			ServerRPC_InitializePlayerName(gi->mySessionName);
		}
		ShowCurrentMainWidget();
		ServerRPC_UpdateRoomUI();
	}
	
	if (auto wrGS = GetWorld()->GetGameState<AWaitingRoomGameState>())
	{
	    wrGS->OnTeamInfosChanged.AddDynamic(this, &AWaitingRoomPlayerController::OnTeamInfosChanged);
	}
}

void AWaitingRoomPlayerController::OnTeamInfosChanged(const TArray<FTeamInfo>& TeamInfos)
{
	if (auto wrWidget = Cast<UWaitingRoomWidget>(CurrentMainWidget))
		wrWidget->UpdateWidget(TeamInfos);
}

void AWaitingRoomPlayerController::PostNetInit()
{
	Super::PostNetInit();
}

/* ShowUI 내부에서 호출됨 */
void AWaitingRoomPlayerController::OnWidgetCreated()
{
	Super::OnWidgetCreated();
	
	PRINTLOG_CSW(Warning, TEXT("OnWidgetCreated - Begin"));
	if (!IsLocalController()) return;

	if (HasAuthority())
	{
		if (auto wrGS = GetWorld()->GetGameState<AWaitingRoomGameState>())
			MultiRPC_UpdateRoomUI_Implementation(wrGS->GetTeamInfos());
		else
			PRINTLOG_CSW(Error, TEXT("WaitingRoomGameState == nullptr"));

	}
	else
	{
		ServerRPC_UpdateRoomUI();
	}

	// // UI 세팅
	// auto wrWidget = Cast<UWaitingRoomWidget>(CurrentMainWidget);
	// if (wrWidget)
	// {
	// 	if (HasAuthority())
	// 	{
	// 		for (auto teamMemberList : wrWidget->TeamMemberLists)
	// 		{
	// 			teamMemberList->Btn_AddBot1->SetVisibility(ESlateVisibility::Visible);
	// 			teamMemberList->Btn_AddBot2->SetVisibility(ESlateVisibility::Visible);
	// 		}
	// 	}
	// 	else
	// 	{
	// 		for (auto teamMemberList : wrWidget->TeamMemberLists)
	// 		{
	// 			teamMemberList->Btn_AddBot1->SetVisibility(ESlateVisibility::Hidden);
	// 			teamMemberList->Btn_AddBot2->SetVisibility(ESlateVisibility::Hidden);
	// 		}
	// 	}
	// }

	PRINTLOG_CSW(Warning, TEXT("OnWidgetCreated - End"));
}

void AWaitingRoomPlayerController::ServerRPC_InitializePlayerName_Implementation(const FString& playerName)
{
	PRINTLOG_CSW(Warning, TEXT("ServerRPC_SetPlayerName - Begin"));
	if (ABangarangPlayerState* ps = Cast<ABangarangPlayerState>(PlayerState))
		ps->InitializePlayerNameAndJoinTeam(playerName);
	PRINTLOG_CSW(Warning, TEXT("ServerRPC_SetPlayerName - End"));
}

void AWaitingRoomPlayerController::ShowCurrentMainWidget()
{
	if (!IsLocalController()) return;
	
	PRINTLOG_CSW(Warning, TEXT("ClientRPC_ShowUI"));
	if (!WidgetClass)
	{
		PRINTLOG_CSW(Error, TEXT("!WidgetClass"));
		return;
	}

	Super::ShowCurrentMainWidget();
	// 입력 모드
	bShowMouseCursor = true;
	FInputModeUIOnly inputMode;
	SetInputMode(inputMode);
}

// AddBot은 서버에서만 가능
void AWaitingRoomPlayerController::AddBot(int32 teamID, int32 memberID)
{
	PRINTLOG_CSW(Warning, TEXT("AddBot - Begin: TeamID=%d, MemberID=%d"), teamID, memberID);
	if (!HasAuthority())
	{
		PRINTLOG_CSW(Error, TEXT("AddBot: No server authority"));
		return;
	}
	auto waitingRoomGS = GetWorld()->GetGameState<AWaitingRoomGameState>();
	if (!waitingRoomGS)
	{
		PRINTLOG_CSW(Error, TEXT("AddBot: WaitingRoomGameState is nullptr"));
		return;
	}

	waitingRoomGS->AddBot(teamID, memberID);
	MultiRPC_UpdateRoomUI(waitingRoomGS->GetTeamInfos());
	
	PRINTLOG_CSW(Warning, TEXT("AddBot - End"));
}

void AWaitingRoomPlayerController::RemoveBot(int32 teamID, int32 memberID)
{
	PRINTLOG_CSW(Warning, TEXT("AddBot - Begin: TeamID=%d, MemberID=%d"), teamID, memberID);
	if (!HasAuthority())
	{
		PRINTLOG_CSW(Error, TEXT("AddBot: No server authority"));
		return;
	}
	auto waitingRoomGS = GetWorld()->GetGameState<AWaitingRoomGameState>();
	if (!waitingRoomGS)
	{
		PRINTLOG_CSW(Error, TEXT("AddBot: WaitingRoomGameState is nullptr"));
		return;
	}
	
	waitingRoomGS->RemoveBot(teamID, memberID);
	MultiRPC_UpdateRoomUI(waitingRoomGS->GetTeamInfos());
	
	PRINTLOG_CSW(Warning, TEXT("AddBot - End"));
}

void AWaitingRoomPlayerController::ServerRPC_UpdateRoomUI_Implementation()
{
	if (auto wrGS = GetWorld()->GetGameState<AWaitingRoomGameState>())
	{
		MultiRPC_UpdateRoomUI(wrGS->GetTeamInfos());
		for (int tID = 0; tID < wrGS->GetTeamInfos().Num(); tID++)
		{
			const FTeamInfo& teamInfo = wrGS->GetTeamInfos()[tID];
			PRINTLOG_CSW(Warning, TEXT("TeamID: %d, TeamName: %s, Members: %d"), teamInfo.TeamID, *teamInfo.TeamName, teamInfo.MemberInfos.Num());
			PRINTLOG_CSW(Warning, TEXT("MemberName : %s"), *teamInfo.MemberInfos[0].MemberName);
			PRINTLOG_CSW(Warning, TEXT("MemberName : %s"), *teamInfo.MemberInfos[1].MemberName);
		}
	}
	else
	{
		PRINTLOG_CSW(Warning, TEXT("GetWorld()->GetGameState<AWaitingRoomGameState>() == nullptr.."));
	}
}

void AWaitingRoomPlayerController::MultiRPC_UpdateRoomUI_Implementation(const TArray<FTeamInfo>& teamInfos)
{
	PRINTLOG_CSW(Warning, TEXT("MultiRPC_UpdateRoomUI - Begin"));
	if (!CurrentMainWidget)
	{
		PRINTLOG_CSW(Error, TEXT("CurrentMainWidget not exist"));
		return;
	}
	// 대기방 팀 정보 업데이트
	auto wrWidget = Cast<UWaitingRoomWidget>(CurrentMainWidget);

	if (!wrWidget)
	{
		PRINTLOG_CSW(Error, TEXT("UWaitingRoomWidget not exist"));
		return;
	}
	wrWidget->UpdateWidget(teamInfos);
	for (int tID = 0; tID < teamInfos.Num(); tID++)
	{
		const FTeamInfo& teamInfo = teamInfos[tID];
		PRINTLOG_CSW(Warning, TEXT("TeamID: %d, TeamName: %s, Members: %d"), teamInfo.TeamID, *teamInfo.TeamName, teamInfo.MemberInfos.Num());
		PRINTLOG_CSW(Warning, TEXT("MemberName : %s"), *teamInfo.MemberInfos[0].MemberName);
		PRINTLOG_CSW(Warning, TEXT("MemberName : %s"), *teamInfo.MemberInfos[1].MemberName);
	}
	PRINTLOG_CSW(Warning, TEXT("MultiRPC_UpdateRoomUI - End"));
}

void AWaitingRoomPlayerController::ServerRPC_ChangeTeam_Implementation(int32 newTeamId, int32 newMemberId)
{
	PRINTLOG_CSW(Warning, TEXT("ServerRPC_ChangeTeam - Begin"));
	auto ps = GetPlayerState<ABangarangPlayerState>();
	auto waitingRoomGS = GetWorld()->GetGameState<AWaitingRoomGameState>();

	if (!ps || !waitingRoomGS)
	{
		PRINTLOG_CSW(Warning, TEXT("!ps || !gs")); return;
	}

	if (!waitingRoomGS->IsSlotEmpty(newTeamId, newMemberId)) return;
	
	waitingRoomGS->ChangeTeam(ps, newTeamId, newMemberId);
	ps->ChangeTeamInfo(newTeamId, newMemberId);
	PRINTLOG_CSW(Warning, TEXT("ServerRPC_ChangeTeam - End"));
}

void AWaitingRoomPlayerController::ServerRPC_StartGame_Implementation()
{
	PRINTLOG_CSW(Warning, TEXT("ServerRPC_StartGame - Begin"));
	auto waitingRoomGS = GetWorld()->GetGameState<AWaitingRoomGameState>();
	if (waitingRoomGS)
		waitingRoomGS->SaveTeamInfos();
	GetWorld()->ServerTravel("/Game/SW/Maps/TeamBattleMap?listen", true);
}
