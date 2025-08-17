// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TeamBattleWidget.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/Image.h"
#include "Components/MinimapComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/TextureRenderTarget2D.h"
#include "GameMode/TeamBattleGameMode.h"
#include "GameState/TeamBattleGameState.h"
#include "MW/Components/EquipComponent.h"
#include "MW/Components/MoveComponent.h"
#include "MW/Weapon/W_Glove.h"
#include "MW/Weapon/W_Hammer.h"
#include "PlayerState/BangarangPlayerState.h"
#include "SW/VictoryCameraActor.h"
#include "UI/MagneticFieldWidget.h"
#include "UI/SkillBoxWidget.h"
#include "Windows/WindowsApplication.h"


void UTeamBattleWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CanvasPanel_Victory->SetVisibility(ESlateVisibility::Hidden);

	WBP_QSkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
	WBP_ESkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
	WBP_DodgeSkillBoxWidget->SetVisibility(ESlateVisibility::Visible);

	WBP_QSkillBoxWidget->Txt_SkillKey->SetText(FText::FromString("Q"));
	WBP_ESkillBoxWidget->Txt_SkillKey->SetText(FText::FromString("E"));
	WBP_DodgeSkillBoxWidget->Txt_SkillKey->SetText(FText::FromString("Dodge"));
}

void UTeamBattleWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!TeamBattleGS)
	{
		TeamBattleGS = GetWorld()
			? GetWorld()->GetGameState<ATeamBattleGameState>()
			: nullptr;
		if (!TeamBattleGS)
			return;
	}

	bool bIsShrinking = TeamBattleGS->IsShrinking();
	
	float remainingTime = bIsShrinking
						? TeamBattleGS->GetRemainingShrinkTime()
						: TeamBattleGS->GetRemainingWaitTime();

	float duration = bIsShrinking
					? TeamBattleGS->GetShrinkDuration()
					: TeamBattleGS->GetRemainingWaitTime();

	UpdateMagneticFieldTimeUI(bIsShrinking, remainingTime, duration);

	UpdateDodgeCoolDown();
	UpdateSkillCoolDown();
}

void UTeamBattleWidget::BeginDestroy()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	}
	Super::BeginDestroy();
}

