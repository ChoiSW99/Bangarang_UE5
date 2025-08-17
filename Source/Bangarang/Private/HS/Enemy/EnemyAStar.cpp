// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/EnemyAStar.h"
#include "Bangarang.h"
#include "Components/CapsuleComponent.h"

// Sets default values for this component's properties
UEnemyAStar::UEnemyAStar()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Called when the game starts
void UEnemyAStar::BeginPlay()
{
	Super::BeginPlay();

    me = Cast<APawn>(GetOwner());

    if (!me) PRINTFATALLOG(TEXT("me is not a pawn"));

    UCapsuleComponent* CollisionComp = me->FindComponentByClass<UCapsuleComponent>();

    if (!CollisionComp) PRINTFATALLOG(TEXT("me should have a capsule component"));

    CellSize = CollisionComp->GetScaledCapsuleRadius() * 2;
    CellHeight = CollisionComp->GetScaledCapsuleHalfHeight() * 2;
}

FGridNode& UEnemyAStar::GetOrCreateNode(const FIntPoint& GridPos) {
    if (!NodeMap.Contains(GridPos)) {
        FGridNode NewNode;

        NewNode.GridPosition = GridPos;
        NewNode.WorldLocation = GridToWorld(GridPos);
        NodeMap.Add(GridPos, NewNode);

        const FVector boxExtent(CellSize / 2 - 0.05, CellSize / 2 - 0.05, CellHeight / 2);

        // 노드(셀) 시각화
        //DrawDebugBox(GetWorld(), NewNode.WorldLocation, boxExtent, FColor::Blue, true);
    }

    return NodeMap[GridPos];
}

FGridNode& UEnemyAStar::GetOrCreateNode(const FIntPoint& GridPos, const FIntPoint& ParentPos, const FIntPoint& GoalPos) {
	if (!NodeMap.Contains(GridPos)) {
		FGridNode NewNode;

		NewNode.GridPosition = GridPos;
		NewNode.WorldLocation = GridToWorld(GridPos);

        // 부모 노드에서 LineTrace로 사이에 장애물이 있는지 탐지
        NewNode.bIsWalkable = CheckWalkable(NodeMap[ParentPos].WorldLocation, NewNode.WorldLocation);

		NodeMap.Add(GridPos, NewNode);

        const FVector boxExtent(CellSize / 2 - 0.05, CellSize / 2 - 0.05, CellHeight / 2);
        const FColor boxColor = NewNode.bIsWalkable ? FColor::Green : FColor::Red;

        // 노드(셀) 시각화
        //DrawDebugBox(GetWorld(), NewNode.WorldLocation, boxExtent, boxColor, true);
	}

	return NodeMap[GridPos];
}

void UEnemyAStar::GetNeighbors(const FIntPoint& Current, const FIntPoint& Goal, TArray<FIntPoint>& OutNeighbors) {
	// 주위 8방향 계산
	static const TArray<FIntPoint> Offsets = {
			{1,0}, {-1,0}, {0,1}, {0,-1},
			{1,1}, {-1,1}, {1,-1}, {-1,-1}
	};

	for (const FIntPoint& Offset : Offsets) {
		// 현재 그리드 상 위치 + 계산해둔 방향으로 8방향의 이웃 노드 위치 계산
		FIntPoint NeighborPos = Current + Offset;

        // X, Y가 -1이나 1이면 대각선 이동 (오프셋 2번째 줄)
        bool bIsDiagonal = Offset.X != 0 && Offset.Y != 0;

        if (bIsDiagonal) {
            // 대각선이면, 양 옆 방향 둘 다 체크
            FIntPoint Adjacent1 = FIntPoint(Current.X + Offset.X, Current.Y);
            FIntPoint Adjacent2 = FIntPoint(Current.X, Current.Y + Offset.Y);

            // 둘 중 하나라도 못 가면 대각선 이동 처리 안 함
            if (!GetOrCreateNode(Adjacent1, Current, Goal).bIsWalkable || !GetOrCreateNode(Adjacent2, Current, Goal).bIsWalkable)
                continue;
        }

		// 이동할 수 있는 노드면 경로에 추가
		if (GetOrCreateNode(NeighborPos, Current, Goal).bIsWalkable && IsValidNode(NeighborPos)) {
			OutNeighbors.Add(NeighborPos);
		}
	}
}

