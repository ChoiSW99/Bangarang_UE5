// Copyright Epic Games, Inc. All Rights Reserved.

#include "BangarangPlayerController.h"

#include "Bangarang.h"
#include "GameFramework/Pawn.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/Button.h"
#include "Components/MinimapComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/SpectatorPawn.h"
#include "GameState/TeamBattleGameState.h"
#include "MW/MW_Character.h"
#include "Net/UnrealNetwork.h"
#include "PlayerState/BangarangPlayerState.h"
#include "UI/MinimapWidget.h"
#include "UI/OverheadHPWidget.h"
#include "UI/TeamBattleWidget.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

ABangarangPlayerController::ABangarangPlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.f;

	// UI
	ConstructorHelpers::FClassFinder<UUserWidget> temp (TEXT("/Game/SW/WBP/Battle/WBP_TeamBattle.WBP_TeamBattle_C"));
	if (temp.Succeeded())
		WidgetClass = temp.Class;
}

void ABangarangPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABangarangPlayerController, CurrentSpectateTarget);
}


void ABangarangPlayerController::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	if (IsLocalController())
		ShowCurrentMainWidget();
	
	GetWorldTimerManager().SetTimer(HpInitHandle, this, &ABangarangPlayerController::TryInitializeAllHPBars, 1.f, false, 1.f);
}

void ABangarangPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ABangarangPlayerController::SetupInputComponent()
{
	// set up gameplay key bindings
	Super::SetupInputComponent();

	// Add Input Mapping Context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// Setup mouse input events
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Started, this, &ABangarangPlayerController::OnInputStarted);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, this, &ABangarangPlayerController::OnSetDestinationTriggered);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, this, &ABangarangPlayerController::OnSetDestinationReleased);
		EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Canceled, this, &ABangarangPlayerController::OnSetDestinationReleased);

		// Setup touch input events
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Started, this, &ABangarangPlayerController::OnInputStarted);
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Triggered, this, &ABangarangPlayerController::OnTouchTriggered);
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Completed, this, &ABangarangPlayerController::OnTouchReleased);
		EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Canceled, this, &ABangarangPlayerController::OnTouchReleased);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ABangarangPlayerController::TryInitializeAllHPBars()
{
	static int32 RetryCount = 0;
	const int32 MaxRetries = 100;

	if (RetryCount >= MaxRetries)
	{
		PRINTLOG_CSW(Error, TEXT("TryInitializeAllHPBars: Max retries (%d) reached, stopping"), MaxRetries);
		GetWorldTimerManager().ClearTimer(HpInitHandle);
		return;
	}

	bool bAllInitialized = true;

	for (TActorIterator<AMW_Character> It(GetWorld()); It; ++It)
	{
		if (!InitializeHPBar(*It))
		{
			bAllInitialized = false;
			PRINTLOG_CSW(Warning, TEXT("Failed to initialize HP bar for %s"), *It->GetName());
		}
	}

	if (!bAllInitialized)
	{
		RetryCount++;
		PRINTLOG_CSW(Warning, TEXT("Some HP bars were not initialized. Retrying (%d/%d)..."), RetryCount, MaxRetries);
		GetWorldTimerManager().SetTimer(HpInitHandle, this, &ABangarangPlayerController::TryInitializeAllHPBars, 1.f, false);
	}
	else
	{
		PRINTLOG_CSW(Warning, TEXT("All HP bars initialized successfully"));
		GetWorldTimerManager().ClearTimer(HpInitHandle);
		RetryCount = 0;
	}
}

bool ABangarangPlayerController::InitializeHPBar(AMW_Character* InCharacter)
{
	if (!InCharacter || !InCharacter->HPBarWidgetComp || InCharacter->bIsHPBarInitialized)
	{
		return true;
	}

	UUserWidget* Widget = InCharacter->HPBarWidgetComp->GetUserWidgetObject();
	if (!Widget)
	{
		PRINTLOG_CSW(Warning, TEXT("HPBarWidgetComp has no UserWidget for %s"), *InCharacter->GetName());
		return false;
	}

	UOverheadHPWidget* OverheadHPWidget = Cast<UOverheadHPWidget>(Widget);
	if (!OverheadHPWidget)
	{
		PRINTLOG_CSW(Warning, TEXT("Failed to cast UserWidget to UOverheadHPWidget for %s"), *InCharacter->GetName());
		return false;
	}

	ABangarangPlayerState* PS = InCharacter->GetPlayerState<ABangarangPlayerState>();
	if (!PS)
	{
		PRINTLOG_CSW(Error, TEXT("ABangarangPlayerState is nullptr for %s"), *InCharacter->GetName());
		return false;
	}

	if (auto* TeamInfo = PS->GetTeamInfo())
	{
		OverheadHPWidget->UpdatePlayerName(FText::FromString(PS->GetMyMemberInfo().MemberName));
		OverheadHPWidget->InitializeColor(TeamInfo->Color);
		InCharacter->bIsHPBarInitialized = true;
		PRINTLOG_CSW(Warning, TEXT("Initialized HP Bar for: %s"), *InCharacter->GetName());
		return true;
	}

	PRINTLOG_CSW(Warning, TEXT("TeamInfo is null for %s"), *InCharacter->GetName());
	return false;
}

