// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/Weapon/WeaponBase.h"
#include "MW/Components/EquipComponent.h"
#include "MW/MW_Character.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"
#include "Bangarang.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AWeaponBase::AWeaponBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	bAlwaysRelevant = true;
	SetReplicateMovement(true);

	AIStimuliComp = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("AIStimuliComp"));
}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (!AIStimuliComp) {
		PRINTERROR(TEXT("Component Error: Weapon Base Must Have a Stimuli Source Component."));
		return;
	}

	// AI가 감지할 수 있도록 설정
	SetPerceiveWeapon(true);
}

// Called every frame
void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWeaponBase::SetPerceiveWeapon(bool ShouldAIPerceive) {
	// AI가 감지해야 하면 Perception System에 등록
	if (ShouldAIPerceive) {
		AIStimuliComp->RegisterForSense(UAISense_Sight::StaticClass());
		AIStimuliComp->RegisterWithPerceptionSystem();
	}
	// AI가 감지해야 할 필요가 없으면 등록 해제
	else {
		AIStimuliComp->UnregisterFromSense(UAISense_Sight::StaticClass());
	}
}

void AWeaponBase::NormalAtt()
{
}

void AWeaponBase::Skill1()
{
}

void AWeaponBase::Skill2()
{
}

void AWeaponBase::SetOwnerPlayer(AMW_Character* Player)
{
	OwnerPlayer = Player;
	if(Player == nullptr) this->SetOwner (nullptr);
	else this->SetOwner (OwnerPlayer);
}


void AWeaponBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AWeaponBase, WeaponType);
	DOREPLIFETIME(AWeaponBase, OwnerPlayer);
}