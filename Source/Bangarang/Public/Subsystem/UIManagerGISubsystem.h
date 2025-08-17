// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UIManagerGISubsystem.generated.h"

class UOptionWidget;

UENUM(BlueprintType)
enum class EMainUIType : uint8
{
	Lobby,
	WaitingRoom,
	TeamBattle
};

/**
 * 게임플레이 시작~끝 동안 각 클라, 서버마다 존재한다.
 * 각 레벨에 필요한 UI Subclass들을 갖고있으며,
 * 필요시 전환해주는 기능을 한다.
 */
UCLASS()
class BANGARANG_API UUIManagerGISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UUIManagerGISubsystem();
public:
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	void ShowOptionWidget();
	void HideOptionWidget();

	void UpdateInputMode();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UOptionWidget> OptionWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UOptionWidget> OptionWidget;
};
