// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/BTNodes/BTTask_FindPath.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HS/BTNodes/BlackboardKeyObject.h"
#include "HS/Enemy/EnemyAStar.h"
#include "Bangarang.h"

UBTTask_FindPath::UBTTask_FindPath() {
	// 이 Task 노드의 에디터 상 이름 지정
	NodeName = TEXT("Find Path");
	// Tick 함수 호출 여부 지정
	bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_FindPath::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) {
	// 현재 Behavior Tree를 사용하고 있는 AI Controller 받아오기
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon) return EBTNodeResult::Failed;

	// AI Controller가 조종하고 있는 pawn을 형 변환
	APawn* me = AICon->GetPawn();
	if (!me) return EBTNodeResult::Failed;

	// A* 컴포넌트 찾기
	UEnemyAStar* AStarComp = me->FindComponentByClass<UEnemyAStar>();
	if (!AStarComp) return EBTNodeResult::Failed;

	// Behavior Tree가 사용하고 있는 Blackboard 받아오기
	UBlackboardComponent* blackboard = OwnerComp.GetBlackboardComponent();
	if (!blackboard) return EBTNodeResult::Failed;

	// Blackboard에서 목표 위치 정보 받아오기
	FVector goal = blackboard->GetValueAsVector(TargetLocationKey.SelectedKeyName);

	// Blackboard에 보관할 변수 생성
	// UBlackboardKeyObject: 배열 보관을 위한 커스텀 UObject 클래스
	UBlackboardKeyObject* MovePathObject = NewObject<UBlackboardKeyObject>(this);

	FVector start = me->GetActorLocation();

	// 좌표 오차 기록
	AStarComp->KeepOffset(start);

	// 경로 탐색 실패했을 경우 Failed 반환
	if (!AStarComp->FindPath(start, goal, MovePathObject->MovePaths)) {
		PRINTERROR(TEXT("ERROR: AI Couldn't Find The Path."));

		return EBTNodeResult::Failed;
	}

	if (MovePathObject->MovePaths.IsEmpty()) {
		PRINTFATALLOG(TEXT("ERROR: AI Found Path, But Path is Empty."));

		return EBTNodeResult::Failed;
	}

	// 경로 탐색에 성공하면 Blackboard에 저장하고 마무리
	blackboard->SetValueAsObject(MovePathKey.SelectedKeyName, MovePathObject);
	return EBTNodeResult::Succeeded;
}
