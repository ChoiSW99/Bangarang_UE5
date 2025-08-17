// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/WaitingRoomGameMode.h"

#include "PlayerController/WaitingRoomPlayerController.h"
#include "Bangarang.h"
#include "GameState/WaitingRoomGameState.h"
#include "PlayerState/BangarangPlayerState.h"

AWaitingRoomGameMode::AWaitingRoomGameMode()
{
	bUseSeamlessTravel = true;

	DefaultPawnClass = nullptr;
	GameStateClass = AWaitingRoomGameState::StaticClass();
	PlayerStateClass = ABangarangPlayerState::StaticClass();
	PlayerControllerClass = AWaitingRoomPlayerController::StaticClass();
}

void AWaitingRoomGameMode::InitGameState()
{
	Super::InitGameState();
	MakeInitialTeamInfos();
}

void AWaitingRoomGameMode::MakeInitialTeamInfos()
{
	auto waitingRoomGS = GetGameState<AWaitingRoomGameState>();
	if (!waitingRoomGS || waitingRoomGS->HasInitializedTeams())
		return;
	
	waitingRoomGS->InitTeamSettings(MaxTeamNum, MaxMemberNumPerTeam);
	
	for (int newTeamID=0; newTeamID < MaxTeamNum; ++newTeamID)
	{
		FTeamInfo teamInfo;
		teamInfo.TeamID = newTeamID;
		teamInfo.TeamName = FString::Printf(TEXT("팀 %d"), newTeamID);
		teamInfo.Color = FLinearColor(FMath::RandRange(0.f, 1.f), FMath::RandRange(0.f, 1.f), FMath::RandRange(0.f, 1.f));
		
		teamInfo.MemberInfos.SetNum(MaxMemberNumPerTeam);
		teamInfo.bExistMember.SetNum(MaxMemberNumPerTeam);

		waitingRoomGS->AddTeamInfo(teamInfo); // GameState에 반영
	}
}

/* 방 입장 */
void AWaitingRoomGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	
	auto gs = GetGameState<AWaitingRoomGameState>();
	auto newPC = Cast<AWaitingRoomPlayerController>(NewPlayer);
	auto newPS = newPC ? Cast<ABangarangPlayerState>(newPC->PlayerState) : nullptr;
	if (!gs || !newPC || !newPS) return;
	
	int32 newTeamID, newMemberID;

	if (!gs->FindEmptyTeamSlot(newTeamID, newMemberID))
	{
		PRINTLOG_CSW(Error, TEXT("No empty team slot found"));
		return;
	}
	PRINTLOG_CSW(Error, TEXT("newTeamId:%d / newMemberId:%d"), newTeamID, newMemberID);
	
	newPS->InitTeamInfo(newTeamID, newMemberID);
}

bool AWaitingRoomGameMode::FindEmptyTeamSlot(int32& teamID, int32& memberID)
{
	auto waitingRoomGS = GetGameState<AWaitingRoomGameState>();
	for (int tID = 0; tID < MaxTeamNum; ++tID)
	{
		for (int mID = 0; mID < MaxMemberNumPerTeam; ++mID)
		{
			if (waitingRoomGS->GetTeamInfos()[tID].bExistMember[mID])
				continue;

			teamID = tID;
			memberID = mID;
			return true;
		}
	}

	return false;
}
