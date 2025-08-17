// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePlayerController.h"
#include "Game/BangarangGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "WaitingRoomPlayerController.generated.h"

class UWaitingRoomWidget;
/**
 * 
 */
UCLASS()
class BANGARANG_API AWaitingRoomPlayerController : public ABasePlayerController
{
	GENERATED_BODY()
	AWaitingRoomPlayerController();

protected:
	UFUNCTION()
	void OnTeamInfosChanged(const TArray<FTeamInfo>& TeamInfos);
	virtual void BeginPlay() override;
	
	virtual void PostNetInit() override;

	virtual void OnWidgetCreated() override; /* ShowUI 내부에서 호출됨 */
public:
	
	UFUNCTION(Server, Reliable)
	void ServerRPC_InitializePlayerName(const FString& playerName);
	
	virtual void ShowCurrentMainWidget() override;

	UFUNCTION(Server, Reliable)
	void ServerRPC_StartGame();

	UFUNCTION(Server, Reliable)
	void ServerRPC_ChangeTeam(int32 newTeamId, int32 newMemberId);

	UFUNCTION(Server, Reliable)
	void ServerRPC_UpdateRoomUI();
	
	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_UpdateRoomUI(const TArray<FTeamInfo>& teamInfos);
	
	void AddBot(int32 teamID, int32 memberID);
	void RemoveBot(int32 teamID, int32 memberID);
};
