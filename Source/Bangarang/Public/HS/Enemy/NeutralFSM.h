// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NeutralFSM.generated.h"

UENUM(BlueprintType)
enum class ENeutralState : uint8 {
	Idle,
	Move,
	Attack,
	Dead
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BANGARANG_API UNeutralFSM : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UNeutralFSM();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	FORCEINLINE ENeutralState GetCurrentState() const { return currentState; }

	void ChangeState(ENeutralState NewState);

	void OnReturnProcess();
	void OnAttackProcess();
	void OnAttackedProcess(AActor* InAttacker);
	void OnDeadProcess(AActor* InAttacker);

	void HandleMoveState(float DeltaTime);

	void UpdateMoveChase(float DeltaTime);
	void UpdateMoveReturn(float DeltaTime);
	void UpdateAttackState(float DeltaTime);

	// Anim Instance Related RPCs
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_SetRoar(bool IsRoaring);
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_SetAttack(bool CanAttack);
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_SetAttacked(bool IsAttacked);

protected:
	// 현재 FSM 상태 변수들
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category = "FSM")
	ENeutralState currentState = ENeutralState::Idle;

	// Owner나 Target 등 Actor 관련 변수들
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FSM")
	class AEnemyNeutral* me;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FSM")
	class AActor* target;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FSM")
	class UEnemyAStar* AStar;

	// 몬스터 Stat 변수들, Enemy 클래스로 옮기는 게 맞나 + 카테고리 Stats로 하는 게 맞나 고민 중
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move")
	float MoveSpeed = 50.0f;
	// 이 시간만큼 이동이 막힐 경우 자동 귀환
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move")
	float MaxBlockTime = 5.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Return")
	float ReturnRadius = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Return")
	float ReturnTime = 5.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	float AttackRadius = 150.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	float AttackCooldownTime = 1.5f;

private:
	// 칭구칭구
	friend class AEnemyNeutral;

	// Animation Blueprint
	UPROPERTY()
	class UEnemyAnimInstance* anim;

	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true))
	FVector originLocation;
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true), Category = "Move")
	TArray<FVector> paths;
	UPROPERTY(VisibleAnywhere, Replicated, meta = (AllowPrivateAccess = true), Category = "Return")
	bool bShouldReturn = false;
	UPROPERTY(VisibleAnywhere, Replicated, meta = (AllowPrivateAccess = true), Category = "Return")
	bool bIsReturning = false;
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true), Category = "Move")
	bool bIsBlocked = false;

	// 내부 타이머 변수들
	UPROPERTY(VisibleAnywhere, Category = "Return")
	float ReturnTimer = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	float AttackTimer = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "Move")
	float BlockTimer = 0.0f;

	bool ShouldResetPosition(float DeltaTime);
	bool TryAStar(const FVector& StartPos, const FVector& EndPos);

	void RotateTo(const FVector& TargetPos, float DeltaTime, float RotationSpeed = 3.5f);

	// RPC 함수
	UFUNCTION(NetMulticast, UnReliable)
	void Multicast_RotateTo(const FVector& TargetPos, float DeltaTime, float RotationSpeed = 3.5f);

	UFUNCTION(NetMulticast, UnReliable)
	void Multicast_ShowHitEffect();

private: // Debug
	// Enemy 본체와 Debug 설정 동기화할지 여부
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true))
	bool bSyncDebug = true;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true))
	bool bOnDebug = true;

	void Debug_PrintCurrentState();
	void Debug_PrintAttackLog();

	void ForceReturn();
};
