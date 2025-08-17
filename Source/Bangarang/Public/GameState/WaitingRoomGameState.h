// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "Interface/TeamInfoInterface.h"
#include "WaitingRoomGameState.generated.h"

class ABangarangPlayerState;
struct FTeamInfo;
/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTeamInfoChanged, const TArray<FTeamInfo>&, TeamInfos);

UCLASS()
class BANGARANG_API AWaitingRoomGameState : public AGameState/*, public ITeamInfoInterface*/
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	void InitTeamSettings(int32 inMaxTeamNum, int32 inMaxMemberNum);
	bool HasInitializedTeams() const;
	void AddTeamInfo(const FTeamInfo& teamInfo);
	void AddBot(int32 teamID, int32 memberID);
	void RemoveBot(int32 teamID, int32 memberID);

	UPROPERTY(BlueprintAssignable)
	FOnTeamInfoChanged OnTeamInfosChanged;
	
	 // 인터페이스 함수 ITeamInfoInterface
	virtual TArray<FTeamInfo>& GetTeamInfos();

	void SaveTeamInfos();

	bool AddNewMemberToTeam(FMemberInfo& memberInfo);
	void ChangeTeam(ABangarangPlayerState* ps, int32 newTeamId, int32 newMemberId);	// 기존 멤버를 다른 팅므로 변경

	int32 NumPlayers {0};

	bool IsSlotEmpty(int32 teamId, int32 memberId);
	bool FindEmptyTeamSlot(int32& outTeamID, int32& outMemberID);
	
protected:
	// 전체 팀 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 MaxTeamNum {4};

	// 팀 당 최대 멤버 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 MaxMemberNum {2};
	
	// 팀 정보
	UPROPERTY(ReplicatedUsing = OnRep_TeamInfos, VisibleAnywhere, BlueprintReadOnly, Category = "TeamBattleGameState")
	TArray<FTeamInfo> TeamInfos;

	UFUNCTION()
	void OnRep_TeamInfos();
	
	virtual FMemberInfo RemoveMemberFromTeam(int32 prevTeamID, const FUniqueNetIdRepl& uniqueNetID); // 기존 팀에서 제거
};
