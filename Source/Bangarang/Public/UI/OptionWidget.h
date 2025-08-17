// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OptionWidget.generated.h"

class UComboBoxKey;
class UComboBoxString;
class UTextBlock;
class UComboBox;
class USlider;
class UButton;
/**
 * 
 */
UCLASS()
class BANGARANG_API UOptionWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	
	// 닫기 버튼
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UButton> Btn_Close;

	// 그래픽 설정
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UComboBoxString> ComboBox_ScreenMode;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UComboBoxString> ComboBox_Resolution;

	// 사운드 설정
	  // 마스터 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<USlider> Slider_MasterVolume;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_MasterVolume;

	  // 백그라운드 뮤직
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<USlider> Slider_BGMVolume;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_BGMVolume;
	// 효과음
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<USlider> Slider_SFXVolume;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> Txt_SFXVolume;
	
protected:
	UPROPERTY()
	TObjectPtr<UGameUserSettings> GameUserSettings;
	
	void InitializeScreenModeComboBox(); // 화면 크기
	void InitializeResoultionComboBox(); // 해상도
	
	UFUNCTION()
	void OnScreenModeChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
	
	UFUNCTION() 
	void OnResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
	

	UPROPERTY()
	TArray<FIntPoint> Resolutions;

	// // VSync
	// void InitializeVSync();
	//
	// UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "UI")
	// TObjectPtr<UCheckBox>  CheckBox_VSync;
	//
	// UFUNCTION()
	// void OnVSyncChanged(bool bIsChecked);
	//
	// // 프레임
	// void InitializeFramerate();

	// UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "UI")
	// TObjectPtr<USelectionBase> Selection_Frameration;
	
	UFUNCTION()
	void OnBtn_CloseClicked();
	
	UFUNCTION()
	void OnSlider_MasterVolumeValueChanged(float value);
	
	UFUNCTION()
	void OnSlider_BGMVolumeValueChanged(float value);
	
	UFUNCTION()
	void OnSlider_SFXVolumeValueChanged(float value);
	
};
