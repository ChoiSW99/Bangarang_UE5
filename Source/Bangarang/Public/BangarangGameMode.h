// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BangarangGameMode.generated.h"

UCLASS(minimalapi)
class ABangarangGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABangarangGameMode();

public:	// Debug
	UPROPERTY(EditInstanceOnly, Category = "Debug")
	AActor* testTarget;
	UPROPERTY(EditInstanceOnly, Category = "Debug")
	class AAIPlayerController* testController;

	UFUNCTION(Exec)
	void Test_OnEnemyAttacked(float InDamage);
	UFUNCTION(Exec)
	void Test_EnemyFlee();
};