void UTeamBattleWidget::SetSpectatorMode(bool bShow)
{
	if (bShow)
	{
		// 관전자 모드의 UI를 보여준다.
		Border_HPBar->SetVisibility(ESlateVisibility::Hidden);
		WBP_QSkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		WBP_ESkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		WBP_DodgeSkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		
		Txt_Mode->SetVisibility(ESlateVisibility::Visible);
		Btn_SpectatePrevious->SetVisibility(ESlateVisibility::Visible);
		Btn_SpectateNext->SetVisibility(ESlateVisibility::Visible);
		Btn_FreeSpectator->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		Txt_Mode->SetVisibility(ESlateVisibility::Hidden);
		Btn_SpectatePrevious->SetVisibility(ESlateVisibility::Hidden);
		Btn_SpectateNext->SetVisibility(ESlateVisibility::Hidden);
		Btn_FreeSpectator->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UTeamBattleWidget::SetSpectorTargetData(AMW_Character* TargetPlayer)
{
	// 미니맵 세팅
	TargetPlayer->MinimapComp->MiniMapRenderTarget;
	//
	// // HP 세팅
	// TargetPlayer->StatusComp->GetNowHealth();
	//
}

void UTeamBattleWidget::UpdateMagneticFieldTimeUI(bool bShrinking, float remainingTime, float duration)
{
	WBP_MagneticField->SetProgressBar_TimePercent(bShrinking, remainingTime/duration);
	
	int32 totalSecond = FMath::Max(FMath::FloorToInt(remainingTime), 0);
	int32 minutes = totalSecond / 60;
	int32 seconds = totalSecond % 60;

	if (bShrinking)
	{
		FString TimeText = FString::Printf(TEXT("자기장 축소 중 %02d:%02d"), minutes, seconds);
		WBP_MagneticField->SetTxt_Time(FText::FromString(TimeText));		
	}
	else
	{
		FString TimeText = FString::Printf(TEXT("다음 자기장 축소까지 %02d:%02d"), minutes, seconds);
		WBP_MagneticField->SetTxt_Time(FText::FromString(TimeText));
	}
}

void UTeamBattleWidget::UpdateTxtPlayerNum(int32 currentPlayerNum, int32 maxPlayerNum)
{
	FString num = FString::Printf(TEXT("생존 인원 %d/%d"), currentPlayerNum, maxPlayerNum);
	Txt_PlayerNum->SetText(FText::FromString(num));
}

void UTeamBattleWidget::ShowVictoryMessage(const FTeamInfo& TeamInfo)
{
	int32 owningPlayerTeamID = -1;
	bool bVictory = false;
	
	if (GetOwningPlayer()->GetPawn())
	{
		auto ps = GetOwningPlayer()->GetPawn()->GetPlayerState<ABangarangPlayerState>();
		if (ps)
		{
			owningPlayerTeamID = ps->GetMyMemberInfo().TeamID;
		}
	}
	
	CanvasPanel_Victory->SetVisibility(ESlateVisibility::Visible);

	SetSpectatorMode(false);

	TArray<FMemberInfo> aliveMembers;
	for (int32 i = 0; i < TeamInfo.bExistMember.Num(); ++i)
	{
		if (TeamInfo.bExistMember[i])
		{
			aliveMembers.Add(TeamInfo.MemberInfos[i]);
		}
	}

	if (Txt_Winner0 && aliveMembers.Num() > 0)
	{
		Txt_Winner0->SetText(FText::FromString("[Winner] " + aliveMembers[0].MemberName));
		Txt_Winner0->SetVisibility(ESlateVisibility::Visible);

		if (aliveMembers[0].TeamID == owningPlayerTeamID)
			bVictory = true;
	}
	if (Txt_Winner1 && aliveMembers.Num() > 1)
	{
		Txt_Winner1->SetText(FText::FromString("[Winner] " + aliveMembers[1].MemberName));
		Txt_Winner1->SetVisibility(ESlateVisibility::Visible);
		
		if (aliveMembers[1].TeamID == owningPlayerTeamID)
			bVictory = true;
	}

	FString resultText = bVictory ? TEXT("Victory") : TEXT("Defeat");
	Txt_Result->SetText(FText::FromString(resultText));
	//SetupVictoryCameras(TeamInfo);
}

void UTeamBattleWidget::ShowDeathMessage(const FString& memberName, int32 teamID)
{
	if (UTextBlock* DeathLogText = Cast<UTextBlock>(GetWidgetFromName(TEXT("DeathLogText"))))
	{
		FString currentText = DeathLogText->GetText().ToString();
		FString newEntry = FString::Printf(TEXT("Team %d's %s has died!\n"), teamID, *memberName);
		DeathLogText->SetText(FText::FromString(currentText + newEntry));
		DeathLogText->SetVisibility(ESlateVisibility::Visible);
	}
}


void UTeamBattleWidget::SetupVictoryCameras(const FTeamInfo& TeamInfo)
{
    if (!GetWorld() || !TeamBattleGS)
    {
        UE_LOG(LogTemp, Error, TEXT("UTeamBattleWidget::SetupVictoryCameras: World or TeamBattleGS is null"));
        return;
    }

    APlayerController* PC = GetWorld()->GetFirstPlayerController<ABangarangPlayerController>();
    if (!PC || !PC->IsLocalController())
    {
        UE_LOG(LogTemp, Error, TEXT("UTeamBattleWidget::SetupVictoryCameras: Invalid PlayerController"));
        return;
    }

    TArray<AMW_Character*> alivePlayers;
    for (AMW_Character* player : TeamBattleGS->AlivePlayerArr)
    {
        if (ABangarangPlayerState* PS = player->GetPlayerState<ABangarangPlayerState>())
        {
            if (PS->GetMyMemberInfo().TeamID == TeamInfo.TeamID && TeamInfo.bExistMember[PS->GetMyMemberInfo().MemberID])
            {
                alivePlayers.Add(player);
            }
        }
    }

    // 카메라 1
    if (alivePlayers.Num() > 0)
    {
        VictoryCamera0 = GetWorld()->SpawnActor<AVictoryCameraActor>(FVector::ZeroVector, FRotator::ZeroRotator);
        if (VictoryCamera0)
        {
            // 캐릭터의 정면을 보기 위해 yaw를 캐릭터의 회전과 반대 방향으로 설정
            FRotator CameraRotation = alivePlayers[0]->GetActorRotation() + FRotator(-15.f, 180.f, 0.f);
            VictoryCamera0->SetTarget(alivePlayers[0], CameraRotation, 400.f);
        }
    }

    // 카메라 2
    if (alivePlayers.Num() > 1)
    {
        VictoryCamera1 = GetWorld()->SpawnActor<AVictoryCameraActor>(FVector::ZeroVector, FRotator::ZeroRotator);
        if (VictoryCamera1)
        {
            // 두 번째 캐릭터의 정면을 보기 위해 동일한 방식으로 회전 설정
            FRotator CameraRotation = alivePlayers[1]->GetActorRotation() + FRotator(-15.f, 180.f, 0.f);
            VictoryCamera1->SetTarget(alivePlayers[1], CameraRotation, 400.f);
        }
    }
    else if (alivePlayers.Num() == 1)
    {
        VictoryCamera1 = GetWorld()->SpawnActor<AVictoryCameraActor>(FVector::ZeroVector, FRotator::ZeroRotator);
        if (VictoryCamera1)
        {
            // 동일한 캐릭터를 다른 각도에서 보기 위해 약간 다른 yaw 사용
            FRotator CameraRotation = alivePlayers[0]->GetActorRotation() + FRotator(-15.f, 160.f, 0.f);
            VictoryCamera1->SetTarget(alivePlayers[0], CameraRotation, 400.f);
        }
    }

    // 렌더 타겟 설정
    if (VictoryCamera0 && VictoryCamera1)
    {
        SetupRenderTargets();
        // 기본 뷰는 첫 번째 카메라로 설정
        //PC->SetViewTarget(VictoryCamera0, FViewTargetTransitionParams());
    }
    else if (VictoryCamera0)
    {
        //PC->SetViewTarget(VictoryCamera0, FViewTargetTransitionParams());
    }
}

void UTeamBattleWidget::SetupRenderTargets()
{
    if (!GetWorld()/* || !Img_Winner0 || !Img_Winner1*/)
    {
        UE_LOG(LogTemp, Error, TEXT("UTeamBattleWidget::SetupRenderTargets: Invalid World or Widgets"));
        return;
    }

    RenderTarget0 = NewObject<UTextureRenderTarget2D>(this); //UCanvasRenderTarget2D::CreateCanvasRenderTarget2D(this, UTextureRenderTarget2D::StaticClass(), 1280, 720);
    RenderTarget1 = NewObject<UTextureRenderTarget2D>(this); //UCanvasRenderTarget2D::CreateCanvasRenderTarget2D(this, UTextureRenderTarget2D::StaticClass(), 1280, 720);

    RenderTarget0->InitCustomFormat(400,600, PF_FloatRGBA, true);
    RenderTarget1->InitCustomFormat(400,600, PF_FloatRGBA, true);

    RenderTarget0->ClearColor = FLinearColor::Black;
    RenderTarget1->ClearColor = FLinearColor::Black;

    RenderTarget0->UpdateResourceImmediate();
    RenderTarget1->UpdateResourceImmediate();
    
    // 카메라와 이미지 위젯 연결
    if (VictoryCamera0 && RenderTarget0)
    {
        VictoryCamera0->SetRenderTarget(RenderTarget0);
        FSlateBrush Brush0;
        Brush0.SetResourceObject(RenderTarget0);
        //Img_Winner0->SetBrush(Brush0);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("UTeamBattleWidget::SetupRenderTargets: VictoryCamera0 또는 RenderTarget0이 유효하지 않습니다"));
    }

    if (VictoryCamera1 && RenderTarget1)
    {
        VictoryCamera1->SetRenderTarget(RenderTarget1);
        FSlateBrush Brush1;
        Brush1.SetResourceObject(RenderTarget1);
        //Img_Winner1->SetBrush(Brush1);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("UTeamBattleWidget::SetupRenderTargets: VictoryCamera1 또는 RenderTarget1이 유효하지 않습니다"));
    }
}


void UTeamBattleWidget::UpdateDodgeCoolDown()
{
	if (!WBP_DodgeSkillBoxWidget)
	{
		UE_LOG(LogTemp, Log, TEXT("!WBP_DodgeSkillBoxWidget"));
		return;
	}
	if (!GetOwningPlayer()->GetPawn())
	{
		UE_LOG(LogTemp, Log, TEXT("!GetOwningPlayer()->GetPawn()"));
		WBP_DodgeSkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		return;
	}
	auto mw_character = Cast<AMW_Character>(GetOwningPlayer()->GetPawn());
	if (!mw_character || !mw_character->MoveComp)
	{
		UE_LOG(LogTemp, Log, TEXT("!mw_character || !mw_character->MoveComp"));

		WBP_DodgeSkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	WBP_DodgeSkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
	float dodgeCoolDown = mw_character->MoveComp->LeftDogdeCoolDown;
	if (dodgeCoolDown <= 0.f)
	{
		WBP_DodgeSkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(""));
	}
	else
	{
		FString cooldownText = FString::Printf(TEXT("%.1f"), dodgeCoolDown); // 소수점 한 자리까지 출력
		WBP_DodgeSkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(cooldownText));
	}
	// UE_LOG(LogTemp, Log, TEXT("%f"), dodgeCoolDown);
}

void UTeamBattleWidget::UpdateSkillCoolDown()
{
	if (!WBP_ESkillBoxWidget || !WBP_QSkillBoxWidget) return;

	if (!GetOwningPlayer()->GetPawn())
	{
		WBP_QSkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		WBP_ESkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		return;
	}
	auto mw_character = Cast<AMW_Character>(GetOwningPlayer()->GetPawn());
	if (!mw_character || !mw_character->EquipComp || !mw_character->EquipComp->GetWeapon())
	{
		WBP_QSkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		WBP_ESkillBoxWidget->SetVisibility(ESlateVisibility::Hidden);
		return;
	}
	
	auto weapon = mw_character->EquipComp->GetWeapon();
	if (auto glove = Cast<AW_Glove>(weapon))
	{
		WBP_QSkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
		WBP_ESkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
		float skillECoolDown = glove->Skill1LeftCoolDown;
		float skillQCoolDown = glove->Skill2LeftCoolDown;
		if (skillQCoolDown <= 0.f)
		{
			WBP_QSkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(""));
		}
		else
		{
			FString cooldownText = FString::Printf(TEXT("%.1f"), skillQCoolDown); // 소수점 한 자리까지 출력
			WBP_QSkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(cooldownText));
		}
	
		if (skillECoolDown <= 0.f)
		{
			WBP_ESkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(""));
		}
		else
		{
			FString cooldownText = FString::Printf(TEXT("%.1f"), skillECoolDown); // 소수점 한 자리까지 출력
			WBP_ESkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(cooldownText));
		}
	}
	else if (auto hammer = Cast<AW_Hammer>(weapon))
	{
		WBP_QSkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
		WBP_ESkillBoxWidget->SetVisibility(ESlateVisibility::Visible);
		float skillECoolDown = hammer->Skill1LeftCoolDown;
		float skillQCoolDown = hammer->Skill2LeftCoolDown;
		if (skillQCoolDown <= 0.f)
		{
			WBP_QSkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(""));
		}
		else
		{
			FString cooldownText = FString::Printf(TEXT("%.1f"), skillQCoolDown); // 소수점 한 자리까지 출력
			WBP_QSkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(cooldownText));
		}
	
		if (skillECoolDown <= 0.f)
		{
			WBP_ESkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(""));
		}
		else
		{
			FString cooldownText = FString::Printf(TEXT("%.1f"), skillECoolDown); // 소수점 한 자리까지 출력
			WBP_ESkillBoxWidget->Txt_Cooltime->SetText(FText::FromString(cooldownText));
		}
	}
}

