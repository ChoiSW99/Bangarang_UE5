// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePlayerController.h"
#include "GameFramework/PlayerController.h"
#include "LobbyPlayerController.generated.h"

class ULobbyWidget;
/**
 * 
 */
UCLASS()
class BANGARANG_API ALobbyPlayerController : public ABasePlayerController
{
	GENERATED_BODY()

	ALobbyPlayerController();
public:
	virtual void BeginPlay() override;
	
	//UFUNCTION(Client, Reliable)
	virtual void ShowCurrentMainWidget() override;
	
};
