// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/UIManagerGISubsystem.h"

#include "Bangarang.h"
#include "BangarangGameMode.h"
#include "Blueprint/UserWidget.h"
#include "GameMode/TeamBattleGameMode.h"
#include "UI/OptionWidget.h"

UUIManagerGISubsystem::UUIManagerGISubsystem()
{
	static ConstructorHelpers::FClassFinder<UOptionWidget> temp(TEXT("/Game/SW/WBP/WBP_OptionWidget.WBP_OptionWidget_C"));
	if (temp.Succeeded())
		OptionWidgetClass = temp.Class;
}

void UUIManagerGISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	PRINTLOG(Warning, TEXT("UUIManagerGISubsystem Initialize"));

	if (!OptionWidgetClass)
	{
		PRINTLOG(Warning, TEXT("OptionWidgetClass is nullptr"));
		return;
	}
	OptionWidget = CreateWidget<UOptionWidget> (GetWorld(), OptionWidgetClass);
	if (!OptionWidget)
	{
		PRINTLOG(Warning, TEXT("OptionWidget is nullptr"));
		return;
	}
}

void UUIManagerGISubsystem::ShowOptionWidget()
{
	PRINTLOG(Log, TEXT("Show Option Widget"));
	if (!OptionWidget->IsInViewport())
	{
		PRINTLOG(Log, TEXT("!OptionWidget->IsInViewport()"));
		OptionWidget->AddToViewport(10);
	}
	OptionWidget->SetVisibility(ESlateVisibility::Visible);
	
	// 입력 모드 설정
	if (APlayerController* pc = GetWorld()->GetFirstPlayerController())
	{
		pc->bShowMouseCursor = true;
		FInputModeGameAndUI inputMode;
		inputMode.SetHideCursorDuringCapture(false); // 마우스 누를 때 마우스 안사라지도록 설정
		pc->SetInputMode(inputMode);
	}
}

void UUIManagerGISubsystem::HideOptionWidget()
{
	PRINTLOG(Log, TEXT("Hide Option Widget"));
	OptionWidget->SetVisibility(ESlateVisibility::Hidden);

	if (APlayerController* pc = GetWorld()->GetFirstPlayerController())
	{
		if (GetWorld()->GetAuthGameMode()->IsA<ATeamBattleGameMode>())
		{
			pc->bShowMouseCursor = false;
			FInputModeGameAndUI inputMode;
			inputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
			pc->SetInputMode(inputMode);
		}
		else
		{
			pc->bShowMouseCursor = true;
			FInputModeUIOnly inputMode;
			inputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
			pc->SetInputMode(inputMode);
		}
	}
}