void ABangarangPlayerController::SwitchToNextSpectatorTarget()
{
	//if (GetSpectatorPawn())
	//{
		ServerRPC_SwitchSpectatorTarget(1);
	//}
}

void ABangarangPlayerController::SwitchToPreviousSpectatorTarget()
{
	//if (GetSpectatorPawn())
	//{
		ServerRPC_SwitchSpectatorTarget(-1);
	//}
}

void ABangarangPlayerController::ServerRPC_SwitchSpectatorTarget__Implementation(AMW_Character* targetPlayer)
{
	ClientRPC_SpectateTargetPlayer(targetPlayer);

}

void ABangarangPlayerController::ServerRPC_SwitchSpectatorTarget_Implementation(int direction)
{
	if (!HasAuthority()) return;
	PRINTLOG_CSW(Warning, TEXT("ServerRPC_SwitchSpectatorTarget"));

	if (ATeamBattleGameState* teamBattleGS = GetWorld()->GetGameState<ATeamBattleGameState>())
	{
		int aliveCnt = teamBattleGS->AlivePlayerArr.Num();
		PRINTLOG_CSW(Warning, TEXT("Alive Player Arr Num = %d"), aliveCnt);
		if (aliveCnt > 0)
		{
			int32 CurrentIndex = -1;
			if (CurrentSpectateTarget && CurrentSpectateTarget->IsValidLowLevel() && !CurrentSpectateTarget->IsPendingKillPending())
			{
				CurrentIndex = teamBattleGS->AlivePlayerArr.Find(CurrentSpectateTarget);
			}
			
			if (CurrentIndex == -1)
			{
				CurrentIndex = 0;
				PRINTLOG_CSW(Warning, TEXT("No valid CurrentSpectateTarget, defaulting to index 0"));
			}

			int32 newIndex = (CurrentIndex + direction + aliveCnt) % aliveCnt;
			AMW_Character* NewTarget = teamBattleGS->AlivePlayerArr[newIndex];
			
			if (IsValid(NewTarget) && !NewTarget->StatusComp->IsDead())
			{
				CurrentSpectateTarget = NewTarget;
				PRINTLOG_CSW(Warning, TEXT("Spectate) currentIndex=%d -> newIndex=%d, NewTarget=%s (Type: %s)"), CurrentIndex, newIndex, *NewTarget->GetName(), *NewTarget->GetClass()->GetName());
				ClientRPC_SpectateTargetPlayer(NewTarget);
			}
			else
			{
				PRINTLOG_CSW(Error, TEXT("Invalid NewTarget at newIndex=%d"), newIndex);
				ClientRPC_SpectateTargetPlayer(nullptr);
			}
		}
		else
		{
			PRINTLOG_CSW(Error, TEXT("Alive Player Num < 0, switching to free spectator"));
			ClientRPC_SpectateTargetPlayer(nullptr);
		}
	}
}

void ABangarangPlayerController::ClientRPC_SpectateTargetPlayer_Implementation(AMW_Character* targetPlayer)
{
	PRINTLOG_CSW(Warning, TEXT("3) Client_SetSpectateTarget for %s, Target=%s"), *GetName(), targetPlayer ? *targetPlayer->GetName() : TEXT("None"));
    
	CurrentSpectateTarget = targetPlayer;
	if (IsValid(targetPlayer) && !targetPlayer->StatusComp->IsDead())
	{
		SetViewTarget(targetPlayer);
		SetupMinimap(targetPlayer);
	}
	else
	{
		SetViewTarget(nullptr);
		SetupMinimap(nullptr);
	}
}

void ABangarangPlayerController::ClientRPC_ShowSpectateUI_Implementation(bool bShow)
{
	if (CurrentMainWidget)
	{
		if (UTeamBattleWidget* teambattleWidget = Cast<UTeamBattleWidget>(CurrentMainWidget))
		{
			bShowMouseCursor = true;
			FInputModeGameAndUI inputMode;
			SetInputMode(inputMode);

			teambattleWidget->Btn_SpectatePrevious->OnClicked.AddDynamic(this, &ABangarangPlayerController::SwitchToPreviousSpectatorTarget);
			teambattleWidget->Btn_SpectateNext->OnClicked.AddDynamic(this, &ABangarangPlayerController::SwitchToNextSpectatorTarget);
			teambattleWidget->Btn_FreeSpectator->OnClicked.AddDynamic(this, &ABangarangPlayerController::SwitchToFreeSpectator);
			
			teambattleWidget->SetSpectatorMode(bShow);
		}
	}
	else
	{
		PRINTLOG_CSW(Error, TEXT("CurrentMainWidget is null"));
	}
}


