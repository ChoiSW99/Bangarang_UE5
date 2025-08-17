// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/TeamBattleGameMode.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "FogOfWar/FogOfWarManager.h"
#include "Game/BangarangGameInstance.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/SpectatorPawn.h"
#include "GameState/TeamBattleGameState.h"
#include "HS/Enemy/AIPlayerController.h"
#include "HS/Enemy/EnemyPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "MW/Components/StatusComponent.h"
#include "PlayerState/BangarangPlayerState.h"
#include "SW/BangarangSpectatorPawn.h"
#include "UI/TeamBattleWidget.h"

ATeamBattleGameMode::ATeamBattleGameMode()
{
	bUseSeamlessTravel = false;
	
	// 폰 클래스
	static ConstructorHelpers::FClassFinder<AGameStateBase> PawnClassFinder (TEXT("/Game/MW/Blueprints/BP_MW_Player.BP_MW_Player_C"));
	if (PawnClassFinder.Succeeded())		DefaultPawnClass = PawnClassFinder.Class;

	// 게임 스테이트
	static ConstructorHelpers::FClassFinder<AGameStateBase> GameStateClassFinder (TEXT("/Game/SW/Game/GameState/BP_TeamBattleGameState.BP_TeamBattleGameState_C"));
	if (GameStateClassFinder.Succeeded())	GameStateClass = GameStateClassFinder.Class;
	else									GameStateClass = ATeamBattleGameState::StaticClass();

	// 플레이어 스테이트
	static ConstructorHelpers::FClassFinder<APlayerState> PlayerStateClassFinder (TEXT("/Game/SW/Game/PlayerState/BP_BangarangPlayerState.BP_BangarangPlayerState_C"));
	if (PlayerStateClassFinder.Succeeded())	PlayerStateClass = PlayerStateClassFinder.Class;
	else									PlayerStateClass = ABangarangPlayerState::StaticClass();

	// 플레이어 컨트롤러
	/*static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerClassFinder (TEXT("/Game/SW/BP/PlayerController/BP_.BP_LobbyPlayerController_C"));
	if (PlayerControllerClassFinder.Succeeded())	PlayerControllerClass = PlayerControllerClassFinder.Class;
	else											*/
	PlayerControllerClass = ABangarangPlayerController::StaticClass();

	// FogOfWarManager
	static ConstructorHelpers::FClassFinder<AFogOfWarManager> tempFOWManager (TEXT("/Game/SW/FogOfWar/BP_FogOfWarManager.BP_FogOfWarManager_C"));
	if (tempFOWManager.Succeeded())	FogOfWarManagerClass = tempFOWManager.Class;

	// 봇
	static ConstructorHelpers::FClassFinder<AAIPlayerController> tempBotAIController (TEXT("/Game/HS/Blueprints/BP_AIPlayerController.BP_AIPlayerController_C"));
	if (tempBotAIController.Succeeded())	BotAIController = tempBotAIController.Class;

	static ConstructorHelpers::FClassFinder<AEnemyPlayer> tempBotEnemy (TEXT("/Game/HS/Blueprints/BP_EnemyPlayer.BP_EnemyPlayer_C"));
	if (tempBotEnemy.Succeeded())	BotEnemy = tempBotEnemy.Class;
}

void ATeamBattleGameMode::BeginPlay()
{
	PRINTLOG_CSW(Warning, TEXT("BeginPlay - Begin"));
	Super::BeginPlay();

	//InitTeamBattle();		// GI에서 팀정보 가져와서 팀 세팅 
	InitFogOfWarManager();  // FogOfWarManager 생성
	PRINTLOG_CSW(Warning, TEXT("BeginPlay - End"));
}

void ATeamBattleGameMode::InitGameState()
{
	Super::InitGameState();
	PRINTLOG_CSW(Warning, TEXT("InitGameState - Begin"));
	
	//InitTeamBattle();
	
	auto teamBattleGS = GetGameState<ATeamBattleGameState>();
	auto gi = GetGameInstance<UBangarangGameInstance>();
    
	if (teamBattleGS && gi)
	{
		teamBattleGS->SetTeamInfos(gi->CachedTeamInfos); // GameInstance → GameState로 복사
		teamBattleGS->InitTeamSettings(NumTeams, NumMembersPerTeam);
	}
	
	PRINTLOG_CSW(Warning, TEXT("InitGameState - Begin"));
}

