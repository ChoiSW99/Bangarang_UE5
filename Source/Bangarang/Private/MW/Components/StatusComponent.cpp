// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Components/StatusComponent.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/ProgressBar.h"
#include "Components/WidgetComponent.h"
#include "GameMode/TeamBattleGameMode.h"
#include "MW/MW_Character.h"
#include "MW/Components/MontageComponent.h"
#include "Net/UnrealNetwork.h"
#include "PlayerState/BangarangPlayerState.h"
#include "UI/OverheadHPWidget.h"
#include "UI/TeamBattleWidget.h"
#include "MW/Components/EquipComponent.h"

// Sets default values for this component's properties
UStatusComponent::UStatusComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicatedByDefault(true);
	// ...
}


// Called when the game starts
void UStatusComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
	Health = MaxHealth;
}


// Called every frame
void UStatusComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UStatusComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UStatusComponent, Health);
	DOREPLIFETIME(UStatusComponent, bDead);
}

void UStatusComponent::UpdateUI()
{
    if (!OwnerCharacter)
    {
    	OwnerCharacter = Cast<AMW_Character>(GetOwner());
    	if (!OwnerCharacter)
    	{
	        PRINTLOG_CSW(Error, TEXT("UpdateUI: Invalid character"));
	        return;
    	}
    }

    PRINTLOG_CSW(Warning, TEXT("UpdateUI called on %s, IsLocallyControlled: %d"),
           GetOwner()->HasAuthority() ? TEXT("Server") : TEXT("Client"),
           OwnerCharacter->IsLocallyControlled());

    // 머리 위 HP 바 업데이트
    if (OwnerCharacter->HPBarWidgetComp && OwnerCharacter->HPBarWidgetComp->GetUserWidgetObject())
    {
        if (auto overheadHPWidget = Cast<UOverheadHPWidget>(OwnerCharacter->HPBarWidgetComp->GetUserWidgetObject()))
        {
            PRINTLOG_CSW(Warning, TEXT("Updating OverheadHPWidget: Health=%.2f, MaxHealth=%.2f"), Health, MaxHealth);
            overheadHPWidget->UpdateHP(Health, MaxHealth);
        }
        else
        {
            PRINTLOG_CSW(Warning, TEXT("UpdateUI: Failed to cast to OverheadHPWidget"));
        }
    }
    else
    {
        PRINTLOG_CSW(Warning, TEXT("UpdateUI: HPBarWidgetComp or UserWidgetObject is null"));
    }

    // 로컬 컨트롤러의 메인 UI 업데이트
    if (OwnerCharacter->IsLocallyControlled())
    {
        auto bangarangPC = OwnerCharacter->GetController<ABangarangPlayerController>();
        if (bangarangPC)
        {
            if (bangarangPC->CurrentMainWidget)
            {
                auto teamBattleWidget = Cast<UTeamBattleWidget>(bangarangPC->CurrentMainWidget);
                if (teamBattleWidget && teamBattleWidget->HPBar)
                {
                    float percent = FMath::Clamp(Health / MaxHealth, 0.f, 1.f);
                    PRINTLOG_CSW(Warning, TEXT("Updating TeamBattleWidget HPBar: Percent=%.2f"), percent);
                    teamBattleWidget->HPBar->SetPercent(percent);
                }
                else
                { PRINTLOG_CSW(Warning, TEXT("UpdateUI: Failed to cast to TeamBattleWidget or HPBar is null")); }
            }
            else { PRINTLOG_CSW(Warning, TEXT("UpdateUI: CurrentMainWidget is null")); }
        }
        else { PRINTLOG_CSW(Warning, TEXT("UpdateUI: Failed to cast to ABangarangPlayerController")); }
    }
}

void UStatusComponent::OnRep_Health() // 클라에서 호출된다.
{
	PRINTLOG_CSW(Warning, TEXT("OnRep_Health called , Health: %.2f"), Health);

	UpdateUI();
}

void UStatusComponent::Damage(float amount)
{
	if (!GetOwner()->HasAuthority()) return; // 서버에서만 처리

	Health -= amount;
	Health = FMath::Clamp(Health, 0.f, MaxHealth);
	PRINTLOG_CSW(Warning, TEXT("Damage applied: Health=%.2f, MaxHealth=%.2f"), Health, MaxHealth);

	if (!OwnerCharacter)
	{
		OwnerCharacter = Cast<AMW_Character>(GetOwner());
		if (!OwnerCharacter)
		{
			PRINTLOG_CSW(Error, TEXT("Damage: Invalid character"));
			return;
		}
	}

	UpdateUI();

	if (!bDead && Health <= 0.f)
	{
		auto bangarangPS = OwnerCharacter->GetPlayerState<ABangarangPlayerState>();
		if (bangarangPS)
		{
			PRINTLOG_CSW(Warning, TEXT("Broadcasting OnDieDelegate for %s PS=%s, IsBound=%d"), *OwnerCharacter->GetName(), *bangarangPS->GetName(), OwnerCharacter->OnDieDelegate.IsBound());
			
			if (OwnerCharacter->EquipComp->GetIsEquip())
			{
				OwnerCharacter->EquipComp->ServerRPC_UnEquip();

			}

			OwnerCharacter->OnDieDelegate.Broadcast(bangarangPS);

			OwnerCharacter->DisableInput(bangarangPS->GetPlayerController());
			
			if (UEnhancedInputComponent* InputComp = Cast<UEnhancedInputComponent>(OwnerCharacter->InputComponent))
			{
				InputComp->ClearActionBindings();
				PRINTLOG(Warning, TEXT("Enhanced Input bindings cleared for %s"), *OwnerCharacter->GetName());
			}
			
			MultiRPC_HandleDeath(bangarangPS);

			// 관전자로 전환하기
			if (ATeamBattleGameMode* teambattleGM = GetWorld()->GetAuthGameMode<ATeamBattleGameMode>())
			{
				teambattleGM->SwitchToSpectatorWithDelay( OwnerCharacter->GetController<ABangarangPlayerController>(), 2.f);
			}
		}
		else
		{
			PRINTLOG_CSW(Error, TEXT("PlayerState is null for %s"), *OwnerCharacter->GetName());
		}
		bDead = true;
	}
}

void UStatusComponent::MultiRPC_HandleDeath_Implementation(ABangarangPlayerState* bangarangPS)
{
	OwnerCharacter->MontageComp->PlayDieMontage();
}

void UStatusComponent::HealSelf(float healAmount) {
	Health += healAmount;

	if (Health > MaxHealth) Health = MaxHealth;

	UpdateUI();
}
