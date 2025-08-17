// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BasePlayerController.h"
#include "Templates/SubclassOf.h"
#include "GameFramework/PlayerController.h"
#include "MW/MW_Character.h"
#include "BangarangPlayerController.generated.h"

class UTeamBattleWidget;
enum class EMainUIType : uint8;
/** Forward declaration to improve compiling times */
class UNiagaraSystem;
class UInputMappingContext;
class UInputAction;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS()
class ABangarangPlayerController : public ABasePlayerController
{
	GENERATED_BODY()

public:
	ABangarangPlayerController();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginDestroy() override;
	void ClearAllTimers();

	/** Time Threshold to know if it was a short press */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	float ShortPressThreshold;

	/** FX Class that we will spawn when clicking */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UNiagaraSystem* FXCursor;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;
	
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* SetDestinationClickAction;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* SetDestinationTouchAction;
	FTimerHandle HpInitHandle;
	float HpInitElapsedTime;

	void TryInitializeAllHPBars();

	UFUNCTION(Client, Reliable)
	void ClientRPC_SpectateTargetPlayer(AMW_Character* targetPlayer);
	UFUNCTION(Client, Reliable)
	void ClientRPC_ShowSpectateUI(bool bShow);

	UFUNCTION()
	void SwitchToNextSpectatorTarget();
	UFUNCTION()
	void SwitchToPreviousSpectatorTarget();
	
	UFUNCTION(Server, Reliable)
	void ServerRPC_SwitchSpectatorTarget_(AMW_Character* targetPlayer);
	UFUNCTION()
	void SwitchToFreeSpectator();

	UFUNCTION(Server, Reliable)
	void ServerRPC_SwitchSpectatorTarget(int direction);

	UPROPERTY(Replicated)
	AMW_Character* CurrentSpectateTarget;

protected:
	/** True if the controlled character should navigate to the mouse cursor. */
	uint32 bMoveToMouseCursor : 1;

	virtual void SetupInputComponent() override;

	bool InitializeHPBar(AMW_Character* InCharacter);
	// To add mapping context
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Input handlers for SetDestination action. */
	void OnInputStarted();
	void OnSetDestinationTriggered();
	void OnSetDestinationReleased();
	void OnTouchTriggered();
	void OnTouchReleased();

public:
	virtual void PostSeamlessTravel() override; // Engine
	virtual void ShowCurrentMainWidget() override; // UI
	
public:
	void RequestChangeTeam(int32 teamID);  // 팀 변경
	void SetupMinimap(AMW_Character* mwCharacter);

private:
	UFUNCTION(Server, Reliable)
	void ServerRPC_ChangeTeam(int32 teamID);
	
private:
	FVector CachedDestination;

	bool bIsTouch; // Is it a touch device
	float FollowTime; // For how long it has been pressed

protected:
	UFUNCTION(Client, Reliable)
	void ClientRPC_ShowWidget();

	virtual void OnWidgetCreated() override;

};