void ATeamBattleGameMode::SpawnAllBotCharacters(TArray<FTeamInfo>& teamInfos)
{
	// 봇 생성
	for (const FTeamInfo& teamInfo : teamInfos)
	{
		for (int32 memberID = 0; memberID < teamInfo.MemberInfos.Num(); ++memberID)
		{
			if (teamInfo.bExistMember.IsValidIndex(memberID) && teamInfo.bExistMember[memberID] && teamInfo.MemberInfos[memberID].bIsBot)
			{
				SpawnBotCharacter(teamInfo.MemberInfos[memberID], teamInfo.TeamID, memberID);
			}
		}
	}
}

void ATeamBattleGameMode::InitTeamBattle()
{
	PRINTLOG_CSW(Warning, TEXT("InitTeamBattle - Begin"));
	
	auto teamBattleGS = GetGameState<ATeamBattleGameState>();
	auto gi = GetGameInstance<UBangarangGameInstance>();
    
	if (teamBattleGS && gi)
	{
		teamBattleGS->SetTeamInfos(gi->CachedTeamInfos); // GameInstance → GameState로 복사
		teamBattleGS->InitTeamSettings(NumTeams, NumMembersPerTeam);
		SpawnAllBotCharacters(teamBattleGS->GetTeamInfos());
	}
	else
		PRINTLOG_CSW(Error, TEXT("teamBattleGS or gi is nullptr.."));
	
	PRINTLOG_CSW(Warning, TEXT("InitTeamBattle - End"));
}

void ATeamBattleGameMode::InitFogOfWarManager()
{
	PRINTLOG_CSW(Warning, TEXT("InitFogOfWarManager - Begin"));

	if (!FogOfWarManagerClass)
	{
		PRINTLOG_CSW(Warning, TEXT("FogOfWarManagerClass is null"));
		return;
	}
		
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	FogOfWarManager = GetWorld()->SpawnActor<AFogOfWarManager>(FogOfWarManagerClass, spawnParams);
	if (!FogOfWarManager)
	{
		PRINTLOG_CSW(Warning, TEXT("FogOfWarManager is null"));
		return;
	}
	PRINTLOG_CSW(Warning, TEXT("InitFogOfWarManager - End"));
}

void ATeamBattleGameMode::SpawnBotCharacter(const FMemberInfo& memberInfo, int32 teamID, int32 memberID)
{
    PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter - Begin | Team %d, Member %d"), teamID, memberID);
    if (!BotEnemy)
    {
        PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: BotEnemy is nullptr"));
        return;
    }
    if (!BotAIController)
    {
        PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: BotAIController is nullptr"));
        return;
    }

    // 기본 스폰 위치
    FTransform spawnTransform = FTransform(FVector(-770.f, 120.f, 680.0f));

    // AEnemyPlayer 스폰
    FActorSpawnParameters spawnParams;
    spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    AEnemyPlayer* botEnemy = GetWorld()->SpawnActor<AEnemyPlayer>(BotEnemy, spawnTransform, spawnParams);
    if (!botEnemy)
    {
        PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: Failed to spawn AEnemyPlayer"));
        return;
    }

    // AAIPlayerController 스폰
    FActorSpawnParameters controllerSpawnParams;
    controllerSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AAIPlayerController* aiPlayerController = GetWorld()->SpawnActor<AAIPlayerController>(BotAIController, spawnTransform, controllerSpawnParams);
    if (!aiPlayerController)
    {
        PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: Failed to spawn AAIPlayerController, destroying bot"));
        botEnemy->Destroy();
        return;
    }

    // AIController가 BotEnemy를 Possess
    aiPlayerController->Possess(botEnemy);
    if (!botEnemy->GetController())
    {
        PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: Failed to possess AEnemyPlayer, destroying bot"));
        botEnemy->Destroy();
        aiPlayerController->Destroy();
        return;
    }

    // // Behavior Tree 실행
    // if (aiPlayerController->BehaviourTree)
    // {
    //     aiPlayerController->RunBehaviorTree(aiPlayerController->BehaviourTree);
    // }
    // else
    // {
    //     PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter: BehaviourTree is null for AIPlayerController"));
    // }

    ConfigureBotCharacter(botEnemy, aiPlayerController, memberInfo, teamID, memberID);
    PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter - End"));
}

