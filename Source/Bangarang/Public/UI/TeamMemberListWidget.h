// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/TeamInfo.h"
#include "TeamMemberListWidget.generated.h"

class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class BANGARANG_API UTeamMemberListWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Team Member List")
	FTeamInfo TeamInfo;

	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_TeamNumber;

	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_Member1;

	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_Member1;

	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_Member2;
	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_Member2;
	
	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_Bot1;
	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_Bot1;

	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UButton> Btn_Bot2;
	UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	TObjectPtr<UTextBlock> Txt_Bot2;
	
	// UPROPERTY(VisibleAnywhere, meta =(BindWidget), Category = "UI")
	// TObjectPtr<class UImage> Img_ReadyCheck;
	
	void UpdateTeamInfo(const FTeamInfo& teamInfo);

protected:
	void TryChangeTeam(int32 teamId, int32 memberID);
	void TryAddBot(int32 teamId, int32 memberID);
	void TryRemoveBot(int32 teamId, int32 memberID);
	
	UFUNCTION()
	void OnBtn_Member1Clicked();
	UFUNCTION()
	void OnBtn_Member2Clicked();

	UFUNCTION()
	void OnBtn_Bot1Clicked();
	UFUNCTION()
	void OnBtn_Bot2Clicked();
};
