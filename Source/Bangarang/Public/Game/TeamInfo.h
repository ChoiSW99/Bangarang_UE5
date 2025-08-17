#pragma once

#include "CoreMinimal.h"
#include "FogOfWarTeamInfo.h"
#include "MemberInfo.h"

#include "TeamInfo.generated.h"

/**
 * 서버에서 관리되는 각 팀 정보 구조체
 */
USTRUCT(BlueprintType)
struct FTeamInfo
{
	GENERATED_BODY()

	// FTeamInfo()
	// {}
	//
	// FTeamInfo(int32 teamID, FString teamName, FLinearColor teamColor, int32 )

	// 팀 고유 ID
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo")
	int32 TeamID;

	// 팀 이름
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo")
	FString TeamName;

	// 팀 색상
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo")
	FLinearColor Color;

	// 멤버 배열
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo")
	TArray<FMemberInfo> MemberInfos;

	// i번 멤버의 존재 여부 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo")
	TArray<bool> bExistMember;

	// 각 팀의 FogOfWar 관련 정보 (FogOfWarPlane, RenderTarget, MaterialInstance)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeamInfo")
	FFogOfWarTeamInfo FogOfWarInfo;
	
	void AddMember(const FMemberInfo& inMemberInfo);
	void RemoveMember(FMemberInfo& inMemberInfo);
};
