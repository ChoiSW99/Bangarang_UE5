// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/BangarangGameInstance.h"
#include "Game/MemberInfo.h"
#include "GameFramework/GameMode.h"
#include "TeamBattleGameMode.generated.h"

class AEnemyPlayer;
class AAIPlayerController;
class ABangarangPlayerController;
class AFogOfWarManager;

/**
 * 
 */
UCLASS()
class BANGARANG_API ATeamBattleGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	ATeamBattleGameMode();
	virtual void BeginPlay() override;
	virtual void InitGameState() override;
	void SpawnAllBotCharacters(TArray<FTeamInfo>& teamInfos);
	void InitTeamBattle();

	// 특정 플레이어 컨트롤러에 대해, SeamlessTravel 시작할 때 처리
	virtual void HandleSeamlessTravelPlayer(AController*& C) override;
	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName = L"") override;

	// SeamlessTravel 완료 시 처리
	virtual void PostSeamlessTravel() override;
	void EnsureDelegateBinding();
	void SwitchToSpectator(ABangarangPlayerController* bangarangPC, class AMW_Character* targetPlayer);

	void SwitchToSpectatorWithDelay(ABangarangPlayerController* myBangarangPC, float delay);
	void EndGame();



private:
	void InitFogOfWarManager();
	void SpawnBotCharacter(const FMemberInfo& memberInfo, int32 teamID, int32 memberID);
	void ConfigureBotCharacter(AEnemyPlayer* botEnemy, AController* aiPlayerController,
	                           const FMemberInfo& memberInfo, int32 teamID, int32 memberID);

	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = true), Category = "Bot")
	TSubclassOf<AAIPlayerController> BotAIController;
	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = true), Category = "Bot")
	TSubclassOf<AEnemyPlayer> BotEnemy;
	FTimerHandle SpectatorSwitchTimerHandle;

public:
	// 전체 팀 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 NumTeams {4};
	
	// 팀 당 최대 멤버 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 NumMembersPerTeam {2};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeamBattle")
	TObjectPtr<AFogOfWarManager> FogOfWarManager;
protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeamBattle")
	TSubclassOf<AFogOfWarManager> FogOfWarManagerClass;
	
};
