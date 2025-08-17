// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/NeutralFSM.h"
#include "Kismet/KismetSystemLibrary.h"
#include "HS/Enemy/EnemyAStar.h"
#include "Bangarang.h"
#include "HS/Enemy/EnemyNeutral.h"
#include "HS/Enemy/EnemyAnimInstance.h"
#include "Net/UnrealNetwork.h"
#include "NiagaraFunctionLibrary.h"

// Sets default values for this component's properties
UNeutralFSM::UNeutralFSM()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// 네트워크 복제 활성화
	SetIsReplicatedByDefault(true);
}


// Called when the game starts
void UNeutralFSM::BeginPlay()
{
	Super::BeginPlay();

	me = Cast<AEnemyNeutral>(GetOwner());
	if (!me) {
		PRINTFATALLOG(TEXT("Wrong Monster Class"));
		return;
	}

	anim = Cast<UEnemyAnimInstance>(me->GetMesh()->GetAnimInstance());
	if (!anim) {
		PRINTFATALLOG(TEXT("Wrong Anim Instance"));
		return;
	}

	// 스폰 위치 기록
	originLocation = me->GetActorLocation();
	// 처음에는 바로 공격하도록 설정
	AttackTimer = AttackCooldownTime;

	if (bSyncDebug) bOnDebug = me->GetDebugOption();

	// Debug 옵션을 켰을 경우에만 실행
	if (!bOnDebug) return;
	FTimerHandle debugHandle;
	GetWorld()->GetTimerManager().SetTimer(debugHandle, this, &UNeutralFSM::Debug_PrintCurrentState, 0.5f, true);
}


void UNeutralFSM::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const {
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UNeutralFSM, currentState);
	DOREPLIFETIME(UNeutralFSM, bShouldReturn);
	DOREPLIFETIME(UNeutralFSM, bIsReturning);
}

// Called every frame
void UNeutralFSM::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	switch (currentState) {
		case ENeutralState::Move:
			HandleMoveState(DeltaTime);
			return;
		case ENeutralState::Attack:
			// 공격 상태 중 귀환 조건을 충족했다면
			if (ShouldResetPosition(DeltaTime)) {
				// 다시 이동 상태로 전환
				ChangeState(ENeutralState::Move);
				return;
			}

			UpdateAttackState(DeltaTime);
			return;
	}
}

void UNeutralFSM::ChangeState(ENeutralState NewState) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	switch (NewState) {
		case ENeutralState::Idle:
			// Idle은 무조건 Move에서만 전환될 수 있음
			if (currentState != ENeutralState::Move) {
				PRINTERROR(TEXT("State Error: Must be Move, Reset to Idle"));
				currentState = ENeutralState::Idle;
				//anim->animState = currentState;

				return;
			}
			
			currentState = NewState;

			// 귀환 여부 및 타이머 초기화
			bShouldReturn = false;
			bIsReturning = false;
			ReturnTimer = 0.0f;

			// 처음에는 바로 공격하도록 설정
			AttackTimer = AttackCooldownTime;

			// 경로가 남아있으면 제거
			if (!paths.IsEmpty()) paths.Empty();

			if (me->GetActorLocation() != originLocation) {
				PRINTERROR(TEXT("State Error: Location is Different, Force to Locate"));
				me->SetActorLocation(originLocation);
				return;
			}

			break;

		case ENeutralState::Move:
			// Move는 Dead를 제외한 상태에서 전환될 수 있음
			if (currentState == ENeutralState::Dead) {
				PRINTERROR(TEXT("State Error: Must not be Dead, Reset to Idle"));
				currentState = ENeutralState::Idle;
				//anim->animState = currentState;

				return;
			}

			currentState = NewState;

			Multicast_SetAttacked(false);
			Multicast_SetAttack(false);
// 			anim->bIsAttacked = false;
// 			anim->bCanAttack = false;

			break;

		case ENeutralState::Attack:
			// Attack은 무조건 Move에서만 전환될 수 있음
			if (currentState != ENeutralState::Move) {
				PRINTERROR(TEXT("State Error: Must be Move, Reset to Idle"));
				currentState = ENeutralState::Idle;
				//anim->animState = currentState;

				return;
			}

			currentState = NewState;

			// 경로가 남아있으면 제거
			// Reset() 함수는 Empty() 함수와 유사하지만, 메모리를 해제하지 않음
			// 공격 상태는 이동 상태와 많이 오가므로 Reset()으로 처리함
			if (!paths.IsEmpty()) paths.Reset();

			break;

		case ENeutralState::Dead:
			// 이미 Dead인데 또 호출되면 안 됨
			if (currentState == NewState) {
				PRINTWARNING(TEXT("State Warning: Dead State Called Again"));
				return;
			}

			currentState = NewState;

			// 경로가 남아있으면 제거 (불필요 구문이긴 한데 일단 냅둠)
			if (!paths.IsEmpty()) paths.Empty();

			break;

		default:
			// 의도대로 작동한다면 들어와서는 안 되는 구문임
			PRINTERROR(TEXT("State Error: Unregistered State, Reset to Idle"));
			currentState = ENeutralState::Idle;

			break;
	}

	//anim->animState = currentState;

	if (bOnDebug) PRINTLOG(Log, TEXT("State Changed"));
}

