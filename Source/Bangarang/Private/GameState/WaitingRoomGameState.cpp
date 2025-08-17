// Fill out your copyright notice in the Description page of Project Settings.


#include "GameState/WaitingRoomGameState.h"

#include "Bangarang.h"
#include "Game/BangarangGameInstance.h"
#include "Game/TeamInfo.h"
#include "Net/UnrealNetwork.h"
#include "PlayerState/BangarangPlayerState.h"

void AWaitingRoomGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AWaitingRoomGameState, TeamInfos);
}

void AWaitingRoomGameState::InitTeamSettings(int32 inMaxTeamNum, int32 inMaxMemberNum)
{
	MaxTeamNum = inMaxTeamNum;
	MaxMemberNum = inMaxMemberNum;
}

bool AWaitingRoomGameState::HasInitializedTeams() const
{
	return TeamInfos.Num() > 0;
}

void AWaitingRoomGameState::AddTeamInfo(const FTeamInfo& teamInfo)
{
	TeamInfos.Add(teamInfo);
}

void AWaitingRoomGameState::AddBot(int32 teamID, int32 memberID)
{
	if (!HasAuthority())
	{
		PRINTLOG_CSW(Error, TEXT("Add Bot : No Server Authority"));
		return;
	}

	if (!TeamInfos.IsValidIndex(teamID) || !TeamInfos[teamID].bExistMember.IsValidIndex(memberID))
	{
		PRINTLOG_CSW(Error, TEXT("AddBot: Invalid TeamID=%d or MemberID=%d"), teamID, memberID);
		return;
	}

	if (!IsSlotEmpty(teamID, memberID))
	{
		PRINTLOG_CSW(Error, TEXT("AddBot: Slot TeamID=%d, MemberID=%d is not empty"), teamID, memberID);
		return;
	}

	// 봇 멤버 정보 생성 (BotMemberInfo)
	FString newBotName = FString::Printf(TEXT("봇_%d_%d"), teamID, memberID);
	FMemberInfo newBotMemberInfo (teamID, memberID, newBotName, true);

	TeamInfos[teamID].bExistMember[memberID] = true;
	TeamInfos[teamID].MemberInfos[memberID] = newBotMemberInfo;

	PRINTLOG_CSW(Warning, TEXT("Add Bot Success : BotName(%s) TeamID=%d, MemberID=%d"), *newBotName, teamID, memberID);

	OnTeamInfosChanged.Broadcast(TeamInfos);
}

void AWaitingRoomGameState::RemoveBot(int32 teamID, int32 memberID)
{
	if (TeamInfos.IsValidIndex(teamID) && TeamInfos[teamID].bExistMember.IsValidIndex(memberID) && TeamInfos[teamID].bExistMember[memberID])
	{
		TeamInfos[teamID].bExistMember[memberID] = false;
		TeamInfos[teamID].MemberInfos[memberID] = FMemberInfo();

		PRINTLOG_CSW(Warning, TEXT("RemoveBot: Removed bot from TeamID=%d, MemberID=%d"), teamID, memberID);
		OnTeamInfosChanged.Broadcast(TeamInfos);
	}
}

// PlayerState에서 TeamID를 설정해준 후 실행된다. 
void AWaitingRoomGameState::ChangeTeam(ABangarangPlayerState* ps, int32 newTeamId, int32 newMemberId)
{
	PRINTLOG_CSW(Warning, TEXT("ChangeTeam - Begin"));
	if (!ps)
	{
		PRINTLOG_CSW(Error, TEXT("ps is nullptr.."));
		return;
	}

	/** GameState에서의 팀 정보 처리 */
	// 팀정보 업데이트해줘야할 플레이어를 PlayerID로 기존의 정보에서 제거
	int32 prevTeamID = ps->GetTeamID();
	FMemberInfo removedMemberInfo = RemoveMemberFromTeam(prevTeamID, ps->GetUniqueId());

	// playerState의 변경된 팀 정보로 새로운 멤버로 만들기
	FMemberInfo memberToMigrate;
	memberToMigrate.MemberName = removedMemberInfo.MemberName;
	memberToMigrate.UniqueNetID = removedMemberInfo.UniqueNetID;
	memberToMigrate.bIsBot = removedMemberInfo.bIsBot;
	
	memberToMigrate.TeamID = newTeamId;
	memberToMigrate.MemberID = newMemberId;

	ps->ChangeTeamInfo(newTeamId, newMemberId); /** PlayerState에서의 팀 정보 처리 */
	
	// 팀 이전하기
	AddNewMemberToTeam(memberToMigrate);
	PRINTLOG_CSW(Warning, TEXT("ChangeTeam - End"));
}

