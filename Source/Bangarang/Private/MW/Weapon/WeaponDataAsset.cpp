// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/WeaponDataAsset.h"

void FSkillCoolDown::EnterSkillCoolDown()
{
	if (bCoolTimeLeft) return;
	else
	{
		bCoolTimeLeft = true;
		LeftTime = CoolTime;
	}
}

void FSkillCoolDown::CheckSkillCoolTime(float DeltaTime)
{
	if(!bCoolTimeLeft) return;
	// 스킬 쿨타임이라면
	else
	{
		// 잔여 시간을 DeltaTime 만큼 감소시킴
		LeftTime -= DeltaTime;

		// 스킬 쿨타임이 끝났다면
		if (LeftTime <= 0.f)
		{
			UE_LOG(LogTemp, Error, TEXT("Cool End"));
			// 스킬 사용 가능하도록 한다.
			LeftTime = 0.f;
			bCoolTimeLeft = false;

		}
	}
}
