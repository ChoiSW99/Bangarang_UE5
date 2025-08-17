#pragma once

#include "CoreMinimal.h"

#include "MemberInfo.generated.h"

/**
 * PlayerState에서 들고있는 속한 팀 내에서의 멤버 정보
 *
 * PlayerState 내에는 이미 고유한 NetId가 있음
 * PlayerState 변수는 GC에 의해 제거될 수 있도록 WeakPtr 사용
 */
USTRUCT(BlueprintType)
struct FMemberInfo
{
	GENERATED_BODY()

	FMemberInfo()
	{}
	
	FMemberInfo(int32 teamID, int32 memberID, FString memberName, bool bBot)
	: TeamID(teamID), MemberID(memberID), MemberName(memberName), bIsBot(bBot)
	{}

	// 속한 팀 ID
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MemberInfo")
	int32 TeamID {-1};
	
	// 팀 내 멤버 ID
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MemberInfo")
	int32 MemberID {-1};

	// 이 멤버의 NetID
	// JoinSession 시 설정된다.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MemberInfo")
	FUniqueNetIdRepl UniqueNetID;

	// 멤버 이름
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MemberInfo")
	FString MemberName {""};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MemberInfo")
	bool bIsBot {false};	

	bool operator==(const FMemberInfo& other) const
	{
		return TeamID == other.TeamID && MemberID == other.MemberID;
	}
};