void UNeutralFSM::OnReturnProcess() {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	// 한 번 실행했을 경우 다시 실행하지 않음
	if (bIsReturning) return;

	bIsReturning = true;

	// 체력 회복 함수 실행
	me->ReturnHeal();
}

void UNeutralFSM::OnAttackProcess() {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	// 공격 애니메이션 실행
	Debug_PrintAttackLog();
//	anim->bCanAttack = true;
	Multicast_SetAttack(true);
}

void UNeutralFSM::OnAttackedProcess(AActor* InAttacker) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	if (bOnDebug) PRINTLOG(Log, TEXT("Hit Process Entered"));
	
	Multicast_ShowHitEffect();

	// Idle 상태일 때는 Roar -> Move로 상태가 변환된다.
	if (currentState == ENeutralState::Idle) {
		// A* 알고리즘에 사용할 타겟 할당
		// (나중에 SetTarget() 같은 거로 분리해서 유효성 검사도 실행하는 게 좋을 거라고 GPT가 알려줌)
		target = InAttacker;
		if (bOnDebug) PRINTLOG(Log, TEXT("Target Set"));

		// Move로 상태 전환
		// ABP에서는 Idle -> Move로 상태 전환 시 사이에 자동으로 Roar 실행
		Multicast_SetRoar(true);
//		anim->bIsRoaring = true;
		ChangeState(ENeutralState::Move);
	}
	// Attack 상태일 때는 ABP에 피격을 알려줌
	else if (currentState == ENeutralState::Attack) {
		// ABP에서 조건에 맞는지 추가적으로 따지고 Hit 애니메이션 실행
		Multicast_SetAttacked(true);
//		anim->bIsAttacked = true;
	}
	// 그 외 상태일 때에는 실질적인 처리를 하지 않음
	else
		return;
}

void UNeutralFSM::OnDeadProcess(AActor* InAttacker) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	ChangeState(ENeutralState::Dead);
	
	// InAttacker에게 버프를 주는 로직 초안, 추후 수정
	PRINTWARNING(TEXT("Buff Logic is Inactive"));
// 	AMW_Character* player = Cast<AMW_Character>(InAttacker);
// 
// 	if (!player) {
// 		PRINTERROR(TEXT("Player Class Error"));
// 		return;
// 	}
// 
// 	me->GivePlayerBuff();

	// me가 공격자로 들어온 경우 = KillZone에 걸린 경우, 따라서 추가 스폰은 하지 않음
	if (InAttacker != me)
		me->SpawnCheese();
	me->Destroy();
}

