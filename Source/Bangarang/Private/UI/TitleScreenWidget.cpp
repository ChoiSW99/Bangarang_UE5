#include "UI/TitleScreenWidget.h"

#include "Bangarang.h"
#include "Components/Button.h"
#include "Framework/Styling/ButtonWidgetStyle.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Subsystem/UIManagerGISubsystem.h"

void UTitleScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UISubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UUIManagerGISubsystem>();

	SetupButtonStyles();
	
	// 콜백 바인딩
	Btn_GameStart->OnClicked.AddDynamic(this, &UTitleScreenWidget::OnBtn_GameStartClicked);
	Btn_Option->OnClicked.AddDynamic(this, &UTitleScreenWidget::OnBtn_OptionClicked);
	Btn_GameExit->OnClicked.AddDynamic(this, &UTitleScreenWidget::OnBtn_GameExitClicked);
}
	

void UTitleScreenWidget::SetupButtonStyles()
{
	PRINTLOG_CSW(Warning, TEXT("SetupButtonStyles"));
	USlateWidgetStyleAsset* SlateAsset = LoadObject<USlateWidgetStyleAsset>(
		nullptr, TEXT("/Game/SW/WBP/WS_DefaultButton.WS_DefaultButton"));

	if (!SlateAsset)
	{
		PRINTLOG_CSW(Error, TEXT("Error - !SlateAsset"));
		return;
	};
	const FButtonStyle* ButtonStyle = SlateAsset->GetStyle<FButtonStyle>();
	Btn_GameStart->SetStyle(*ButtonStyle);
	Btn_Option->SetStyle(*ButtonStyle);
	Btn_GameExit->SetStyle(*ButtonStyle);
}

void UTitleScreenWidget::OnBtn_GameStartClicked()
{
	// TODO: 사운드 재생
}

void UTitleScreenWidget::OnBtn_OptionClicked()
{
	if (!UISubsystem)
	{
		UISubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UUIManagerGISubsystem>();
	}

	if (UISubsystem)
	{
		UISubsystem->ShowOptionWidget();
	}

	// TODO: 사운드 재생
}

void UTitleScreenWidget::OnBtn_GameExitClicked()
{
	// TODO: 게임 데이터 저장 등
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, false);
}