bool UEnemyAStar::FindPath(const FVector& StartWorld, const FVector& GoalWorld, TArray<FVector>& OutPath) {
    NodeMap.Empty();

    // 시작점과 도착점을 그리드 좌표로 계산
    FIntPoint Start = WorldToGrid(StartWorld);
    FIntPoint Goal = WorldToGrid(GoalWorld);

    // 그리드 변환 중 소실되는 좌표 오차 값 기록
    KeepOffset(StartWorld);

    TSet<FIntPoint> ClosedSet;
    TArray<FIntPoint> OpenSet = { Start };

    // 시작점까지의 이동 비용은 0
    TMap<FIntPoint, float> GScore;
    GScore.Add(Start, 0.f);
    // 시작점까지의 이동 비용이 없으므로, 시작점의 최종 이동 비용은 휴리스틱 값만 있으면 됨 (현재 H-Cost는 맨해튼 거리 사용)
    TMap<FIntPoint, float> FScore;
    FScore.Add(Start, Heuristic(Start, Goal));

    FGridNode& StartNode = GetOrCreateNode(Start);
    StartNode.bIsWalkable = true;
    FGridNode& GoalNode = GetOrCreateNode(Goal);
    GoalNode.bIsWalkable = true;

    while (OpenSet.Num() > 0) {
        // FScore가 낮은 순으로 정렬
        OpenSet.Sort([&](const FIntPoint& A, const FIntPoint& B)
                     {
                         return FScore.FindRef(A) < FScore.FindRef(B);
                     });

        FIntPoint Current = OpenSet[0];

        if (Current == Goal) {
            // 목표에 다다랐으면 경로 재구성
            ReconstructPath(Current, OutPath);
            return true;
        }

        OpenSet.RemoveAt(0);
        ClosedSet.Add(Current);

        TArray<FIntPoint> Neighbors;
        GetNeighbors(Current, Goal, Neighbors);

        // 주변 8방향 이웃 노드들 검사
        for (const FIntPoint& Neighbor : Neighbors) {
            // 이미 확인한 노드면 무시
            if (ClosedSet.Contains(Neighbor))
                continue;

            // 이동했으니까 G cost에 +1
            float TentativeG = GScore.FindRef(Current) + 1.f;

            // 경로 상에 있던 적이 없으면 경로 추가
            if (!OpenSet.Contains(Neighbor))
                OpenSet.Add(Neighbor);
            // 이미 경로에 있는데 현재 G cost가 더 높으면 비효율적인 경로라는 거니까 드랍
            else if (TentativeG >= GScore.FindRef(Neighbor))
                continue;

            // 여기로 넘어온 거면 더 나은 경로를 발견했다는 얘기
            FGridNode& NeighborNode = GetOrCreateNode(Neighbor, Current, Goal);
            NeighborNode.Parent = Current;

            // G cost, F cost 기록
            GScore.Add(Neighbor, TentativeG);
            FScore.Add(Neighbor, TentativeG + Heuristic(Neighbor, Goal));
        }
    }

    PRINTLOG(Log, TEXT("A* Path Not Found"));

    return false; // 경로 없음
}