void ATeamBattleGameMode::ConfigureBotCharacter(AEnemyPlayer* botEnemy, AController* aiPlayerController, const FMemberInfo& memberInfo, int32 teamID, int32 memberID)
{
    PRINTLOG_CSW(Warning, TEXT("ConfigureBotCharacter - Begin"));
	if (!botEnemy)
	{
		PRINTLOG_CSW(Error, TEXT("bot Enemy is nullptr ..."));
		return;
	}
	botEnemy->TeamID = teamID;
	
    // 팀별 스폰 위치 설정
    AActor* playerStart = FindPlayerStart_Implementation(aiPlayerController, TEXT(""));
    if (playerStart)
    {
        botEnemy->SetActorTransform(playerStart->GetTransform());
    }
    else
    {
        PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter: No valid PlayerStart found for TeamID=%d"), teamID);
    }

    // GameState에 OnDieDelegate 바인딩
    if (ATeamBattleGameState* teamBattleGS = GetGameState<ATeamBattleGameState>())
    {
        botEnemy->OnDieDelegate.RemoveDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
        botEnemy->OnDieDelegate.AddDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
    }
	
	// BotAIPlayer에게, PlayerState를 새로 만들어서 넣어준다.!!
	if (!aiPlayerController->PlayerState)
	{
		PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter: aiPlayerController->PlayerState is nullptr, initializing"));
		if (PlayerStateClass)
		{
			aiPlayerController->InitPlayerState();
			FActorSpawnParameters spawnParams;
			spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			//ABangarangPlayerState로 PS를 만들어서 넣어준다.
			aiPlayerController->PlayerState = GetWorld()->SpawnActor<ABangarangPlayerState>(PlayerStateClass, spawnParams);
			if (aiPlayerController->PlayerState)
			{
				PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter: PlayerState spawned successfully for %s"), *aiPlayerController->GetName());
			}
			else
			{
				PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: Failed to spawn PlayerState"));
				return;
			}
		}
		else
		{
			PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: PlayerStateClass is nullptr"));
			return;
		}
	}
	botEnemy->SetPlayerState(aiPlayerController->PlayerState);
    ABangarangPlayerState* botPS = Cast<ABangarangPlayerState>(botEnemy->GetPlayerState());
    if (botPS)
    {
        botPS->ChangeTeamInfo(teamID, memberID);
        botPS->bIsBot = true;
    	botPS->InitializePlayerNameAndJoinTeam(memberInfo.MemberName);
        //botPS->SetPlayerName(memberInfo.MemberName);
    }
    else
    {
        PRINTLOG_CSW(Error, TEXT("SpawnBotCharacter: Failed to cast PlayerState for Bot"));
    }

	// botEnemy의 PlayerState 확인
    ABangarangPlayerState* enemyPS = botEnemy->GetPlayerState<ABangarangPlayerState>();
    if (!enemyPS)
    {
        PRINTLOG_CSW(Error, TEXT("ConfigureBotCharacter: botEnemy->GetPlayerState<ABangarangPlayerState> is nullptr for %s"), *botEnemy->GetName());
    }
	
    // AlivePlayerArr에 추가
    if (ATeamBattleGameState* teamBattleGS = GetGameState<ATeamBattleGameState>())
    {
        teamBattleGS->AddToAlivePlayerArr(botEnemy);
    }

    PRINTLOG_CSW(Warning, TEXT("SpawnBotCharacter: Spawned Bot %s for TeamID=%d, MemberID=%d"), *memberInfo.MemberName, teamID, memberID);
    PRINTLOG_CSW(Warning, TEXT("ConfigureBotCharacter - End"));
}

