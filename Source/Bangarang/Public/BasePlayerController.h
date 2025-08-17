// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BasePlayerController.generated.h"

/**
 *    로비, 대기방, 팀전투 시의 PlayerController의 공통 부분을 묶은 클래스
 */
UCLASS()
class BANGARANG_API ABasePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "LobbyPlayerController")
	TSubclassOf<UUserWidget> WidgetClass;

	UPROPERTY(VisibleAnywhere, Category = "LobbyPlayerController")
	TObjectPtr<UUserWidget> CurrentMainWidget;

	//UFUNCTION(Client, Reliable)
	virtual void ShowCurrentMainWidget(); /* ShowUI 내부에서 호출됨 */

	virtual void OnWidgetCreated();
};
