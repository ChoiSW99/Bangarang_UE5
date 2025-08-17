// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SpectatorPawn.h"
#include "BangarangSpectatorPawn.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API ABangarangSpectatorPawn : public ASpectatorPawn
{
	GENERATED_BODY()

	ABangarangSpectatorPawn();
	virtual void PossessedBy(AController* NewController) override;

public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	UFUNCTION()
	void OnRep_ViewTarget();
	UPROPERTY(ReplicatedUsing = OnRep_ViewTarget) 
	class AActor* ViewTarget;

	// 화면 Post Process
};
