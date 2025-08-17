// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerState/BangarangPlayerState.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "GameState/TeamBattleGameState.h"
#include "GameState/WaitingRoomGameState.h"
#include "Net/UnrealNetwork.h"

void ABangarangPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABangarangPlayerState, MyMemberInfo);
}

void ABangarangPlayerState::OnRep_MyMemberInfo()
{
	auto* teamInfo = GetTeamInfo();
	if (!teamInfo)
	{
		PRINTLOG_CSW(Error, TEXT("GetTeamInfo() is nullptr.."));
		return;
	}
	
	if (ABangarangPlayerController* bangarangPC = Cast<ABangarangPlayerController>(GetOwner()))
	{
		bangarangPC->TryInitializeAllHPBars();
	}
}

void ABangarangPlayerState::SeamlessTravelTo(class APlayerState* NewPlayerState)
{
	Super::SeamlessTravelTo(NewPlayerState);
	if (ABangarangPlayerState* NewPS = Cast<ABangarangPlayerState>(NewPlayerState))
	{
		NewPS->MyMemberInfo = MyMemberInfo;
		NewPS->InitTeamInfo(MyMemberInfo.TeamID, MyMemberInfo.MemberID);
		PRINTLOG_CSW(Warning, TEXT("SeamlessTravelTo"));
	}
}

/* 게임모드의 PostLogin에서 호출됨 */
void ABangarangPlayerState::InitTeamInfo(int32 teamID, int32 memberID)
{
	MyMemberInfo.TeamID = teamID;
	MyMemberInfo.MemberID = memberID;
	MyMemberInfo.bIsBot = false;

	MyMemberInfo.UniqueNetID = GetUniqueId();
}

void ABangarangPlayerState::ChangeTeamInfo(int32 newTeamID, int32 newMemberID)
{
	PRINTLOG_CSW(Warning, TEXT("ChangeTeamInfo - Begin"));
	MyMemberInfo.TeamID = newTeamID;
	MyMemberInfo.MemberID = newMemberID;
	PRINTLOG_CSW(Warning, TEXT("ChangeTeamInfo - End"));
}

inline int32 ABangarangPlayerState::GetTeamID() const
{
	return MyMemberInfo.TeamID;
}

inline int32 ABangarangPlayerState::GetMemberID() const
{
	return MyMemberInfo.MemberID;
}

FTeamInfo* ABangarangPlayerState::GetTeamInfo() const 
{
	AGameStateBase* gs = GetWorld()->GetGameState();
	if (auto teamBattleGS = Cast<ATeamBattleGameState>(gs))
	{
		if (teamBattleGS->GetTeamInfos().IsValidIndex(MyMemberInfo.TeamID))
			return &teamBattleGS->GetTeamInfos()[MyMemberInfo.TeamID];
	}
	else if (auto waitingRoomGS = Cast<AWaitingRoomGameState>(gs))
	{
		if (waitingRoomGS->GetTeamInfos().IsValidIndex(MyMemberInfo.TeamID))
			return &waitingRoomGS->GetTeamInfos()[MyMemberInfo.TeamID];
	}
	return nullptr;
}

void ABangarangPlayerState::InitializePlayerNameAndJoinTeam(const FString& playerName)
{
	MyMemberInfo.MemberName = playerName;
	if (auto gs = GetWorld()->GetGameState<AWaitingRoomGameState>())
	{
		gs->AddNewMemberToTeam(MyMemberInfo);
	}
	else
		PRINTLOG_CSW(Error, TEXT("GameState not found"));
}

// void ABangarangPlayerState::SetIsSpectator(bool bNewSpectator)
// {
// 	bIsSpectator = bNewSpectator;
// }
