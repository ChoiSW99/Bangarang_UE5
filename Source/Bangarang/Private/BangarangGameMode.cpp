// Copyright Epic Games, Inc. All Rights Reserved.

#include "BangarangGameMode.h"
#include "BangarangPlayerController.h"
#include "BangarangCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "HS/Enemy/AIPlayerController.h"
#include "BehaviorTree/BlackboardComponent.h"

ABangarangGameMode::ABangarangGameMode()
{
	// use our custom PlayerController class
	PlayerControllerClass = ABangarangPlayerController::StaticClass();

	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownCharacter"));
	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	// set default controller to our Blueprinted controller
	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownPlayerController"));
	if(PlayerControllerBPClass.Class != NULL)
	{
		PlayerControllerClass = PlayerControllerBPClass.Class;
	}
}

void ABangarangGameMode::Test_OnEnemyAttacked(float InDamage) {
	auto enemy = Cast<AEnemyNeutral>(testTarget);

	enemy->OnAttacked(InDamage, GetWorld()->GetFirstPlayerController()->GetPawn());
}

void ABangarangGameMode::Test_EnemyFlee() {
	UBlackboardComponent* blackboard = testController->GetBlackboardComponent();

	blackboard->SetValueAsObject(FName(TEXT("TargetActor")), GetWorld()->GetFirstPlayerController()->GetPawn());
}
