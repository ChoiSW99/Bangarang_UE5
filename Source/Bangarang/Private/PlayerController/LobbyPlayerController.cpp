// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerController/LobbyPlayerController.h"

#include "Bangarang.h"
#include "UI/LobbyWidget.h"

ALobbyPlayerController::ALobbyPlayerController()
{
	ConstructorHelpers::FClassFinder<UUserWidget> temp (TEXT("/Game/SW/WBP/Lobby/WBP_Lobby.WBP_Lobby_C"));
	if (temp.Succeeded())
		WidgetClass = temp.Class;
}

void ALobbyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (IsLocalController())
		ShowCurrentMainWidget();
}

void ALobbyPlayerController::ShowCurrentMainWidget()
{
	PRINTLOG(Log, TEXT("ClientRPC_ShowUI"));
	if (!IsLocalController())
	{
		PRINTLOG(Log, TEXT("!IsLocalController"));
		return;
	}
	if (!WidgetClass)
	{		
		PRINTLOG(Log, TEXT("!WidgetClass"));
		return;
	}
	Super::ShowCurrentMainWidget();

	// 입력 모드
	bShowMouseCursor = true;
	FInputModeUIOnly inputMode;
	SetInputMode(inputMode);
}
