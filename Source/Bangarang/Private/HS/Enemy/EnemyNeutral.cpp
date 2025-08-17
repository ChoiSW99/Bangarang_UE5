// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/EnemyNeutral.h"
#include "Components/CapsuleComponent.h"
#include "HS/Enemy/NeutralFSM.h"
#include "HS/Enemy/EnemyAStar.h"
#include "BangarangGameMode.h"
#include "Bangarang.h"
#include "HS/Enemy/EnemyAnimInstance.h"
#include "MW/MW_Character.h"
#include "MW/Components/StatusComponent.h"
#include "HS/Enemy/DropItem.h"

// Sets default values
AEnemyNeutral::AEnemyNeutral()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// ��Ʈ��ũ ���� Ȱ��ȭ
	bReplicates = true;

	CollisionComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionComp"));
	SetRootComponent(CollisionComp);

	MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(CollisionComp);
	MeshComp->SetRelativeLocationAndRotation(FVector(0.0, 0.0, -90.0), FRotator(0.0, -90.0, 0.0));

	EnemyFSM = CreateDefaultSubobject<UNeutralFSM>(TEXT("EnemyFSM"));
	EnemyAStar = CreateDefaultSubobject<UEnemyAStar>(TEXT("EnemyAStar"));

	EnemyFSM->AStar = EnemyAStar;
}

// Called when the game starts or when spawned
void AEnemyNeutral::BeginPlay()
{
	Super::BeginPlay();
	
	// ü�� ����ȭ
	CurrentHitPoint = MaxHitPoint;

	if (UWorld* currentWorld = GetWorld())
		if (AWorldSettings* worldSettings = currentWorld->GetWorldSettings())
			WorldKillZ = worldSettings->KillZ;

	ABangarangGameMode* gm = Cast<ABangarangGameMode>(GetWorld()->GetAuthGameMode());
	if (!gm) return;

	gm->testTarget = this;
}

// Called every frame
void AEnemyNeutral::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GetActorLocation().Z <= WorldKillZ)
		EnemyFSM->OnDeadProcess(this);
	
	if (EnemyFSM->bIsReturning) return;

	FVector gravity = GetActorUpVector() * -9.8f;
	SetActorLocation(GetActorLocation() + gravity, true);
}

void AEnemyNeutral::AttackTarget() {
	if (!HasAuthority()) return;

	if (bOnDebug) PRINTLOG(Log, TEXT("Try Attack Target"));

	AMW_Character* player = Cast<AMW_Character>(EnemyFSM->target);

	if (!player) {
		PRINTERROR(TEXT("Player Error: Target is not a Player or Already Destroyed"));
		return;
	}

	player->StatusComp->Damage(AttackPower); // UGameplayStatics::ApplyDamage(...

	if (bOnDebug) PRINTLOG(Log, TEXT("Attack Finished"));
}

void AEnemyNeutral::OnAttacked(float InDamage, AActor* InAttacker) {
	if (bOnDebug) PRINTLOG(Log, TEXT("Hit Started"));

	// ���� ������ ó��
	CurrentHitPoint -= InDamage;

	// ������ ��� �Լ��� ȣ���ϰ� return
	if (CurrentHitPoint <= 0) {
		EnemyFSM->OnDeadProcess(InAttacker);
		return;
	}

	// FSM���� �ǰ� ����� ����
	EnemyFSM->OnAttackedProcess(InAttacker);

	if (bOnDebug) PRINTLOG(Log, TEXT("Hit Finished"));
}

float AEnemyNeutral::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) {
	if (!EventInstigator && !DamageCauser) {
		PRINTERROR(TEXT("Damage Error: Attacker Not Found"));
		return DamageAmount;
	}

	if (DamageCauser)
		Server_OnAttacked(DamageAmount, DamageCauser);
	else
		Server_OnAttacked(DamageAmount, EventInstigator);

	return DamageAmount;
}

void AEnemyNeutral::SpawnCheese() {
	if (!HasAuthority()) return;

	FActorSpawnParameters params;
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	GetWorld()->SpawnActor<ADropItem>(BP_Cheese, GetActorLocation(), FRotator::ZeroRotator, params);
}

void AEnemyNeutral::ReturnHeal() {
	Server_OnReturnHealed();
}

void AEnemyNeutral::Server_OnAttacked_Implementation(float InDamage, AActor* InAttacker) {
	if (!HasAuthority()) return;

	// ���� ������ ó��
	CurrentHitPoint -= InDamage;

	// ������ ��� �Լ��� ȣ���ϰ� return
	if (CurrentHitPoint <= 0) {
		EnemyFSM->OnDeadProcess(InAttacker);
		return;
	}

	// FSM���� �ǰ� ����� ����
	EnemyFSM->OnAttackedProcess(InAttacker);

	if (bOnDebug) PRINTLOG(Log, TEXT("Hit Finished"));
}

void AEnemyNeutral::Server_OnReturnHealed_Implementation() {
	CurrentHitPoint = MaxHitPoint;
}

