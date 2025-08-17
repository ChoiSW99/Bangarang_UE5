// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "WaitingRoomGameMode.generated.h"

class ABangarangPlayerState;

UCLASS()
class BANGARANG_API AWaitingRoomGameMode : public AGameMode
{
	GENERATED_BODY()

	AWaitingRoomGameMode();

public:
	virtual void InitGameState() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
 
	//  // 특정 플레이어 컨트롤러에 대해, SeamlessTravel 시작할 때 처리
	// virtual void HandleSeamlessTravelPlayer(AController*& C) override;
	//  // SeamlessTravel 완료 시 처리
	// virtual void PostSeamlessTravel() override;
	
	void MakeInitialTeamInfos();
	bool FindEmptyTeamSlot(int32& teamID, int32& memberID);

	// 전체 팀 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 MaxTeamNum {4};

	// 팀 당 최대 멤버 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 MaxMemberNumPerTeam {2};
};