void ATeamBattleGameMode::HandleSeamlessTravelPlayer(AController*& C)
{
    PRINTLOG_CSW(Warning, TEXT("Handle Seamless Travel Player - Begin"));

    APlayerController* OldPC = Cast<APlayerController>(C);
    UClass* PCClassToSpawn = GetPlayerControllerClassToSpawnForSeamlessTravel(OldPC);

    if (OldPC && OldPC->GetClass() != PCClassToSpawn)
    {
        if (OldPC->Player != nullptr)
        {
            APlayerController* NewPC = SpawnPlayerControllerCommon(
                OldPC->IsLocalPlayerController() ? ROLE_SimulatedProxy : ROLE_AutonomousProxy,
                OldPC->GetFocalLocation(), OldPC->GetControlRotation(), PCClassToSpawn);

            if (NewPC == nullptr)
            {
                PRINTLOG_CSW(Error, TEXT("Failed to spawn new PlayerController for %s"), *OldPC->GetName());
                OldPC->Destroy();
                return;
            }
            else
            {
                OldPC->SeamlessTravelTo(NewPC);
                NewPC->SeamlessTravelFrom(OldPC);
                SwapPlayerControllers(OldPC, NewPC);
                OldPC = NewPC;
                C = NewPC;
            }
        }
        else
        {
            OldPC->Destroy();
        }
    }
    else
    {
        C->PlayerState->Reset();
        C->InitPlayerState();
        if (ABangarangPlayerState* PS = C->GetPlayerState<ABangarangPlayerState>())
        {
            PRINTLOG_CSW(Warning, TEXT("PlayerState initialized for %s: TeamID=%d, MemberID=%d"), *C->GetName(), PS->GetMyMemberInfo().TeamID, PS->GetMyMemberInfo().MemberID);
        }
        else
        {
            PRINTLOG_CSW(Error, TEXT("PlayerState is null for %s"), *C->GetName());
        }
    }

    InitSeamlessTravelPlayer(C);
    GenericPlayerInitialization(C);

    if (APlayerController* PC = Cast<APlayerController>(C))
    {
        HandleStartingNewPlayer(PC);
        if (AMW_Character* mwCharacter = Cast<AMW_Character>(PC->GetPawn()))
        {
            if (ATeamBattleGameState* teamBattleGS = GetGameState<ATeamBattleGameState>())
            {
                mwCharacter->OnDieDelegate.RemoveDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
                mwCharacter->OnDieDelegate.AddDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
                PRINTLOG_CSW(Warning, TEXT("Bound OnDieDelegate for %s (0x%X), IsBound=%d"), *mwCharacter->GetName(), mwCharacter, mwCharacter->OnDieDelegate.IsBound());
            }
            else
            {
                PRINTLOG_CSW(Error, TEXT("GameState is null for %s"), *mwCharacter->GetName());
            }
        }
        else
        {
            PRINTLOG_CSW(Error, TEXT("Pawn is null or not AMW_Character for PC %s"), *PC->GetName());
        }
    }

    PRINTLOG_CSW(Warning, TEXT("Handle Seamless Travel Player - End"));
}

void ATeamBattleGameMode::PostSeamlessTravel()
{
    Super::PostSeamlessTravel();
    PRINTLOG_CSW(Warning, TEXT("PostSeamlessTravel - Begin"));

    for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
    {
        if (APlayerController* PC = Iterator->Get())
        {
            if (AMW_Character* mwCharacter = Cast<AMW_Character>(PC->GetPawn()))
            {
        		mwCharacter->TeamID = PC->GetPlayerState<ABangarangPlayerState>()->GetMyMemberInfo().TeamID;
            	
                if (ATeamBattleGameState* teamBattleGS = GetGameState<ATeamBattleGameState>())
                {
                    mwCharacter->OnDieDelegate.RemoveDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
                    mwCharacter->OnDieDelegate.AddDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
                    PRINTLOG_CSW(Warning, TEXT("Rebound OnDieDelegate for %s (0x%X), IsBound=%d"), *mwCharacter->GetName(), mwCharacter, mwCharacter->OnDieDelegate.IsBound());
                }
                else
                {
                    PRINTLOG_CSW(Error, TEXT("GameState is null for %s"), *mwCharacter->GetName());
                }
            }
            else
            {
                PRINTLOG_CSW(Error, TEXT("Pawn is null or not AMW_Character for PC %s"), *PC->GetName());
            }
        }
    }

    // Pawn 생성 지연 대비 타이머 설정
    GetWorldTimerManager().SetTimerForNextTick(this, &ATeamBattleGameMode::EnsureDelegateBinding);
	
	auto teamBattleGS = GetGameState<ATeamBattleGameState>();
	if (teamBattleGS)
	{
		SpawnAllBotCharacters(teamBattleGS->GetTeamInfos());
	}
	
    PRINTLOG_CSW(Warning, TEXT("PostSeamlessTravel - End"));
}

