// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/LobbyGameMode.h"

#include "PlayerController/LobbyPlayerController.h"
#include "BangarangGameMode.h"
#include "GameState/LobbyGameState.h"

ALobbyGameMode::ALobbyGameMode()
{
	bUseSeamlessTravel = false;

	DefaultPawnClass = nullptr;

	// 게임 스테이트
	GameStateClass = ALobbyGameState::StaticClass();

	// 플레이어 스테이트
	//PlayerStateClass = ABangarangPlayerState::StaticClass();
	
	// 플레이어 컨트롤러
	PlayerControllerClass = ALobbyPlayerController::StaticClass();
}