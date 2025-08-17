// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/BangarangGameInstance.h"

#include "Bangarang.h"
#include "OnlineSessionSettings.h"
#include "OnlineSubsystem.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Online/OnlineSessionNames.h"
#include "Utils/StringUtils.h"
#include "Game/TeamInfo.h"

void UBangarangGameInstance::Init()
{
	Super::Init();

	if (auto onlineSubsystem = IOnlineSubsystem::Get())
	{
		 // 서브 시스템으로부터 세션 인터페이스 가져오기
		sessionInterface = onlineSubsystem->GetSessionInterface();

		 // 콜백함수 바인딩
		sessionInterface->OnCreateSessionCompleteDelegates.AddUObject(this, &UBangarangGameInstance::OnCreateSessionComplete);
		sessionInterface->OnFindSessionsCompleteDelegates.AddUObject(this, &UBangarangGameInstance::OnFindSessionComplete);
		sessionInterface->OnJoinSessionCompleteDelegates.AddUObject(this, &UBangarangGameInstance::OnJoinSessionComplete);
	}
}

void UBangarangGameInstance::CreateMySession(FString roomName, int32 maxPlayerCount)
{
	PRINTLOG(Log, TEXT("%s"), *roomName);

	FOnlineSessionSettings sessionSettings;
	
	// 데디 X
	sessionSettings.bIsDedicated = false; 

	// 랜 or Steam온라인 매칭
	FName subsystemName = IOnlineSubsystem::Get()->GetSubsystemName();
	sessionSettings.bIsLANMatch = (subsystemName == "NULL");

	// 매칭 온라인에 노출 O
	sessionSettings.bShouldAdvertise = true;

	// 온라인 상태 (Presence) 정보 활용 여부
	sessionSettings.bUsesPresence = true;
	sessionSettings.bUseLobbiesIfAvailable = true;

	// 게임 진행 도중에 참여 허가
	sessionSettings.bAllowJoinInProgress = true;
	sessionSettings.bAllowJoinViaPresence = true;

	// 세션에 참여할 수 있는 public connection 최대 수
	sessionSettings.NumPublicConnections = maxPlayerCount;

	// 커스텀 방 이름
	sessionSettings.Set(FName("ROOM_NAME"), UStringUtils::StringBase64Encode(roomName), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	
	// 호스트 네임 설정
	sessionSettings.Set(FName("HOST_NAME"), UStringUtils::StringBase64Encode(mySessionName), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);

	PRINTLOG(Log, TEXT("CreateSession : %s"), *mySessionName);
	FUniqueNetIdPtr netId = GetWorld()->GetFirstLocalPlayerFromController()->GetUniqueNetIdForPlatformUser().GetUniqueNetId();

	sessionInterface->CreateSession(*netId, FName(mySessionName), sessionSettings);
	
	currentRoomName = roomName;
}

void UBangarangGameInstance::OnCreateSessionComplete(FName sessionName, bool bSuccessful)
{
	PRINTLOG(Log, TEXT("SessionName : %s, bSuccessful : %d"), *sessionName.ToString(), bSuccessful);

	if (bSuccessful)
		GetWorld()->ServerTravel(TEXT("/Game/SW/Maps/WaitingRoomMap?listen"));
} 

void UBangarangGameInstance::FindOtherSession()
{
	bFindingOtherSession = true;
	onSearchStateChanged.Broadcast(true);
	sessionSearch = MakeShareable(new FOnlineSessionSearch());

	// 세션 검색 조건 설정
	// Presense 사용
	sessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
	// Lan
	sessionSearch->bIsLanQuery = IOnlineSubsystem::Get()->GetSubsystemName() == FName("NULL");
	// 최대 검색 세션 수
	sessionSearch->MaxSearchResults = 10;
	// 세션 검색
	sessionInterface->FindSessions(0, sessionSearch.ToSharedRef());
}

void UBangarangGameInstance::OnFindSessionComplete(bool bSuccessful)
{
	if (!bSuccessful || !sessionSearch.IsValid())
	{
		onSearchStateChanged.Broadcast(false);
		PRINTLOG(Log, TEXT("Session search failed or sessionSearch is invalid..."));
		return;
	}

	// 세션 검색결과 배열
	auto searchResults = sessionSearch->SearchResults;
	PRINTLOG(Log, TEXT("Search Result Count : %d"), searchResults.Num());

	for( int i = 0; i < searchResults.Num(); i++ )
	{
		const auto& sr = searchResults[i];
		if (!sr.IsValid())
			continue;

		FString roomName;
		FString hostName;

		// 세션정보 구조체선언
		FSessionInfo sessionInfo;
		sessionInfo.Index = i;

		sr.Session.SessionSettings.Get(FName("ROOM_NAME"), roomName);
		sr.Session.SessionSettings.Get(FName("HOST_NAME"), hostName);
		sessionInfo.RoomName = UStringUtils::StringBase64Decode(roomName);
		sessionInfo.HostName = UStringUtils::StringBase64Decode(hostName);

		// 입장가능한 플레이어수
		int32 maxPlayerCount = sr.Session.SessionSettings.NumPublicConnections;
		
		// 현재 입장한 플레이어 수 ( 최대 - 현재 입장 가능한 수 )
		// NumOpenPublicConnections 스팀에서만 정상적으로 값이 들어온다
		int32 currentPlayerCount = maxPlayerCount - sr.Session.NumOpenPublicConnections;

		sessionInfo.PlayerCount = FString::Printf(TEXT("(%d/%d)"), currentPlayerCount, maxPlayerCount);

		// 핑 정보( 스팀에서는 9999로 나온다 )
		sessionInfo.PingSpeed = sr.PingInMs;

		PRINTLOG(Log, TEXT("%s"), *sessionInfo.ToString());

		// 델리게이트로 위젯에 알려주기
		onSearchCompleted.Broadcast(sessionInfo);
	}

	onSearchStateChanged.Broadcast(false);
	bFindingOtherSession = false;
}

void UBangarangGameInstance::JoinOtherSession(int32 index)
{
	auto results = sessionSearch->SearchResults;
	
	results[index].Session.SessionSettings.bUseLobbiesIfAvailable = true;
	results[index].Session.SessionSettings.bUsesPresence = true;

	sessionInterface->JoinSession(0, FName(mySessionName), results[index]);
}

void UBangarangGameInstance::OnJoinSessionComplete(FName sessionName, EOnJoinSessionCompleteResult::Type result)
{
	if (result == EOnJoinSessionCompleteResult::Success)
	{
		// RoomName 지정
		FOnlineSessionSettings* sessionSettings = sessionInterface->GetSessionSettings(sessionName);
		if (sessionSettings)
		{
			FString roomName;
			if (sessionSettings->Get(FName("ROOM_NAME"), roomName))
			{
				currentRoomName = UStringUtils::StringBase64Decode(roomName);
			}
		}
		
		auto pc = GetWorld()->GetFirstPlayerController();
		FString url;
		sessionInterface->GetResolvedConnectString(sessionName, url);

		PRINTLOG(Log, TEXT("Joined URL : %s"), *url);

		if (url.IsEmpty()) return;
		pc->ClientTravel(url, ETravelType::TRAVEL_Absolute);
	}
	else
	{
		PRINTLOG(Log, TEXT("Failed to join the game : %d "), result);
	}
}

void UBangarangGameInstance::DestroyMySession()
{
	ServerRPC_DestroySession(); // ExitRoom 1)서버에 ExitRoom 요청
}

void UBangarangGameInstance::ServerRPC_DestroySession_Implementation()
{
	MultiRPC_DestroySession();
}

void UBangarangGameInstance::MultiRPC_DestroySession_Implementation()
{
	// 클라 영역 (리슨서버/클라)
	// ExitRoom 3 끝 ) 세션에서 퇴장
	// OnDestroySessionCompleteDelegates 브로드캐스트함
	UKismetSystemLibrary::QuitGame(GetWorld(), GetFirstLocalPlayerController(), EQuitPreference::Quit, true);

	if (sessionInterface.IsValid())
	{
		sessionInterface->OnDestroySessionCompleteDelegates.AddUObject(this, &UBangarangGameInstance::OnDestroySessionomplete);
		sessionInterface->DestroySession(FName(*mySessionName));
		CachedTeamInfos.Reset();
	}
}

void UBangarangGameInstance::OnDestroySessionomplete(FName sessionName, bool bSuccessful)
{
	sessionInterface->OnDestroySessionCompleteDelegates.RemoveAll(this);

	ENetMode NetMode = GetWorld()->GetNetMode();
	if (NetMode == NM_Client)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PC && PC->IsLocalController())
		{
			PC->ClientTravel(TEXT("/Game/SW/Maps/LobbyMap"), ETravelType::TRAVEL_Absolute);
		}
	}
	else if (NetMode == NM_ListenServer)
	{
		GetWorld()->ServerTravel(TEXT("/Game/SW/Maps/LobbyMap?listen"), ETravelType::TRAVEL_Absolute);
	}
}
