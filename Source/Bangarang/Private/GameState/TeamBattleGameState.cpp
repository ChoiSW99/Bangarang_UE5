// Fill out your copyright notice in the Description page of Project Settings.

#include "GameState/TeamBattleGameState.h"
#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "EngineUtils.h"
#include "Blueprint/UserWidget.h"
#include "GameMode/TeamBattleGameMode.h"
#include "Level/MagneticField.h"
#include "Net/UnrealNetwork.h"
#include "PlayerState/BangarangPlayerState.h"
#include "UI/TeamBattleWidget.h"

ATeamBattleGameState::ATeamBattleGameState()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	if (ShrinkRadiusRatioArr.Num() == 0)
	{
		constexpr float ShrinkRatios[] = { 0.8f, 0.7f, 0.7f, 0.5f, 0.5f, 0.5f, 0.f };
		ShrinkRadiusRatioArr.Append(ShrinkRatios);
	}
}

void ATeamBattleGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATeamBattleGameState, TeamInfos);
	DOREPLIFETIME(ATeamBattleGameState, CurrentSurvivePlayerNum);
	
	DOREPLIFETIME(ATeamBattleGameState, MagneticField);
	DOREPLIFETIME(ATeamBattleGameState, CurrentPhase);
	DOREPLIFETIME(ATeamBattleGameState, bIsShrinking);
	DOREPLIFETIME(ATeamBattleGameState, WaitDuration);
	DOREPLIFETIME(ATeamBattleGameState, ShrinkDuration);
	DOREPLIFETIME(ATeamBattleGameState, RemainingWaitTime);
	DOREPLIFETIME(ATeamBattleGameState, RemainingShrinkTime);
	DOREPLIFETIME(ATeamBattleGameState, ShrinkRadiusRatio);
	
	DOREPLIFETIME(ATeamBattleGameState, AlivePlayerArr);
}

void ATeamBattleGameState::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		for (TActorIterator<AMagneticField> it(GetWorld()); it; ++it)
		{
			MagneticField = *it;
			break;
		}
		if (!MagneticField)
		{
			PRINTLOG_CSW_Level(Error, TEXT("MagneticField is null"));
			return;
		}
		BeginWait();
	}
}

void ATeamBattleGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (HasAuthority())
	{
		UpdateRemainingTime(DeltaSeconds);
	}
}

void ATeamBattleGameState::BeginDestroy()
{
	if (GetWorld() && IsValid(GetWorld()))
	{
		GetWorldTimerManager().ClearAllTimersForObject(this);
	}

	Super::BeginDestroy();
}

void ATeamBattleGameState::SetTeamInfos(TArray<FTeamInfo>& inTeamInfos)
{
	if (HasAuthority())
	{
		TeamInfos = inTeamInfos;
		OnRep_TeamInfos();
	}
}

void ATeamBattleGameState::OnRep_TeamInfos()
{
	PRINTLOG_CSW(Warning, TEXT("OnRep_TeamInfos called"));
	ShowTeamInfos();

	if (ABangarangPlayerController* PC = GetWorld()->GetFirstPlayerController<ABangarangPlayerController>())
	{
		PC->TryInitializeAllHPBars(); // 필요한가?
	}
}

void ATeamBattleGameState::OnRep_CurrentSurvivePlayerNum()
{
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		if (ABangarangPlayerController* PC = Cast<ABangarangPlayerController>(*Iterator))
		{
			if (PC->IsLocalController())
			{
				if (UTeamBattleWidget* TeamBattleWidget = Cast<UTeamBattleWidget>(PC->CurrentMainWidget))
				{
					TeamBattleWidget->UpdateTxtPlayerNum(CurrentSurvivePlayerNum, MaxTeamNum * MaxMemberNum);
				}
				else
				{
					PRINTLOG_CSW(Error, TEXT("OnRep_CurrentSurvivePlayerNum: CurrentMainWidget is not UTeamBattleWidget for PC %s"), *PC->GetName());
				}
			}
		}
	}
}

void ATeamBattleGameState::MultiRPC_UpdateCurrentSurvivePlayerNumUI_Implementation()
{
}

