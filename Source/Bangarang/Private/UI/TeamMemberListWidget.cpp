// TeamMemberListWidget.cpp
#include "UI/TeamMemberListWidget.h"
#include "Bangarang.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "PlayerController/WaitingRoomPlayerController.h"
#include "Utils/StringUtils.h"

void UTeamMemberListWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (Btn_Member1) Btn_Member1->OnClicked.AddDynamic(this, &UTeamMemberListWidget::OnBtn_Member1Clicked);
    if (Btn_Member2) Btn_Member2->OnClicked.AddDynamic(this, &UTeamMemberListWidget::OnBtn_Member2Clicked);

    auto pc = GetOwningPlayer();
    if (pc && pc->HasAuthority())
    {
        if (Btn_Bot1)
        {
            Btn_Bot1->SetVisibility(ESlateVisibility::Visible);
            Btn_Bot1->OnClicked.AddDynamic(this, &UTeamMemberListWidget::OnBtn_Bot1Clicked);
        }
        if (Txt_Bot1) Txt_Bot1->SetVisibility(ESlateVisibility::Visible);

        if (Btn_Bot2)
        {
            Btn_Bot2->SetVisibility(ESlateVisibility::Visible);
            Btn_Bot2->OnClicked.AddDynamic(this, &UTeamMemberListWidget::OnBtn_Bot2Clicked);
        }
        if (Txt_Bot2) Txt_Bot2->SetVisibility(ESlateVisibility::Visible);
    }
    else
    {
        if (Btn_Bot1) Btn_Bot1->SetVisibility(ESlateVisibility::Hidden);
        if (Txt_Bot1) Txt_Bot1->SetVisibility(ESlateVisibility::Hidden);

        if (Btn_Bot2) Btn_Bot2->SetVisibility(ESlateVisibility::Hidden);
        if (Txt_Bot2) Txt_Bot2->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UTeamMemberListWidget::OnBtn_Member1Clicked()
{
    PRINTLOG_CSW(Warning, TEXT("%d팀 - 1번 멤버 클릭"), TeamInfo.TeamID);
    TryChangeTeam(TeamInfo.TeamID, 0);
}

void UTeamMemberListWidget::OnBtn_Member2Clicked()
{
    PRINTLOG_CSW(Warning, TEXT("%d팀 - 2번 멤버 클릭"), TeamInfo.TeamID);
    TryChangeTeam(TeamInfo.TeamID, 1);
}

void UTeamMemberListWidget::OnBtn_Bot1Clicked()
{
    PRINTLOG_CSW(Warning, TEXT("%d팀 - 1번 봇 버튼 클릭"), TeamInfo.TeamID);
    if (TeamInfo.bExistMember.IsValidIndex(0) && TeamInfo.bExistMember[0] && TeamInfo.MemberInfos[0].bIsBot)
    {
        TryRemoveBot(TeamInfo.TeamID, 0);
    }
    else
    {
        TryAddBot(TeamInfo.TeamID, 0);
    }
}

void UTeamMemberListWidget::OnBtn_Bot2Clicked()
{
    PRINTLOG_CSW(Warning, TEXT("%d팀 - 2번 봇 버튼 클릭"), TeamInfo.TeamID);
    if (TeamInfo.bExistMember.IsValidIndex(1) && TeamInfo.bExistMember[1] && TeamInfo.MemberInfos[1].bIsBot)
    {
        TryRemoveBot(TeamInfo.TeamID, 1);
    }
    else
    {
        TryAddBot(TeamInfo.TeamID, 1);
    }
}

void UTeamMemberListWidget::UpdateTeamInfo(const FTeamInfo& teamInfo)
{
    PRINTLOG_CSW(Warning, TEXT("UpdateTeamInfo: TeamName=%s"), *teamInfo.TeamName);
    TeamInfo = teamInfo;

    Txt_TeamNumber->SetText(FText::FromString(teamInfo.TeamName));

    // 멤버 1
    if (teamInfo.MemberInfos.IsValidIndex(0) && teamInfo.bExistMember.IsValidIndex(0))
    {
        PRINTLOG_CSW(Warning, TEXT("MemberName[0]: %s, IsBot=%d"), *teamInfo.MemberInfos[0].MemberName, teamInfo.MemberInfos[0].bIsBot);
        Txt_Member1->SetText(FText::FromString(teamInfo.MemberInfos[0].MemberName));

        bool bExistMember = teamInfo.bExistMember[0];
        Btn_Member1->SetIsEnabled(!bExistMember);

        if (Txt_Bot1)
        {
            if (bExistMember)
            {
                Txt_Bot1->SetText(teamInfo.MemberInfos[0].bIsBot ? FText::FromString(TEXT("봇 제거")) : FText::FromString(TEXT("")));
            }
            else
            {
                Txt_Bot1->SetText(FText::FromString(TEXT("봇 생성")));
            }
        }
    }

    // 멤버 2
    if (teamInfo.MemberInfos.IsValidIndex(1) && teamInfo.bExistMember.IsValidIndex(1))
    {
        PRINTLOG_CSW(Warning, TEXT("MemberName[1]: %s, IsBot=%d"), *teamInfo.MemberInfos[1].MemberName, teamInfo.MemberInfos[1].bIsBot);
        Txt_Member2->SetText(FText::FromString(teamInfo.MemberInfos[1].MemberName));

        bool bExistMember = teamInfo.bExistMember[1];
        Btn_Member2->SetIsEnabled(!bExistMember);

        if (Txt_Bot2)
        {
            if (bExistMember)
            {
                Txt_Bot2->SetText(teamInfo.MemberInfos[1].bIsBot ? FText::FromString(TEXT("봇 제거")) : FText::FromString(TEXT("")));
            }
            else
            {
                Txt_Bot2->SetText(FText::FromString(TEXT("봇 생성")));
            }
        }
    }
}

void UTeamMemberListWidget::TryChangeTeam(int32 teamId, int32 memberID)
{
    PRINTLOG_CSW(Warning, TEXT("TryChangeTeam - Begin - TeamID: %d, MemberNumber: %d"), teamId, memberID);

    if (!TeamInfo.MemberInfos.IsValidIndex(memberID) || !TeamInfo.bExistMember.IsValidIndex(memberID))
    {
        PRINTLOG_CSW(Error, TEXT("TryChangeTeam - Invalid member index"));
        return;
    }

    if (TeamInfo.bExistMember[memberID])
    {
        PRINTLOG_CSW(Error, TEXT("TryChangeTeam - Member Exists"));
        return;
    }

    if (auto waitingRoomPC = Cast<AWaitingRoomPlayerController>(GetOwningPlayer()))
    {
        waitingRoomPC->ServerRPC_ChangeTeam(teamId, memberID);
    }
}

void UTeamMemberListWidget::TryAddBot(int32 teamId, int32 memberID)
{
    PRINTLOG_CSW(Warning, TEXT("TryAddBot - Begin: TeamID=%d, MemberID=%d"), teamId, memberID);

    if (!TeamInfo.MemberInfos.IsValidIndex(memberID) || !TeamInfo.bExistMember.IsValidIndex(memberID))
    {
        PRINTLOG_CSW(Error, TEXT("TryAddBot - Invalid member index"));
        return;
    }

    if (TeamInfo.bExistMember[memberID])
    {
        PRINTLOG_CSW(Error, TEXT("TryAddBot - Member Exists"));
        return;
    }

    if (auto waitingRoomPC = Cast<AWaitingRoomPlayerController>(GetOwningPlayer()))
    {
        if (waitingRoomPC->HasAuthority())
        {
            waitingRoomPC->AddBot(teamId, memberID);
        }
    }

    PRINTLOG_CSW(Warning, TEXT("TryAddBot - End"));
}

void UTeamMemberListWidget::TryRemoveBot(int32 teamId, int32 memberID)
{
    PRINTLOG_CSW(Warning, TEXT("TryRemoveBot - Begin: TeamID=%d, MemberID=%d"), teamId, memberID);

    if (!TeamInfo.MemberInfos.IsValidIndex(memberID) || !TeamInfo.bExistMember.IsValidIndex(memberID))
    {
        PRINTLOG_CSW(Error, TEXT("TryRemoveBot - Invalid member index"));
        return;
    }

    if (!TeamInfo.bExistMember[memberID] || !TeamInfo.MemberInfos[memberID].bIsBot)
    {
        PRINTLOG_CSW(Error, TEXT("TryRemoveBot: No bot at TeamID=%d, MemberID=%d"), teamId, memberID);
        return;
    }

    if (auto waitingRoomPC = Cast<AWaitingRoomPlayerController>(GetOwningPlayer()))
    {
        if (waitingRoomPC->HasAuthority())
        {
            waitingRoomPC->RemoveBot(teamId, memberID);
        }
    }

    PRINTLOG_CSW(Warning, TEXT("TryRemoveBot - End"));
}