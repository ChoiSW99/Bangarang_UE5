// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/TeamInfo.h"
#include "GameFramework/PlayerState.h"
#include "BangarangPlayerState.generated.h"

/**
 * PlayerState는 Seamless Travel로 레벨 전환 시, 동일한 PlayerState를 사용하면 전환되어도 유지된다.
 */
UCLASS()
class BANGARANG_API ABangarangPlayerState : public APlayerState
{
	GENERATED_BODY()

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(ReplicatedUsing=OnRep_MyMemberInfo, VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo", meta = (AllowPrivateAccess = "true"))
	FMemberInfo MyMemberInfo;
	

	UFUNCTION()
	void OnRep_MyMemberInfo();
	
public:
	bool bIsBot {false};
	
	virtual void SeamlessTravelTo(class APlayerState* NewPlayerState) override;
	void InitTeamInfo(int32 teamID, int32 memberID);
	void ChangeTeamInfo(int32 newTeamID, int32 newMemberID);

	int32 GetTeamID() const;
	int32 GetMemberID() const;

	FMemberInfo& GetMyMemberInfo() { return MyMemberInfo; }
	FTeamInfo* GetTeamInfo() const;
	void InitializePlayerNameAndJoinTeam(const FString& playerName);
	
	//FORCEINLINE bool IsSpectating() const { return bIsSpectating; }
	//void SetIsSpectating(bool bNewSpectator) { bIsSpectating = bNewSpectator; }

protected:
	//UPROPERTY()
	//bool bIsSpectating {false};
};