void UNeutralFSM::HandleMoveState(float DeltaTime) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		//PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	// Roar 중일 때에는 실행하지 않음
	if (me->CheckIsElite())
		if (anim->bIsRoaring)
			return;

	// 너무 멀어졌으면 복귀 로직 실행
	if (ShouldResetPosition(DeltaTime)) {
		// 복귀 로직 진입 시 최초 실행
		OnReturnProcess();

		// 하위 상태 함수로 이동
		UpdateMoveReturn(DeltaTime);
		return;
	}
	// 아닐 경우 그대로 추격 유지
	else {
		// 하위 상태 함수로 이동
		UpdateMoveChase(DeltaTime);
		return;
	}
}

void UNeutralFSM::UpdateMoveChase(float DeltaTime) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		//PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	// 타겟이 공격 범위 안으로 들어왔으면 공격 상태로 전환
	if (FVector::Dist(target->GetActorLocation(), me->GetActorLocation()) <= AttackRadius) {
		ChangeState(ENeutralState::Attack);
		OnAttackProcess();
	}

	// A* 알고리즘이 필요하지 않은 경우 (또는 실패했을 경우)
	if (!TryAStar(me->GetActorLocation(), target->GetActorLocation())) {
		// A* 사용 중 직선 이동으로 전환된 경우 경로 비워주기
		// 다시 A* 쓸 수 있으므로 Reset으로 메모리는 남겨둔다.
		if (!paths.IsEmpty()) paths.Reset();

		// 타겟을 일직선으로 쫓아감
		FVector dir = target->GetActorLocation() - me->GetActorLocation();
		FVector vt = dir.GetSafeNormal2D() * MoveSpeed * DeltaTime;

		// 디버그용
		if (bOnDebug) {
			bool bMoveSucceeded = me->SetActorLocation(me->GetActorLocation() + vt, true);

			if (!bMoveSucceeded)
				PRINTERROR(TEXT("Chase Error: Actor Move Failed"));
		}

		else
			me->SetActorLocation(me->GetActorLocation() + vt, false);

		Multicast_RotateTo(target->GetActorLocation(), DeltaTime);

		return;
	}
	
	// A* 알고리즘을 사용했을 때 아래 로직이 실행됨
	// 이동을 충분히 했을 경우
	if (FVector::Dist(paths.Top(), me->GetActorLocation()) <= me->GetMoveAcceptanceDist()) {
		// 위치를 보정해주고 다음 셀로 넘어감
		me->SetActorLocation(paths.Top());
		paths.Pop();
	}

	// A* 알고리즘을 사용했는데 경로가 비었다 = 이동을 완료했다
	// 그런데 이건 추격 로직이라서 이동이 완료되면 안 되는 게 정상임 (완료되기 전 공격으로 전환되어야 정상)
	if (paths.IsEmpty()) {
		// 에러 로그 찍고 강제로 복귀
		PRINTERROR(TEXT("Chase Error: Path is Empty, Force to Return"));
		ForceReturn();
		return;
	}

	// 아직 충분히 이동하지 않았으니 계속 경로를 따라 이동
	FVector dir = paths.Top() - me->GetActorLocation();
	FVector vt = dir.GetSafeNormal2D() * MoveSpeed * DeltaTime;

	// 디버그용
	if (bOnDebug) {
		bool bMoveSucceeded = me->SetActorLocation(me->GetActorLocation() + vt, true);

		if (!bMoveSucceeded)
			PRINTERROR(TEXT("Chase Error: Actor Move Failed"));
	}

	else
		me->SetActorLocation(me->GetActorLocation() + vt, true);

	Multicast_RotateTo(paths.Top(), DeltaTime);

	return;
}