void ATeamBattleGameState::CheckVictoryCondition()
{
	if (!HasAuthority()) return; // 서버에서만 확인하기

	int aliveTeamCnt = 0;
	int winnerTeamID = -1;

	for (const FTeamInfo& teamInfo : TeamInfos)
	{
		bool hasAliveMember = false;
		for (bool bExist : teamInfo.bExistMember)
		{
			if (bExist)
			{
				hasAliveMember = true;
				break;
			}
		}
		if (hasAliveMember)
		{
			aliveTeamCnt++;
			winnerTeamID = teamInfo.TeamID;
		}
	}

	PRINTLOG_CSW(Warning, TEXT("CheckVictoryCondition: Alive Team Count = %d"), aliveTeamCnt);
	// 생존 팀이 하나뿐이면 승리 선언
	if (aliveTeamCnt == 1 && winnerTeamID != -1)
	{
		PRINTLOG_CSW(Warning, TEXT("Victory! Team %d is the winner!"), winnerTeamID);
		MultiRPC_NotifyVictory(TeamInfos[winnerTeamID]);

		// 게임 종료 처리
		ATeamBattleGameMode* gameMode = GetWorld()->GetAuthGameMode<ATeamBattleGameMode>();
		if (gameMode)
		{
			GetWorldTimerManager().SetTimer(timerHandle, [winnerTeamID, gameMode, this]()
			{
				GetWorldTimerManager().ClearTimer(timerHandle);
				gameMode->EndGame();
			}, DelayTimeAfterGameEnd, false);
		}
		else
		{
			PRINTLOG_CSW(Error, TEXT("CheckVictoryCondition: GameMode is null"));
		}
	}
}

void ATeamBattleGameState::MultiRPC_NotifyVictory_Implementation(const FTeamInfo& winnerTeamInfo)
{
	int32 winnerTeamID = winnerTeamInfo.TeamID;
	PRINTLOG_CSW(Warning, TEXT("MultiRPC_NotifyVictory: Team %d wins!"), winnerTeamID);
	
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		if (ABangarangPlayerController* PC = Cast<ABangarangPlayerController>(*Iterator))
		{
			if (PC->IsLocalController()) // UI에 띄우기
			{
				if (UTeamBattleWidget* teamBattleWidget = Cast<UTeamBattleWidget>(PC->CurrentMainWidget))
				{
					teamBattleWidget->ShowVictoryMessage(winnerTeamInfo);
					teamBattleWidget->StartTimer(DelayTimeAfterGameEnd);
				}
				else
				{
					PRINTLOG_CSW(Error, TEXT("MultiRPC_NotifyVictory: CurrentMainWidget is not UTeamBattleWidget for PC %s"), *PC->GetName());
				}
			}
		}
	}
}

void ATeamBattleGameState::HandlePlayerDeath(ABangarangPlayerState* deadBangarangPS)
{
	// 서버에서 처리된다
	if (!HasAuthority() || !deadBangarangPS) return;

	FString& memberName = deadBangarangPS->GetMyMemberInfo().MemberName;
	FMemberInfo& memberInfo = deadBangarangPS->GetMyMemberInfo();
	int32 teamID = memberInfo.TeamID;
	int32 memberID = memberInfo.MemberID;

	bool bIsBot = deadBangarangPS->bIsBot;
	
	if (teamID < 0 || memberID < 0 )
	{
		PRINTLOG_CSW(Error, TEXT("Invalid.. TeamID=%d or MemberID=%d for %s"), teamID, memberID, *memberName);
		return;
	}

	// TeamInfos 팀정보에 반영한다.
	for (FTeamInfo& teamInfo : TeamInfos)
	{
		if (teamInfo.TeamID == teamID)
		{
			if (teamInfo.bExistMember.IsValidIndex(memberID) && teamInfo.bExistMember[memberID])
			{
				teamInfo.RemoveMember(memberInfo);
			}
			break;
		}
	}
	// CurrentSurvivePlayerNum = FMath::Max(0, CurrentSurvivePlayerNum - 1); // Replicated 변수
	// PRINTLOG_CSW(Warning, TEXT("Player %s from Team %d died! CurrentSurvivePlayerNum: %d"), *memberName, teamID, CurrentSurvivePlayerNum);
	// OnRep_CurrentSurvivePlayerNum(); // 서버(리슨 서버)의 UI 갱신
	
	if (AMW_Character* deadCharacter = Cast<AMW_Character>(deadBangarangPS->GetPawn()))
	{
		AlivePlayerArr.Remove(deadCharacter);
	}
	
	// 생존자 수 감소
	CurrentSurvivePlayerNum = FMath::Max(0, CurrentSurvivePlayerNum - 1);
	PRINTLOG_CSW(Warning, TEXT("Player %s from Team %d died! CurrentSurvivePlayerNum: %d"), *memberName, teamID, CurrentSurvivePlayerNum);

	// 서버 UI 갱신
	OnRep_CurrentSurvivePlayerNum();

	MultiRPC_NotifyDeath(memberName, teamID);

	// 승리 조건 확인하기
	CheckVictoryCondition();
}

void ATeamBattleGameState::MultiRPC_NotifyDeath_Implementation(const FString& memberName, int32 teamID)
{
	PRINTLOG_CSW(Warning, TEXT("Player %s from Team %d DIED !!!"), *memberName, teamID);
	
	// TODO : 사망로그 만들거면, UI 위젯에 사망 메시지 표시 (ex. 팀(teamID)의 (memberName) 사망)
}

