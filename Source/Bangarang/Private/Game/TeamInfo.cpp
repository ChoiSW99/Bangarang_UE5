#include "Game/TeamInfo.h"

void FTeamInfo::AddMember(const FMemberInfo& inMemberInfo)
{
	MemberInfos[inMemberInfo.MemberID] = inMemberInfo;
	bExistMember[inMemberInfo.MemberID] = true;
}

void FTeamInfo::RemoveMember(FMemberInfo& inMemberInfo)
{
	UE_LOG(LogTemp, Warning, TEXT("RemoveMember - Begin"));
	for (FMemberInfo& memberInfo : MemberInfos)
	{
		if (memberInfo != inMemberInfo) continue;
		
		if (bExistMember.IsValidIndex(memberInfo.MemberID))
		{
			bExistMember[memberInfo.MemberID] = false;
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("RemoveMember - Invalid Member.. %d"), memberInfo.MemberID);
		}

		memberInfo = FMemberInfo();
		UE_LOG(LogTemp, Warning, TEXT("RemoveMember - End"));

		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("RemoveMember - End"));
}
