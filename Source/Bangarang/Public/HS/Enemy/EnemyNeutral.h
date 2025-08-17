// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnemyNeutral.generated.h"

class UNiagaraSystem;

UCLASS()
class BANGARANG_API AEnemyNeutral : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AEnemyNeutral();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	/** Returns Mesh subobject **/
	FORCEINLINE class USkeletalMeshComponent* GetMesh() const { return MeshComp; }
	FORCEINLINE float GetMoveAcceptanceDist() const { return MoveAcceptanceDist; }
	FORCEINLINE bool CheckIsElite() const { return bIsElite; }

	// 이펙트 함수들
	FORCEINLINE UNiagaraSystem* GetHitEffect() const { return HitVFX; }

	void AttackTarget();
	void OnAttacked(float InDamage, AActor* InAttacker);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	void SpawnCheese();
	void ReturnHeal();

	// RPC 함수들
	UFUNCTION(Server, Reliable)
	void Server_OnAttacked(float InDamage, AActor* InAttacker);
	UFUNCTION(Server, Reliable)
	void Server_OnReturnHealed();

protected:
	// 컴포넌트 변수들
	UPROPERTY(EditAnywhere)
	class USkeletalMeshComponent* MeshComp;
	UPROPERTY(EditAnywhere)
	class UCapsuleComponent* CollisionComp;
	UPROPERTY(EditAnywhere)
	class UNeutralFSM* EnemyFSM;
	UPROPERTY(EditAnywhere)
	class UEnemyAStar* EnemyAStar;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	UNiagaraSystem* HitVFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TSubclassOf<class ADropItem> BP_Cheese;

	// Stat 변수들, 여기 없는 건 FSM에 있음
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	bool bIsElite = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHitPoint = 100.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AttackPower = 20.0f;
	// 그리드 이동 오차 허용값
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MoveAcceptanceDist = 0.5f;

private:
	// 현재 체력, 굳이 초기화한 건 혹시라도 시작하자마자 죽는 판정같은 거 뜰까봐..
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true), Category = "Stats")
	float CurrentHitPoint = 100.0f;

	float WorldKillZ = -1000.0f;
	
// Debug 설정
public:
	FORCEINLINE bool GetDebugOption() const { return bOnDebug; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bOnDebug = true;
};
