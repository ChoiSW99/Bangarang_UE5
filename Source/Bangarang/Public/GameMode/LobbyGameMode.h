// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "LobbyGameMode.generated.h"

struct FTeamInfo;
/**
 * 처음 게임 시작 시의 게임모드
 */
UCLASS()
class BANGARANG_API ALobbyGameMode : public AGameMode
{
	GENERATED_BODY()

	ALobbyGameMode();

public:
	// 특정 플레이어 컨트롤러에 대해, SeamlessTravel 시작할 때 처리
	//virtual void HandleSeamlessTravelPlayer(AController*& C) override;
	// SeamlessTravel 완료 시 처리
	//virtual void PostSeamlessTravel() override;
};