void UNeutralFSM::UpdateMoveReturn(float DeltaTime) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		//PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	if (bIsBlocked) BlockTimer += DeltaTime;

	if (FVector::Dist(originLocation, me->GetActorLocation()) <= me->GetMoveAcceptanceDist() || BlockTimer >= MaxBlockTime) {
		// 귀환 지점이랑 충분히 가까워졌으면 위치 보정
		me->SetActorLocation(originLocation);
		// 대기 상태로 전환 (초기화는 전환 함수가 담당하고 있음)
		ChangeState(ENeutralState::Idle);

		// 체력 회복 함수 실행
		me->ReturnHeal();
		return;
	}

	// A* 알고리즘이 필요하지 않은 경우 (또는 실패했을 경우)
	if (!TryAStar(me->GetActorLocation(), originLocation)) {
		// A* 사용 중 직선 이동으로 전환된 경우 경로 비워주기
		// 다시 A* 쓸 수 있으므로 Reset으로 메모리는 남겨둔다.
		if (!paths.IsEmpty()) paths.Reset();

		// 일직선으로 복귀 시도
		FVector dir = originLocation - me->GetActorLocation();
		FVector vt = dir.GetSafeNormal() * MoveSpeed * DeltaTime;

		// 디버그용
		if (bOnDebug) {
			bool bMoveSucceeded = me->SetActorLocation(me->GetActorLocation() + vt, true);

			if (!bMoveSucceeded)
				PRINTERROR(TEXT("Return Error: Actor Move Failed"));
		}

		else 
			bIsBlocked = !me->SetActorLocation(me->GetActorLocation() + vt, false);

		Multicast_RotateTo(originLocation, DeltaTime);

		return;
	}

	// A* 알고리즘을 사용했을 때 아래 로직이 실행됨
	// 이동을 충분히 했을 경우
	if (FVector::Dist(paths.Top(), me->GetActorLocation()) <= me->GetMoveAcceptanceDist()) {
		// 위치를 보정해주고 다음 셀로 넘어감
		me->SetActorLocation(paths.Top());
		paths.Pop();
	}

	// A* 알고리즘을 사용했는데 경로가 비었다 = 이동을 완료했다
	// 여기로 넘어오기 전에 최상단 if문이 작동해야 정상 작동
	if (paths.IsEmpty()) {
		// 주의 로그 찍고 강제로 위치 이동
		PRINTWARNING(TEXT("Return Warning: Path is Empty, Force Teleport"));
		me->SetActorLocation(originLocation);
		return;
	}

	// 아직 충분히 이동하지 않았으니 계속 경로를 따라 이동
	FVector dir = paths.Top() - me->GetActorLocation();
	FVector vt = dir.GetSafeNormal2D() * MoveSpeed * DeltaTime;

	// 디버그용
	if (bOnDebug) {
		bool bMoveSucceeded = me->SetActorLocation(me->GetActorLocation() + vt, true);

		if (!bMoveSucceeded)
			PRINTERROR(TEXT("Return Error: Actor Move Failed"));
	}

	else
		me->SetActorLocation(me->GetActorLocation() + vt, true);

	Multicast_RotateTo(paths.Top(), DeltaTime);

	return;
}

void UNeutralFSM::UpdateAttackState(float DeltaTime) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		//PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return;
	}

	if (anim->bCanAttack == false && FVector::Dist(target->GetActorLocation(), me->GetActorLocation()) > AttackRadius)
		ChangeState(ENeutralState::Move);

	// 공격 쿨타임 중에는 추가적인 로직 실행 X
	AttackTimer += DeltaTime;
	if (AttackTimer < AttackCooldownTime) return;

	// 쿨타임이 지났으면 공격을 실행하고 쿨타임 초기화
	OnAttackProcess();
	AttackTimer = 0.0f;
}

void UNeutralFSM::Multicast_SetRoar_Implementation(bool IsRoaring) {
	anim->bIsRoaring = IsRoaring;
}

void UNeutralFSM::Multicast_SetAttack_Implementation(bool CanAttack) {
	anim->bIsAttacked = false;
	anim->bCanAttack = CanAttack;
}