void UTeamBattleWidget::StartTimer(float time)
{
	RemainingTime = time;

	if (!GetOwningPlayer()->GetPawn() || !GetOwningPlayer()->GetPawn()->GetWorld())
	{
		UE_LOG(LogTemp, Warning, TEXT("StartTimer: OwningPlayer or World is null"));
		return;
	}

	GetOwningPlayer()->GetPawn()->GetWorldTimerManager().SetTimer(
		TimerHandle,
		[this]()
		{
			RemainingTime -= 0.1f;
			if (RemainingTime <= 0)
			{
				if (GetOwningPlayer()->GetPawn() && GetOwningPlayer()->GetPawn()->GetWorld())
				{
					GetOwningPlayer()->GetPawn()->GetWorldTimerManager().ClearTimer(TimerHandle);
				}
				RemainingTime = 0;
				return;
			}

			if (Txt_TimeToEnd)
			{
				//FString TimeString = FString::Printf(TEXT("로비 전환까지 남은 시간 %.1f초"), RemainingTime);
				FString TimeString = FString::Printf(TEXT("게임 종료까지 남은 시간 %.1f초"), RemainingTime);
				Txt_TimeToEnd->SetText(FText::FromString(TimeString));
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("StartTimer: Txt_TimeToEnd is null"));
			}
		},
		0.1f,
		true
	);
}
