// Fill out your copyright notice in the Description page of Project Settings.


#include "SW/BangarangSpectatorPawn.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "Net/UnrealNetwork.h"

ABangarangSpectatorPawn::ABangarangSpectatorPawn()
{
	bReplicates = true;
	bAlwaysRelevant = true;
	PrimaryActorTick.bCanEverTick = false; // 불필요한 틱 비활성화
}

void ABangarangSpectatorPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//Cast<ABangarangPlayerController>(NewController)->ServerRPC_SwitchSpectatorTarget(0);
}

void ABangarangSpectatorPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABangarangSpectatorPawn, ViewTarget);

}
void ABangarangSpectatorPawn::OnRep_ViewTarget()
{
// 	PRINTLOG_CSW(Warning, TEXT("Client: ViewTarget replicated to %s"), *GetNameSafe(ViewTarget));
// 	if (!HasAuthority())
// 	{
// 		if (ABangarangPlayerController* PC = Cast<ABangarangPlayerController>(GetController()))
// 		{
// 			if (ViewTarget)
// 			{
// 				PC->SetViewTarget(ViewTarget);
// //				PC->SetupMinimap(ViewTarget);
// 				PRINTLOG_CSW(Warning, TEXT("OnRep_ViewTarget: SetViewTarget to %s"), *GetNameSafe(ViewTarget));
// 			}
// 			else
// 			{
// 				PC->SetViewTarget(this);
// 				PC->SetupMinimap(nullptr);
// 				PRINTLOG_CSW(Warning, TEXT("OnRep_ViewTarget: No valid ViewTarget, set to SpectatorPawn"));
// 			}
// 		}
// 	}
}