void UNeutralFSM::Multicast_SetAttacked_Implementation(bool IsAttacked) {
	anim->bIsAttacked = IsAttacked;
}

bool UNeutralFSM::ShouldResetPosition(float DeltaTime) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
// 		if (bOnDebug)
// 			PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return false;
	}

	if (FVector::Dist(originLocation, me->GetActorLocation()) > ReturnRadius) {
		// 거점으로부터 너무 멀어졌을 경우 귀환 준비
		bShouldReturn = true;
	}

	// 거리가 멀어지고 일정 시간이 지나야 귀환
	if (bShouldReturn == false) return false;

	ReturnTimer += DeltaTime;

	// 일정 시간이 되기 전까지는 계속 적 추격 가능
	if (ReturnTimer < ReturnTime) return false;

	// 거리도 멀어졌고 시간도 됐으니 귀환
	return true;
}

bool UNeutralFSM::TryAStar(const FVector& StartPos, const FVector& EndPos) {
	// 클라이언트가 실행 시 return
	if (!me->HasAuthority()) {
		PRINTWARNING(TEXT("Client Tried to Access FSM Server Function."));
		return false;
	}

//	PRINTLOG(Log, TEXT("Try A* Algorithm"));

	// 걸어갈 수 있으면 A*가 필요하지 않음
	if (AStar->CheckWalkable(StartPos, EndPos, target)) {
		return false;
	}

	PRINTLOG(Log, TEXT("Walkable = false"));

	// 이미 경로가 있는 경우 경로 탐색 시도하지 않음
	// 구조를 바꿔야 하는데 놔두면 컴 터져서 넣어둠
	if (!paths.IsEmpty()) {
		PRINTERROR(TEXT("CAUTION: Temporary Code Remains"));
		return true;
	}

	PRINTLOG(Log, TEXT("path is empty"));

	// 장애물이 있으면 A* 알고리즘으로 경로 탐색을 시도
	if (AStar->FindPath(StartPos, EndPos, paths)) {
		// 경로 구성에 성공할 경우 true 반환
		return true;
	}

	// 장애물이 있는데 경로 탐색도 실패한 경우
	// 왠만해선 여기까지 넘어오면 안 됨
	PRINTWARNING(TEXT("A* Warning: Destination Is Not Walkable And No Path Was Found"));
	return false;
}

void UNeutralFSM::RotateTo(const FVector& TargetPos, float DeltaTime, float RotationSpeed) {
	FVector dir = TargetPos - me->GetActorLocation();
	dir = dir.GetSafeNormal2D();

	if (dir.IsNearlyZero()) return;

	FRotator curRot = me->GetActorRotation();
	FRotator nextRot = dir.Rotation();

	FRotator newRot = FMath::RInterpTo(curRot, nextRot, DeltaTime, RotationSpeed);
	me->SetActorRotation(newRot);
}

void UNeutralFSM::Multicast_RotateTo_Implementation(const FVector& TargetPos, float DeltaTime, float RotationSpeed) {
	RotateTo(TargetPos, DeltaTime, RotationSpeed);
}

void UNeutralFSM::Multicast_ShowHitEffect_Implementation() {
	if (me->GetHitEffect())
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), me->GetHitEffect(), me->GetActorLocation());
}

void UNeutralFSM::Debug_PrintCurrentState() {
	if (!bOnDebug) return;
	UKismetSystemLibrary::PrintString(GetWorld(), UEnum::GetValueAsString(currentState), true, true, FLinearColor::Blue, 0.5f);
}

void UNeutralFSM::Debug_PrintAttackLog() {
	if (!bOnDebug) return;
	UKismetSystemLibrary::PrintString(GetWorld(), TEXT("Enemy Attack!!"), true, true, FLinearColor::Red, 0.5f);
}

void UNeutralFSM::ForceReturn() {
	bShouldReturn = true;
	ReturnTimer = ReturnTime;
}