void ATeamBattleGameMode::EnsureDelegateBinding()
{
    PRINTLOG_CSW(Warning, TEXT("EnsureDelegateBinding - Begin"));

    bool bBindingMissing = false;
    for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
    {
        if (APlayerController* PC = Iterator->Get())
        {
            if (AMW_Character* mwCharacter = Cast<AMW_Character>(PC->GetPawn()))
            {
            	mwCharacter->TeamID = PC->GetPlayerState<ABangarangPlayerState>()->GetMyMemberInfo().TeamID;

                if (!mwCharacter->OnDieDelegate.IsBound())
                {
                    if (ATeamBattleGameState* teamBattleGS = GetGameState<ATeamBattleGameState>())
                    {
                        mwCharacter->OnDieDelegate.RemoveDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
                        mwCharacter->OnDieDelegate.AddDynamic(teamBattleGS, &ATeamBattleGameState::HandlePlayerDeath);
                        PRINTLOG_CSW(Warning, TEXT("Rebound missing OnDieDelegate for %s (0x%X), IsBound=%d"),
                                     *mwCharacter->GetName(), mwCharacter, mwCharacter->OnDieDelegate.IsBound());
                    }
                    else
                    {
                        PRINTLOG_CSW(Error, TEXT("GameState is null for %s"), *mwCharacter->GetName());
                        bBindingMissing = true;
                    }
                }
            }
            else
            {
                PRINTLOG_CSW(Warning, TEXT("Pawn is null or not AMW_Character for PC %s, retrying"), *PC->GetName());
                bBindingMissing = true;
            }
        }
    }

    if (bBindingMissing)
    {
        PRINTLOG_CSW(Warning, TEXT("Some bindings missing, retrying next tick"));
        GetWorldTimerManager().SetTimerForNextTick(this, &ATeamBattleGameMode::EnsureDelegateBinding);
    }

    PRINTLOG_CSW(Warning, TEXT("EnsureDelegateBinding - End"));
}

void ATeamBattleGameMode::SwitchToSpectatorWithDelay(ABangarangPlayerController* myBangarangPC, float delay)
{
	if (!myBangarangPC || !HasAuthority())
	{
		PRINTLOG_CSW(Error, TEXT("bangarangPC is nullptr... or No Authority... :<"));
		return;
	}
	ABangarangPlayerState* PS = myBangarangPC->GetPlayerState<ABangarangPlayerState>();
	
	AMW_Character* targetPlayer = nullptr;
	if (ATeamBattleGameState* teamBattleGS = GetGameState<ATeamBattleGameState>())
    {
        if (teamBattleGS->AlivePlayerArr.Num() > 0)
        {
            if (PS)
            {
                int32 myTeamID = PS->GetMyMemberInfo().TeamID;
                int32 myMemberID = PS->GetMyMemberInfo().MemberID;
                for (AMW_Character* otherPlayer : teamBattleGS->AlivePlayerArr)
                {
                    if (otherPlayer && otherPlayer->IsValidLowLevel() && !otherPlayer->IsPendingKillPending() && !otherPlayer->StatusComp->IsDead())
                    {
                        if (ABangarangPlayerState* otherPS = otherPlayer->GetPlayerState<ABangarangPlayerState>())
                        {
                            if (otherPS->GetMyMemberInfo().TeamID == myTeamID && otherPS->GetMyMemberInfo().MemberID != myMemberID) // 같은 팀 우선으로 관전하기!
                            {
                                targetPlayer = otherPlayer;
                                PRINTLOG_CSW(Warning, TEXT("1-0) Selected teammate: %s (Type: %s)"), *otherPlayer->GetName(), *otherPlayer->GetClass()->GetName());
                                break;
                            }
                        }
                    }
                }
            }
            if (!targetPlayer)
            {
                for (AMW_Character* otherPlayer : teamBattleGS->AlivePlayerArr)
                {
                    if (otherPlayer && otherPlayer->IsValidLowLevel() && !otherPlayer->IsPendingKillPending() && !otherPlayer->StatusComp->IsDead())
                    {
                    	if (PS)
                    	{
                    		int32 myTeamID = PS->GetMyMemberInfo().TeamID;
                    		int32 myMemberID = PS->GetMyMemberInfo().MemberID;

                    		auto otherPS = otherPlayer->GetPlayerState<ABangarangPlayerState>();
                    		if (otherPS)
                    		{
                    			auto otherMemberInfo = otherPS->GetMyMemberInfo();
                    			if (otherMemberInfo.TeamID != myTeamID/* && otherMemberInfo.MemberID != myMemberID*/) // 다른팀
                    			{
                    				targetPlayer = otherPlayer;
                    				PRINTLOG_CSW(Warning, TEXT("1-1) No teammate, selected AlivePlayerArr first valid: %s (Type: %s)"), 
										*otherPlayer->GetName(), *otherPlayer->GetClass()->GetName());
                    				break;
                    			}
                    		}
                    	}
                    }
                }
            }
        }
        else
        {
            PRINTLOG_CSW(Warning, TEXT("1-2) AlivePlayerArr empty, targetPlayer is nullptr"));
        }
    }
	//SwitchToSpectator(myBangarangPC, targetPlayer);
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(
		TimerHandle,
		[this, myBangarangPC, targetPlayer]()
		{
			SwitchToSpectator(myBangarangPC, targetPlayer);
		},
		delay, // 지연 시간
		false
	);
}