void ABangarangPlayerController::OnInputStarted()
{
	StopMovement();
}

// Triggered every frame when the input is held down
void ABangarangPlayerController::OnSetDestinationTriggered()
{
	// We flag that the input is being pressed
	FollowTime += GetWorld()->GetDeltaSeconds();
	
	// We look for the location in the world where the player has pressed the input
	FHitResult Hit;
	bool bHitSuccessful = false;
	if (bIsTouch)
	{
		bHitSuccessful = GetHitResultUnderFinger(ETouchIndex::Touch1, ECollisionChannel::ECC_Visibility, true, Hit);
	}
	else
	{
		bHitSuccessful = GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
	}

	// If we hit a surface, cache the location
	if (bHitSuccessful)
	{
		CachedDestination = Hit.Location;
	}
	
	// Move towards mouse pointer or touch
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn != nullptr)
	{
		FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
		ControlledPawn->AddMovementInput(WorldDirection, 1.0, false);
	}
}

void ABangarangPlayerController::OnSetDestinationReleased()
{
	// If it was a short press
	if (FollowTime <= ShortPressThreshold)
	{
		// We move there and spawn some particles
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, CachedDestination);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, CachedDestination, FRotator::ZeroRotator, FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);
	}

	FollowTime = 0.f;
}

// Triggered every frame when the input is held down
void ABangarangPlayerController::OnTouchTriggered()
{
	bIsTouch = true;
	OnSetDestinationTriggered();
}

void ABangarangPlayerController::OnTouchReleased()
{
	bIsTouch = false;
	OnSetDestinationReleased();
}

/** 서버에서만 호출된다. */
void ABangarangPlayerController::PostSeamlessTravel()
{
	Super::PostSeamlessTravel();

	//PRINTLOG(Log, TEXT("PostSeamlessTravel"));

}

void ABangarangPlayerController::RequestChangeTeam(int32 teamID)
{
	if (HasAuthority())
	{
		ServerRPC_ChangeTeam_Implementation(teamID);
	}
	else
	{
		ServerRPC_ChangeTeam(teamID);
	}
}

void ABangarangPlayerController::OnWidgetCreated()
{
	Super::OnWidgetCreated();

	auto mwCharacter = GetPawn<AMW_Character>();
	if (mwCharacter && mwCharacter->MinimapComp)
	{
		if (auto widget = mwCharacter->HPBarWidgetComp->GetWidget())
		{
			if (auto overheadHPWidget = Cast<UOverheadHPWidget>(widget))
			{
				auto ps = GetPlayerState<ABangarangPlayerState>();
				overheadHPWidget->InitializeColor(ps->GetTeamInfo()->Color);
			}
		}
		
		mwCharacter->MinimapComp->InitializeMinimap(mwCharacter->MiniMapScene2D);
		SetupMinimap(mwCharacter);
	}
}

void ABangarangPlayerController::SetupMinimap(AMW_Character* mwCharacter)
{
	if (!CurrentMainWidget) return;
	
	if (auto teambattleWidget = Cast<UTeamBattleWidget>(CurrentMainWidget))
	{
		if (teambattleWidget->WBP_Minimap)
		{
			if (!mwCharacter)
			{
				teambattleWidget->WBP_Minimap->SetVisibility(ESlateVisibility::Hidden);
			}
			else
			{
				teambattleWidget->WBP_Minimap->SetVisibility(ESlateVisibility::Visible);
				teambattleWidget->WBP_Minimap->SetupMinimap(mwCharacter->MinimapComp->MiniMapRenderTarget);
			}
		}
	}
}

void ABangarangPlayerController::SwitchToFreeSpectator()
{
	CurrentSpectateTarget = nullptr;
	ServerRPC_SwitchSpectatorTarget_(nullptr);
}


void ABangarangPlayerController::ServerRPC_ChangeTeam_Implementation(int32 teamID)
{
	auto ps = GetPlayerState<ABangarangPlayerState>();
	if (ps)
	{
		ps->ChangeTeamInfo(teamID, 1);
	}
}

void ABangarangPlayerController::ClientRPC_ShowWidget_Implementation()
{
	ShowCurrentMainWidget();
}

void ABangarangPlayerController::ShowCurrentMainWidget()
{
	Super::ShowCurrentMainWidget();
	
	// 입력 모드
	bShowMouseCursor = false;
	FInputModeGameAndUI inputMode;
	SetInputMode(inputMode);
}

void ABangarangPlayerController::BeginDestroy()
{
	if (GetWorld() && IsValid(GetWorld()))
	{
		GetWorldTimerManager().ClearAllTimersForObject(this);
	}
	Super::BeginDestroy();
}

void ABangarangPlayerController::ClearAllTimers()
{
	if (GetWorld() && IsValid(GetWorld()))
	{
		GetWorldTimerManager().ClearAllTimersForObject(this);
	}
}

