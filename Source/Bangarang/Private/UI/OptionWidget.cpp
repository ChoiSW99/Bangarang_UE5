// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/OptionWidget.h"

#include "Bangarang.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/ComboBox.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Subsystem/UIManagerGISubsystem.h"
#include "Utils/StringUtils.h"

void UOptionWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//
	GameUserSettings = UGameUserSettings::GetGameUserSettings();

	InitializeScreenModeComboBox(); // 화면모드 옵션 세팅
	InitializeResoultionComboBox(); // 해상도 옵션 세팅
	// InitializeVSync();
	// InitializeFramerate();
	// 콜백 함수 바인딩
	ComboBox_ScreenMode->OnSelectionChanged.AddDynamic(this, &UOptionWidget::OnScreenModeChanged);
	ComboBox_Resolution->OnSelectionChanged.AddDynamic(this, &UOptionWidget::OnResolutionChanged);
	
	Btn_Close->OnClicked.AddDynamic(this, &UOptionWidget::OnBtn_CloseClicked);

	Slider_MasterVolume->OnValueChanged.AddDynamic(this, &UOptionWidget::OnSlider_MasterVolumeValueChanged);
	Slider_BGMVolume->OnValueChanged.AddDynamic(this, &UOptionWidget::OnSlider_BGMVolumeValueChanged);
	Slider_SFXVolume->OnValueChanged.AddDynamic(this, &UOptionWidget::OnSlider_SFXVolumeValueChanged);
}

void UOptionWidget::InitializeScreenModeComboBox()
{
	ComboBox_ScreenMode->ClearOptions();
	
	ComboBox_ScreenMode->AddOption(TEXT("전체 화면"));
	ComboBox_ScreenMode->AddOption(TEXT("전체 창모드"));
	ComboBox_ScreenMode->AddOption(TEXT("창모드"));

	EWindowMode::Type currentWindowMode = GameUserSettings->GetFullscreenMode();
	int32 selectedIndex = 0;

	switch (currentWindowMode)
	{
	case EWindowMode::Fullscreen: selectedIndex = 0; break;
	case EWindowMode::WindowedFullscreen: selectedIndex = 1; break;
	case EWindowMode::Windowed: selectedIndex = 2; break;
	}
	ComboBox_ScreenMode->SetSelectedIndex(selectedIndex);
}

void UOptionWidget::InitializeResoultionComboBox()
{
	// TArray<FIntPoint> resolutionsToUse {
	// 	{1920, 1080}, {1600, 1024}, {1280, 800}
	// };
	Resolutions.Reset();
	UKismetSystemLibrary::GetSupportedFullscreenResolutions(Resolutions);
	Resolutions.Sort([](const FIntPoint& p1, const FIntPoint& p2)
		{
			if (p1.X == p2.X) return p1.Y < p2.Y;
			return p1.X < p2.X;
		});

	ComboBox_Resolution->ClearOptions();
	for (const auto& resolution : Resolutions)
	{
		const auto resolutionString = FString::Printf(TEXT("%d x %d"), resolution.X, resolution.Y);
		//if (resolutionsToUse.Contains(resolution))
			ComboBox_Resolution->AddOption(resolutionString);
	}

	// 현재 해상도
	const auto currentResolution = GameUserSettings->GetScreenResolution();
	const auto selectedIndex = Resolutions.IndexOfByPredicate([&currentResolution](const FIntPoint& inResolution)
	{
		return inResolution == currentResolution;
	});
	
	if (selectedIndex < 0)
		ComboBox_Resolution->SetSelectedIndex(0);
	else
		ComboBox_Resolution->SetSelectedIndex(selectedIndex);
}

void UOptionWidget::OnScreenModeChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	// const auto selectedWindowMode = GameUserSettings->GetFullscreenMode();
	EWindowMode::Type newWindowMode = EWindowMode::Windowed;

	if (SelectedItem == TEXT("전체 화면"))
		newWindowMode = EWindowMode::Fullscreen;
	else if (SelectedItem == TEXT("전체 창모드"))
		newWindowMode = EWindowMode::WindowedFullscreen;
	else if (SelectedItem == TEXT("창모드"))
		newWindowMode = EWindowMode::Windowed;
	PRINTLOG_CSW(Warning, TEXT("%s"), *UEnum::GetValueAsString(newWindowMode));
	GameUserSettings->SetFullscreenMode(newWindowMode);
	GameUserSettings->ApplySettings(false);

	// DPI Scale 값 가져오기
	float DPIScale = UWidgetLayoutLibrary::GetViewportScale(this);
	PRINTLOG_CSW(Warning, TEXT("Current DPI Scale: %f"), DPIScale);

	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	PRINTLOG_CSW(Warning, TEXT("Viewport Size: %f x %f"), ViewportSize.X, ViewportSize.Y);
}

void UOptionWidget::OnResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	const auto selectedResolution = Resolutions[ComboBox_Resolution->GetSelectedIndex()];
	GameUserSettings->SetScreenResolution(selectedResolution);
	GameUserSettings->ApplySettings(false);
	
    // DPI Scale 값 가져오기
    float DPIScale = UWidgetLayoutLibrary::GetViewportScale(this);
    PRINTLOG_CSW(Warning, TEXT("Current DPI Scale: %f"), DPIScale);

	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	PRINTLOG_CSW(Warning, TEXT("Viewport Size: %f x %f"), ViewportSize.X, ViewportSize.Y);
}


void UOptionWidget::OnBtn_CloseClicked()
{
	GetGameInstance()->GetSubsystem<UUIManagerGISubsystem>()->HideOptionWidget();
}

void UOptionWidget::OnSlider_MasterVolumeValueChanged(float value)
{
	Txt_MasterVolume->SetText(FText::FromString(FString::FromInt(value)));
	
	// TODO : SoundManager의 Sound Mix 조절해주기
}

void UOptionWidget::OnSlider_BGMVolumeValueChanged(float value)
{
	Txt_BGMVolume->SetText(FText::FromString(FString::FromInt(value)));
	
	// TODO : SoundManager의 Sound Mix 조절해주기
}

void UOptionWidget::OnSlider_SFXVolumeValueChanged(float value)
{ 
	Txt_SFXVolume->SetText(FText::FromString(FString::FromInt(value)));
	
	// TODO : SoundManager의 Sound Mix 조절해주기
}


// void UOptionWidget::InitializeVSync()
// {
// 	CheckBox_VSync->SetIsChecked(GameUserSettings->IsVSyncEnabled());
// 	CheckBox_VSync->OnCheckStateChanged.Clear();
//
// 	CheckBox_VSync->OnCheckStateChanged.AddDynamic(this,  &UOptionWidget::OnVSyncChanged);
// }

// void UOptionWidget::OnVSyncChanged(bool bIsChecked)
// {
// 	GameUserSettings->SetVSyncEnabled(bIsChecked);
// 	GameUserSettings->ApplySettings(false);
// }

// void UOptionWidget::InitializeFramerate()
// {
// 	//Selection_Frameration->Clear
// 	int framerateOptionIndex = 0;
// 	// constexpr - 컴파일타임 상수
// 	constexpr EFramerate framerate[] = {
// 		EFramerate::FPS_30,
// 		EFramerate::FPS_48,
// 		EFramerate::FPS_60,
// 		EFramerate::FPS_120,
// 		EFramerate::FPS_Uncapped
// 	};
// 	
// 	// for (const auto& framerate : FramerateOptions)
// 	// {
// 	// 	Selection_Frameration
// 	// }
// 	
// }