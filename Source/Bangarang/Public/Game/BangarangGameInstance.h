// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/OnlineSessionInterface.h"

#include "BangarangGameInstance.generated.h"

/**
 * 각 클라이언트마다 존재. 게임 시작부터 끝까지 쭉 이어서 존재.
 * 레벨 전환되어도 유지된다.
 * 레벨 전환을 한다. ServerTravel, ClientTravel
 *
 * 게임 세션 관련 처리를 한다.
 *	Create, Find, Join, Exit 등
 * 게임세션 방제, 누가 호스트인지, 
 */

struct FTeamInfo;
// 찾은 세션 구조체
USTRUCT(BlueprintType)
struct FSessionInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FString RoomName {""};
	UPROPERTY()
	FString HostName {""};
	UPROPERTY()
	FString PlayerCount {""};
	UPROPERTY()
	int32 PingSpeed {9999};
	UPROPERTY()
	int32 Index {-1};
	
	inline FString ToString() const
	{
		return FString::Printf(TEXT("[%d] %s : %s - %s, %dms"),
			Index, *RoomName, *HostName, *PlayerCount, PingSpeed);
	}
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSearchComplete, const FSessionInfo&, sessionInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSearchStateChange, bool, bIsSearching);
UCLASS()
class BANGARANG_API UBangarangGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	IOnlineSessionPtr sessionInterface;
	FString mySessionName;
	FString currentRoomName;
	
	bool bFindingOtherSession {false};

public: /* 세션 생성 */
	void CreateMySession(FString roomName, int32 maxPlayerCount);
private:
	UFUNCTION()
	void OnCreateSessionComplete(FName sessionName, bool bSuccessful);

public: /* 세션 찾기 */
	void FindOtherSession();
private:
	TSharedPtr<FOnlineSessionSearch> sessionSearch;
	
	void OnFindSessionComplete(bool bSuccessful);
	
public:
	FSearchComplete onSearchCompleted;
	FSearchStateChange onSearchStateChanged;

public: /* 세션 참가 */
	void JoinOtherSession(int32 index);
private:
	void OnJoinSessionComplete(FName sessionName, EOnJoinSessionCompleteResult::Type result);

public: /* 세션 파괴 */
	void DestroyMySession();
	
	UFUNCTION(Server, Reliable)
	void ServerRPC_DestroySession();

	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_DestroySession();
private:
	void OnDestroySessionomplete(FName sessionName, bool bSuccessful);
	
public:
	 // 레벨 전환 시, 팀 정보를 넘겨주기 위함
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "BangarangGameInstance")
	TArray<FTeamInfo> CachedTeamInfos;
};
