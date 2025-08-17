// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTService_CheckSight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HS/BTNodes/BlackboardKeyObject.h"
#include "MW/MW_Character.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "MW/Weapon/WeaponBase.h"
#include "Bangarang.h"
#include "MW/Components/StatusComponent.h"
#include "AIController.h"
#include "HS/Enemy/EnemyPlayer.h"
#include "MW/Components/EquipComponent.h"

UBTService_CheckSight::UBTService_CheckSight() {
    // TickNode() 활성화
    bNotifyTick = true;

    // 노드 이름
    NodeName = TEXT("Check Sight Infos");

    // 0.5초 주기로 실행
    Interval = 0.5f;
    // 무작위 편차 없음
    RandomDeviation = 0.0f;
}

void UBTService_CheckSight::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) {
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

//    PRINTLOG(Log, TEXT("Check Sight Enabled"));

    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return;

    AEnemyPlayer* me = Cast<AEnemyPlayer>(AICon->GetPawn());
    if (!me) return;

    UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
    if (!blackboard) return;

    // 데이터 컨테이너로 사용하는 커스텀 UObject 클래스
    UBlackboardKeyObject* bbObject = Cast<UBlackboardKeyObject>(blackboard->GetValueAsObject(TargetActorsKey.SelectedKeyName));
    if (!bbObject || !IsValid(bbObject)) return;

    // TargetActors 참조하면서 읽기 전용 지정
    const TArray<AActor*>& actors = bbObject->TargetActors;

    // 배열이 비었다 = 주변에 아무 것도 없다
    if (actors.IsEmpty()) {
        blackboard->SetValueAsBool(ShouldAttackKey.SelectedKeyName, false);
        blackboard->SetValueAsBool(ShouldEquipKey.SelectedKeyName, false);

        return;
    }

    AMW_Character* weakestPlayer = nullptr;
    AMW_Character* strongestPlayer = nullptr;

    for (AActor* actor : actors) {
        if (!IsValid(actor) || !actor) continue;

        // 최우선순위: 플레이어
        if (AMW_Character* player = Cast<AMW_Character>(actor)) {
            if (!IsValid(player) || !actor) continue;

            if (player->TeamID == me->TeamID) continue;

            // 가장 약한 플레이어와 강한 플레이어는 변수에 보관
            CheckPlayerStatus(OwnerComp, player, weakestPlayer, strongestPlayer);

            continue;
        }
        // 무기를 안 끼고 있으면 무기부터
        if (Cast<AWeaponBase>(actor)) {
            if (!IsValid(actor) || !actor) continue;

            if (me->EquipComp->bIsEquip == false)
                blackboard->SetValueAsBool(ShouldEquipKey.SelectedKeyName, true);

            continue;
        }
        // 마지막으로 중립 몬스터
        if (Cast<AEnemyNeutral>(actor)) {
            if (!IsValid(actor) || !actor) continue;

            // 무기 끼고 있는 상태에서만 공격
            if (me->EquipComp->bIsEquip == true) {
                blackboard->SetValueAsObject(TargetActorKey.SelectedKeyName, actor);
                blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, actor->GetActorLocation());
                blackboard->SetValueAsBool(ShouldAttackKey.SelectedKeyName, true);
            }

            continue;
        }
    }

    // 플레이어가 있었다면 아래 로직 실행
    if (strongestPlayer != nullptr) {
        // 위험한 상황인지 확인하고
        if (IsInDanger(OwnerComp, strongestPlayer)) {
			FVector2D my2DLoc = FVector2D(me->GetActorLocation());
			FVector2D enemy2DLoc = FVector2D(strongestPlayer->GetActorLocation());
			FVector fleePos = me->GetActorLocation() + FVector(my2DLoc - enemy2DLoc, 0.0);

            blackboard->SetValueAsVector(EnemyLastPositionKey.SelectedKeyName, strongestPlayer->GetActorLocation());
            blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, fleePos);

            // 도망쳐야 하는 경우 도망에만 전념
            blackboard->SetValueAsBool(ShouldRunawayKey.SelectedKeyName, true);
            blackboard->SetValueAsBool(ShouldEquipKey.SelectedKeyName, false);
            blackboard->SetValueAsBool(ShouldAttackKey.SelectedKeyName, false);
            blackboard->SetValueAsObject(TargetActorKey.SelectedKeyName, nullptr);

            return;
        }

        // 위험하지 않으면 싸워도 되는 상황 (실제 전투 판단은 Task가 처리함)
        blackboard->SetValueAsObject(TargetActorKey.SelectedKeyName, weakestPlayer);
        blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, weakestPlayer->GetActorLocation());
        blackboard->SetValueAsBool(ShouldAttackKey.SelectedKeyName, true);
    }

    blackboard->SetValueAsBool(ShouldRunawayKey.SelectedKeyName, false);
}

void UBTService_CheckSight::CheckPlayerStatus(UBehaviorTreeComponent& OwnerComp, AMW_Character* Current,
                                              AMW_Character*& Weakest, AMW_Character*& Strongest) {
    if (!Weakest && !Strongest) {
        Weakest = Current;
        Strongest = Current;

        return;
    }

    if (Weakest->StatusComp->Health > Current->StatusComp->Health) {
        Weakest = Current;
        return;
    }
    else if (Weakest->StatusComp->Health == Current->StatusComp->Health) {
        Weakest = FindCloserPlayer(OwnerComp, Weakest, Current);
    }

    if (Current->StatusComp->Health > Strongest->StatusComp->Health) {
        Strongest = Current;
        return;
    }
    else if (Current->StatusComp->Health == Strongest->StatusComp->Health) {
        Strongest = FindCloserPlayer(OwnerComp, Strongest, Current);
    }
}

AMW_Character* UBTService_CheckSight::FindCloserPlayer(UBehaviorTreeComponent& OwnerComp, AMW_Character* Player1, AMW_Character* Player2) {
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return nullptr;

    APawn* me = AICon->GetPawn();
    if (!me) return nullptr;

    // Player2가 Player1보다 가깝지 않으면(멀거나 같으면) Player1 반환
    return FVector::DistSquared2D(me->GetActorLocation(), Player1->GetActorLocation()) <= FVector::DistSquared2D(me->GetActorLocation(), Player2->GetActorLocation()) ? Player1 : Player2;
}

bool UBTService_CheckSight::IsInDanger(UBehaviorTreeComponent& OwnerComp, const AMW_Character* StrongestPlayer) {
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return false;

    AEnemyPlayer* me = Cast<AEnemyPlayer>(AICon->GetPawn());
    if (!me) return false;

    // 상대만 무기를 가지고 있으면 위험함
    if (me->EquipComp->bIsEquip == false && StrongestPlayer->EquipComp->bIsEquip == true)
        return true;

    // 상대가 나보다 피가 훨씬 많으면 위험함
    if (StrongestPlayer->StatusComp->Health - me->StatusComp->Health >= 20.0f)
        return true;

    return false;
}

