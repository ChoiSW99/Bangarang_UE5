// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/EnemyPlayer.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Bangarang.h"
#include "HS/BTNodes/BlackboardKeyObject.h"
#include "HS/Enemy/EnemyAStar.h"
#include "HS/Enemy/AIPlayerController.h"
#include "MW/Components/StateComponent.h"

AEnemyPlayer::AEnemyPlayer() {
    PrimaryActorTick.bCanEverTick = false;

    bReplicates = true;

    // A* ������Ʈ �ʱ�ȭ
    AStarComp = CreateDefaultSubobject<UEnemyAStar>(TEXT("AStarComp"));
    // AI ���� �ý��� �ʱ�ȭ
    AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
    // Sight ���� ���� �ʱ�ȭ
    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

    // Sight ���� �Ÿ� ����
    SightConfig->SightRadius = 3000.0f;
    SightConfig->LoseSightRadius = 3500.0f;
    SightConfig->PeripheralVisionAngleDegrees = 45.0f;

    // �þ� �� ��� ���� �ð�
    // 0�� = ���� ���� (Default�� 0.0�� ���Ƽ� �ּ� ó���� ��)
//     SightConfig->SetMaxAge(5.0f);

    // ������ ��� (���� �����ϵ��� ���� ����)
    // ���� �� �������̽� ������� ������ ���� �߸����� ��޵�
//    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
//    SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

    // ���� ���� �ݿ�
    AIPerception->ConfigureSense(*SightConfig);
    AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    AStarComp->SetMaxNode(25);
}

void AEnemyPlayer::BeginPlay() {
    Super::BeginPlay();

    // ���������� ����
    // TargetActorsObject�� Blackboard�� �迭�� �����ϱ� ���� ��ü�̰�,
    // Blackboard�� AI Perception �� �� ���������� �۵��ϸ� �Ǵ� Ŭ���̾�Ʈ������ ���� �����̳� ���ε����� ����
    if (!HasAuthority()) return;

    // Blackboard�� ������ ���� �ʱ�ȭ
    // UBlackboardKeyObject: �迭 ������ ���� Ŀ���� UObject Ŭ����
    TargetActorsObject = NewObject<UBlackboardKeyObject>(this);

    // Sight ���� ������Ʈ �̺�Ʈ ���ε�
    if (AIPerception) {
        AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyPlayer::OnTargetPerceptionUpdated);
    }
}

void AEnemyPlayer::PossessedBy(AController* NewController) {
    Super::PossessedBy(NewController);

    if (!HasAuthority()) return;

    AAIPlayerController* AICon = Cast<AAIPlayerController>(NewController);

    if (!AICon) return;

    UBehaviorTree* btAsset = AICon->GetBTAsset();

    if (!btAsset) return;

    AICon->RunBehaviorTree(btAsset);
}

void AEnemyPlayer::GetActorEyesViewPoint(FVector& Location, FRotator& Rotation) const {
    Super::GetActorEyesViewPoint(Location, Rotation);

    Location.Z += EyeHeightOffset;
}

void AEnemyPlayer::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus) {
    // ���������� ����
    if (!HasAuthority()) return;

    if (!Actor) return;

    AAIController* aiCon = Cast<AAIController>(GetController());
    if (!aiCon) return;

    UBlackboardComponent* bb = aiCon->GetBlackboardComponent();
    if (!bb) return;

    if (Stimulus.WasSuccessfullySensed()) {
        // ���� ����: ������ ���͸� �迭�� �߰�
        PRINTLOG(Log, TEXT("Target Sensed: %s"), *Actor->GetActorNameOrLabel());
        if (!TargetActorsObject->TargetActors.Contains(Actor))
            TargetActorsObject->TargetActors.Add(Actor);
    }
    else {
        // ���� ����(�þ߿��� ���): �迭���� ����
        PRINTLOG(Log, TEXT("Target Lost: %s"), *Actor->GetActorNameOrLabel());
        TargetActorsObject->TargetActors.Remove(Actor);
    }

    // Blackboard�� �迭 ������Ʈ
    bb->SetValueAsObject(TargetActorsKey, TargetActorsObject);
}

void AEnemyPlayer::SetIdleStateByBlueprint() {
    StateComp->SetIdleState();
}

void AEnemyPlayer::SetMoveStateByBlueprint() {
    StateComp->SetMoveState();
}
