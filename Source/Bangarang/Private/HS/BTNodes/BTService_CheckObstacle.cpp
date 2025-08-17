// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTService_CheckObstacle.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_CheckObstacle::UBTService_CheckObstacle() {
    // OnBecomeRelevant() 비활성화
    // (BeginPlay나 ExecuteTask에 해당)
    bNotifyBecomeRelevant = false;
    // TickNode() 활성화
    bNotifyTick = true;

    // 노드 이름
    NodeName = TEXT("Check Obstacle");

    // 0.5초 주기로 실행
    Interval = 0.5f;
    // 무작위 편차 없음
    RandomDeviation = 0.0f;
}

void UBTService_CheckObstacle::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) {
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return;

    APawn* controlledPawn = AICon->GetPawn();
    if (!controlledPawn) return;

    UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
    if (!blackboard) return;

    AActor* target = Cast<AActor>(blackboard->GetValueAsObject(TargetActorKey.SelectedKeyName));
    if (!target) return;

    FVector startPos = controlledPawn->GetActorLocation();
    FVector endPos = target->GetActorLocation();

    FHitResult hit;
    FCollisionQueryParams params;
    params.AddIgnoredActor(controlledPawn);
    params.AddIgnoredActor(target);

    bool bHit = controlledPawn->GetWorld()->LineTraceSingleByChannel(hit, startPos, endPos, ECC_Visibility, params);

    // Blackboard에 장애물 검출이 됐는지 결과값 저장
    blackboard->SetValueAsBool(HasObstacleKey.SelectedKeyName, bHit);

    // 디버그 시각화 (선택)
    //DrawDebugLine(controlledPawn->GetWorld(), start, end, bHit ? FColor::Red : FColor::Green, false, 0.1f, 0, 2.0f);
}