bool UEnemyAStar::CheckWalkable(const FVector& StartPos, const FVector& EndPos, AActor* Target) {
    // 타겟이 없으면 A*에서 사용하고 있는 것
    if (Target == nullptr) {
        // 바닥 위치 지정
        FVector FloorPos = EndPos;
        FloorPos.Z -= 1000.0;

        // 바닥 검출이 안 됐으면 이동할 수 없는 곳
        if (!HasFloorBelow(EndPos, FloorPos))
            return false;
    }

    FHitResult hit;
    FCollisionQueryParams params;
    params.AddIgnoredActor(me);

    /*
    // 하위 컴포넌트들도 ignore 처리
    TArray<UPrimitiveComponent*> Components;
    me->GetComponents<UPrimitiveComponent>(Components);

    for (UPrimitiveComponent* Component : Components) {
        params.AddIgnoredComponent(Component);
    }
    */

    //*
    // Target까지 추가로 ignore 처리
    if (Target != nullptr) {
        params.AddIgnoredActor(Target);

        TArray<UPrimitiveComponent*> Components;
        Target->GetComponents<UPrimitiveComponent>(Components);

        for (UPrimitiveComponent* Component : Components) {
            params.AddIgnoredComponent(Component);
        }
    }
    //*/

//    DrawDebugCapsule(GetWorld(), StartPos, CellSize / 2, CellHeight / 2, FQuat::Identity, FColor::Cyan, false, 1.5f);
//    DrawDebugCapsule(GetWorld(), EndPos, CellSize / 2, CellHeight / 2, FQuat::Identity, FColor::Cyan, false, 1.5f);
//    DrawDebugLine(GetWorld(), StartPos, EndPos, FColor::Cyan, false, 2.0f);

    // 충돌 결과를 뒤집어서 반환 (충돌이 없어야 걸어갈 수 있는 곳이므로)
    bool bHit = GetWorld()->SweepSingleByChannel(hit, StartPos, EndPos, FQuat::Identity, ECC_Camera, FCollisionShape::MakeCapsule(CellSize / 2, CellHeight / 2), params);

    if (bHit) {
        if (hit.GetComponent()) PRINTLOG(Log, TEXT("Hit Component: %s"), *hit.GetComponent()->GetReadableName());
    }

    return !bHit;
}

bool UEnemyAStar::HasFloorBelow(const FVector& StartPos, const FVector& EndPos) {
    FHitResult hit;
    FCollisionQueryParams params;
    params.AddIgnoredActor(me);

    bool bHit = GetWorld()->LineTraceSingleByChannel(hit, StartPos, EndPos, ECC_GameTraceChannel4, params);
    
//  DrawDebugLine(GetWorld(), StartPos, EndPos, bHit ? FColor::Green : FColor::Red, false, 1.0f, 0, 1.0f);

    // 부딪혔다 = 무언가 있다 = 바닥이 있다
    // 낙하 중인 경우를 검출할 수도 있긴 한데.. 그런 경우는 일단 패스
    // (정말 바닥만 확인하고 싶으면 ECC 추가해서 바닥만 판별할 수 있음)
    return bHit;
}

bool UEnemyAStar::IsValidNode(const FIntPoint& GridPos) {
    // 현재 위치를 기준점으로 잡음
    FIntPoint midPos = WorldToGrid(me->GetActorLocation());

    return GridPos.X >= midPos.X - MaxNodeNum && GridPos.X < midPos.X + MaxNodeNum && GridPos.Y >= midPos.Y - MaxNodeNum && GridPos.Y < midPos.Y + MaxNodeNum;
}

void UEnemyAStar::ReconstructPath(FIntPoint Current, TArray<FVector>& OutPath) {
    // 도착 지점에서 부모 노드를 거슬러 올라가면서 경로 생성
    while (NodeMap.Contains(Current)) {
        const FGridNode& Node = NodeMap[Current];
        OutPath.Add(Node.WorldLocation);
        // 기존에 앞으로 넣던 거 뒤로 바꿈, 혹시 몰라서 코드는 남겨둠
        //OutPath.Insert(Node.WorldLocation, 0);

        // 디버그 라인 그리기: 부모 노드와 연결
        if (NodeMap.Contains(Node.Parent) && Node.Parent != Current) {
            const FVector& From = NodeMap[Node.Parent].WorldLocation;
            const FVector& To = Node.WorldLocation;

//          DrawDebugLine(GetWorld(), From, To, FColor::Yellow, false, 10.0f);

            FVector extent = FVector(CellSize / 2, CellSize / 2, CellHeight / 2);
//          DrawDebugBox(GetWorld(), From, extent, Node.bIsWalkable ? FColor::Green : FColor::Red, false, 10.0f);
        }

        // 시작 지점 도달 시 멈춤
        if (Current == Node.Parent) break;
        Current = Node.Parent;
    }
}

