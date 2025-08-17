// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/TeamInfo.h"
#include "GameFramework/GameState.h"
#include "TeamBattleGameState.generated.h"

class ABangarangPlayerState;
class AMW_Character;
class AMagneticField;

UCLASS()
class BANGARANG_API ATeamBattleGameState : public AGameState
{
	GENERATED_BODY()
	
public:
	ATeamBattleGameState();
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginDestroy() override;

public:
	void ShowTeamInfos();
	void SetTeamInfos(TArray<FTeamInfo>& inTeamInfos);
	void InitTeamSettings(int32 inMaxTeamNum, int32 inMaxMemberNum);
	FORCEINLINE TArray<FTeamInfo>& GetTeamInfos() { return TeamInfos; }
	
protected:
	UPROPERTY(ReplicatedUsing = OnRep_TeamInfos, VisibleAnywhere, BlueprintReadOnly, Category = "TeamBattleGameState")
	TArray<FTeamInfo> TeamInfos;
	FTimerHandle MagneticFieldInitTimerHandle;
	FTimerHandle HPBarInitTimerHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattleGameState")
	bool bDrawDebug {false};

	UFUNCTION()
	void OnRep_TeamInfos();

	// 전체 팀 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 MaxTeamNum = 4;

	// 팀 당 최대 멤버 수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 MaxMemberNum = 2;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentSurvivePlayerNum, VisibleAnywhere, BlueprintReadOnly, Category = "TeamBattle")
	int32 CurrentSurvivePlayerNum {MaxTeamNum * MaxMemberNum};

	UFUNCTION()
	void OnRep_CurrentSurvivePlayerNum();

	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_UpdateCurrentSurvivePlayerNumUI();

	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_NotifyDeath(const FString& memberName, int32 teamID);
	
public:
	// 관전자 관련 (죽으면 관전자가 됨)
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Team Battle")
	TArray<TObjectPtr<AMW_Character>> AlivePlayerArr;

	UFUNCTION(NetMulticast, Reliable)
	void MultiRPC_NotifyVictory(const FTeamInfo& winnerTeamInfo);
	void CheckVictoryCondition();
	UFUNCTION()
	void HandlePlayerDeath(ABangarangPlayerState* deadBangarangPS);
	void AddToAlivePlayerArr(TObjectPtr<AMW_Character> inPlayer);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Team Battle")
	float DelayTimeAfterGameEnd { 8.f};
	FTimerHandle timerHandle;
protected:
	
	// 자기장 관련
	UPROPERTY(Replicated, VisibleAnywhere, Category = "MagneticField")
	TObjectPtr<AMagneticField> MagneticField;

	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField")
	int32 CurrentPhase = 0;

	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField")
	bool bIsShrinking = false;

	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField")
	float WaitDuration = 60.f;

	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField")
	float ShrinkDuration = 20.f;

	UPROPERTY(Replicated, VisibleAnywhere, Category = "MagneticField")
	float RemainingWaitTime = WaitDuration;

	UPROPERTY(Replicated, VisibleAnywhere, Category = "MagneticField")
	float RemainingShrinkTime = 0.f;

	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField")
	float ShrinkRadiusRatio = 0.9f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MagneticField")
	TArray<float> ShrinkRadiusRatioArr;

private:
	void UpdateRemainingTime(float DeltaSeconds); // Tick에서 호출됨
	void BeginShrink();

	void BeginWait();

public:
	// Getters
	FORCEINLINE FVector GetMagneticFieldCurrentCenter() const;
	FORCEINLINE float GetMagneticFieldCurrentRadius() const;
	FORCEINLINE float GetRemainingWaitTime() const;
	FORCEINLINE float GetRemainingShrinkTime() const;
	FORCEINLINE bool IsShrinking() const;
	FORCEINLINE float GetWaitDuration() const;
	FORCEINLINE float GetShrinkDuration() const;

	FORCEINLINE int32 GetCurrentSurvivePlayerNum() const { return CurrentSurvivePlayerNum;};
	FORCEINLINE int32 GetMaxPlayerNum() const { return MaxTeamNum*MaxMemberNum; };
};