void ATeamBattleGameMode::EndGame()
{
	// 모든 플레이어를 관전자 모드로 전환
	/*for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		if (ABangarangPlayerController* PC = Cast<ABangarangPlayerController>(*Iterator))
		{
			PC->ClearAllTimers();
			PC->ServerRPC_SwitchSpectatorTarget_(nullptr);
			//SwitchToSpectatorWithDelay(PC, 0.f);
		}
	}*/
	if (HasAuthority())
	{
		GetGameInstance<UBangarangGameInstance>()->DestroyMySession();
		//GetWorld()->ServerTravel("/Game/SW/Maps/LobbyMap?listen");
	}

}

void ATeamBattleGameMode::SwitchToSpectator(ABangarangPlayerController* bangarangPC, AMW_Character* targetPlayer)
{
	if (!IsValid(bangarangPC) || !HasAuthority())
	{
		PRINTLOG_CSW(Error, TEXT("SwitchToSpectator: bangarangPC is nullptr or no authority"));
		return;
	}
	if (!IsValid(targetPlayer))
	{
		PRINTLOG_CSW(Error, TEXT("SwitchToSpectator: targetPlayer is nullptr"));
	}
	
	APawn* oldPawn = bangarangPC->GetPawn();
	bangarangPC->UnPossess();
	
	FVector spawnLocation = bangarangPC->GetFocalLocation();
	FRotator spawnRotation = bangarangPC->GetControlRotation();
	if (IsValid(targetPlayer) && !targetPlayer->StatusComp->IsDead())
	{
		auto targetPlayerPC = targetPlayer->GetLocalViewingPlayerController();
		if (targetPlayerPC)
		{
			spawnLocation = targetPlayerPC->GetFocalLocation();
			spawnRotation = targetPlayerPC->GetControlRotation();
		}
		else
		{
			spawnLocation = targetPlayer->GetActorLocation() + FVector(-50, 0, 200);
			spawnRotation = targetPlayer->GetActorLocation().Rotation();
		}
	}

	ABangarangSpectatorPawn* newSpectatorPawn = GetWorld()->SpawnActor<ABangarangSpectatorPawn>(ABangarangSpectatorPawn::StaticClass(), spawnLocation, spawnRotation);
	if (newSpectatorPawn)
	{
		bangarangPC->Possess(newSpectatorPawn);
		if (ABangarangPlayerState* ps = bangarangPC->GetPlayerState<ABangarangPlayerState>())
		{
			ps->SetIsSpectator(true);
		}
		if (IsValid(oldPawn))
		{
			oldPawn->Destroy();
		}
	}
	else
	{
		PRINTLOG_CSW(Error, TEXT("Failed to spawn Spectator Pawn for %s"), *bangarangPC->GetName());
		return;
	}

	if (bangarangPC)
	{
		bangarangPC->ClientRPC_SpectateTargetPlayer(targetPlayer);
		bangarangPC->CurrentSpectateTarget = targetPlayer;
		ForceNetUpdate();
		//bangarangPC->ServerRPC_SwitchSpectatorTarget(0);
		bangarangPC->ClientRPC_ShowSpectateUI(true);
		if (auto teamBattleWidget = Cast<UTeamBattleWidget>(bangarangPC->CurrentMainWidget))
		{
			teamBattleWidget->SetSpectorTargetData(targetPlayer);
		}
	}
}
AActor* ATeamBattleGameMode::FindPlayerStart_Implementation(AController* Player, const FString& IncomingName)
{
	ABangarangPlayerState* PS = Player ? Player->GetPlayerState<ABangarangPlayerState>() : nullptr;
	if (!PS)
		return Super::FindPlayerStart_Implementation(Player, IncomingName);

	// 현재 월드의 모든 PlayerStart 검색
	TArray<AActor*> PlayerStarts;
	UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);

	// 팀 ID 기반으로 해당 팀의 Start를 찾음
	FName RequiredTag = *FString::Printf(TEXT("Team%d"), PS->GetMyMemberInfo().TeamID);
	for (AActor* Start : PlayerStarts)
	{
		if (Start->Tags.Contains(RequiredTag))
		{
			// 아직 안 쓴 Start인지 확인하는 로직을 추가하는 것도 좋음
			return Start;
		}
	}

	// fallback
	return Super::FindPlayerStart_Implementation(Player, IncomingName);
}