void ATeamBattleGameState::AddToAlivePlayerArr(TObjectPtr<AMW_Character> inPlayer)
{
	// 서버에서 처리
	if (HasAuthority() && inPlayer && !AlivePlayerArr.Contains(inPlayer))
	{
		AlivePlayerArr.Add(inPlayer);
		++CurrentSurvivePlayerNum;
		OnRep_CurrentSurvivePlayerNum();
	}
}

void ATeamBattleGameState::InitTeamSettings(int32 inMaxTeamNum, int32 inMaxMemberNum)
{
	if (HasAuthority())
	{
		PRINTLOG_CSW(Warning, TEXT("InitTeamSettings"));
		MaxTeamNum = inMaxTeamNum;
		MaxMemberNum = inMaxMemberNum;
		CurrentSurvivePlayerNum = 0;
		OnRep_CurrentSurvivePlayerNum();
	}
}

void ATeamBattleGameState::ShowTeamInfos()
{
	PRINTLOG_CSW(Log, TEXT("=========== ShowTeamInfos =========="));
	for (const auto& teamInfo : TeamInfos)
	{
		PRINTLOG_CSW(Warning, TEXT("TeamId:%d"), teamInfo.TeamID);
		for (int i = 0; i < MaxMemberNum; ++i)
		{
			const auto& memberInfo = teamInfo.MemberInfos[i];
			PRINTLOG_CSW(Warning, TEXT("	MemberId:%d & bExist=:%d, MemberName:%s"), memberInfo.MemberID, teamInfo.bExistMember[i], *memberInfo.MemberName);
		}
	}
	PRINTLOG_CSW(Log, TEXT("=================================="));
}

void ATeamBattleGameState::UpdateRemainingTime(float DeltaSeconds)
{
	if (!HasAuthority()) return; // 서버에서만 처리

	if (!MagneticField)
	{
		PRINTLOG_CSW_Level(Error, TEXT("MagneticField is null"));
		return;
	}
	
	if (bIsShrinking)
	{
		RemainingShrinkTime -= DeltaSeconds;
		if (RemainingShrinkTime <= 0)
		{
			BeginWait();
		}
	}
	else
	{
		RemainingWaitTime -= DeltaSeconds;
		if (RemainingWaitTime <= 0)
		{
			BeginShrink();
		}
	}
}

void ATeamBattleGameState::BeginWait()
{
	if (!HasAuthority()) return;
	PRINTLOG_CSW_Level(Warning, TEXT("MagneticField - BeginWait"));
	bIsShrinking = false;

	RemainingWaitTime = WaitDuration;
	++CurrentPhase;

	float CurrentRadius = MagneticField->GetCurrentRadius();
	
	int32 PhaseIndex = FMath::Clamp(CurrentPhase - 1, 0, ShrinkRadiusRatioArr.Num() - 1);
	float TargetRadius = CurrentRadius * ShrinkRadiusRatioArr[PhaseIndex];
	
	//float TargetRadius = CurrentRadius * ShrinkRadiusRatio; // 0.9 * phase // 0.8 0.7 0.5 0.4 0.3 0
	float MaxMoveDistance = (CurrentRadius - TargetRadius) * 0.9f;
	float Angle = FMath::FRandRange(0.f, 2.f * PI);
	float Distance = FMath::Sqrt(FMath::FRandRange(0.f, 1.f)) * MaxMoveDistance;
	FVector Offset = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.f) * Distance;
	FVector TargetCenter = MagneticField->GetCurrentCenter() + Offset;
	if (bDrawDebug)
	{
		//DrawDebugPoint(GetWorld(), TargetCenter, 10.f, FColor::Red, true, -1, 10); // 점 찍기
	}
	MagneticField->UpdateTarget(TargetRadius, TargetCenter);
}

void ATeamBattleGameState::BeginShrink()
{
	if (!HasAuthority()) return;
	PRINTLOG_CSW_Level(Warning, TEXT("MagneticField - BeginShrink"));

	bIsShrinking = true;
	RemainingShrinkTime = ShrinkDuration;
	MagneticField->StartShrink(ShrinkDuration);
}

FORCEINLINE FVector ATeamBattleGameState::GetMagneticFieldCurrentCenter() const { return MagneticField ? MagneticField->GetCurrentCenter() : FVector::ZeroVector; }
FORCEINLINE float ATeamBattleGameState::GetMagneticFieldCurrentRadius() const { return MagneticField ? MagneticField->GetCurrentRadius() : 0.f; }
FORCEINLINE float ATeamBattleGameState::GetRemainingWaitTime() const { return RemainingWaitTime; }
FORCEINLINE float ATeamBattleGameState::GetRemainingShrinkTime() const { return RemainingShrinkTime; }
FORCEINLINE bool ATeamBattleGameState::IsShrinking() const { return bIsShrinking; }
FORCEINLINE float ATeamBattleGameState::GetWaitDuration() const { return WaitDuration; }
FORCEINLINE float ATeamBattleGameState::GetShrinkDuration() const { return ShrinkDuration; }
