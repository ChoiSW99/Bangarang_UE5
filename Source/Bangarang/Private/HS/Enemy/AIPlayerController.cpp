// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/AIPlayerController.h"
#include "BangarangGameMode.h"

void AAIPlayerController::BeginPlay() {
    Super::BeginPlay();

    APawn* me = GetPawn();

    if (!me) return;

    if (me->IsPlayerControlled()) return;

    ABangarangGameMode* gamemode = Cast<ABangarangGameMode>(GetWorld()->GetAuthGameMode());

    if (gamemode && !gamemode->testController) gamemode->testController = this;

    /*
    // AI Controller는 서버에서만 실행되어야 함
    if (HasAuthority())
        RunBehaviorTree(BehaviourTree);
    */
}