bool AWaitingRoomGameState::IsSlotEmpty(int32 teamId, int32 memberId)
{
	// 대기방 게임스테이트의 팀 정보 검사
	if (!TeamInfos.IsValidIndex(teamId)) return false;
	
	FTeamInfo& teamInfo = TeamInfos[teamId];
	if (!teamInfo.MemberInfos.IsValidIndex(memberId)) return false;
    
	return !teamInfo.bExistMember[memberId];
}

void AWaitingRoomGameState::SaveTeamInfos()
{
	auto gi = GetGameInstance<UBangarangGameInstance>();
	if (gi)
		gi->CachedTeamInfos = TeamInfos;
}

bool AWaitingRoomGameState::AddNewMemberToTeam(FMemberInfo& memberInfo)
{
	PRINTLOG_CSW(Warning, TEXT("AddNewMemberToTeam - Begin"));
	if (!TeamInfos.IsValidIndex(memberInfo.TeamID)) return false;

	auto& team = TeamInfos[memberInfo.TeamID];
	if (!team.MemberInfos.IsValidIndex(memberInfo.MemberID)) return false;

	team.MemberInfos[memberInfo.MemberID] = memberInfo;
	team.bExistMember[memberInfo.MemberID] = true;

	OnTeamInfosChanged.Broadcast(TeamInfos);
	PRINTLOG_CSW(Warning, TEXT("AddNewMemberToTeam - End"));
	return true;
}

TArray<FTeamInfo>& AWaitingRoomGameState::GetTeamInfos()
{
	return TeamInfos;
}

/* --- PROTECTED or PRIVATE --- */

void AWaitingRoomGameState::OnRep_TeamInfos()
{
	OnTeamInfosChanged.Broadcast(TeamInfos);
}
// 기존 팀에서 제거
FMemberInfo AWaitingRoomGameState::RemoveMemberFromTeam(int32 prevTeamID, const FUniqueNetIdRepl& uniqueNetID)
{
	PRINTLOG_CSW(Warning, TEXT("RemoveMemberFromTeam - Begin"));

	FMemberInfo memberToRemove;

	FTeamInfo& prevTeamInfo = TeamInfos[prevTeamID];

	for (FMemberInfo& memberInfo : prevTeamInfo.MemberInfos)
	{
		if (memberInfo.UniqueNetID == uniqueNetID)
		{
			memberToRemove = memberInfo;
			prevTeamInfo.RemoveMember(memberToRemove);
			OnTeamInfosChanged.Broadcast(TeamInfos);
			PRINTLOG_CSW(Warning, TEXT("Removed"));
			break;
		}
	}
	
	PRINTLOG_CSW(Warning, TEXT("RemoveMemberFromTeam - End"));
	return memberToRemove;
}

bool AWaitingRoomGameState::FindEmptyTeamSlot(int32& outTeamID, int32& outMemberID)
{
	for (int32 tID = 0; tID < TeamInfos.Num(); ++tID)
	{
		const FTeamInfo& teamInfo = TeamInfos[tID];
		for (int32 mID = 0; mID < teamInfo.MemberInfos.Num(); ++mID)
		{
			if (TeamInfos[tID].bExistMember[mID] == true)
				continue;

			outTeamID = tID;
			outMemberID = mID;
			return true;
		}
	}

	return false;
}