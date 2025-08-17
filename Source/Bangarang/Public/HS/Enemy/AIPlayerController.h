// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "AIPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API AAIPlayerController : public AAIController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

public:
	FORCEINLINE class UBehaviorTree* GetBTAsset() { return BehaviourTree; }

private:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
    class UBehaviorTree* BehaviourTree;
};
