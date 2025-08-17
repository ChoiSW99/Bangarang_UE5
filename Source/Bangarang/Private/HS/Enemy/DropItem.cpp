// Fill out your copyright notice in the Description page of Project Settings.


#include "HS/Enemy/DropItem.h"
#include "Bangarang.h"
#include "MW/MW_Character.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ADropItem::ADropItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	bReplicates = true;

	CollisionComp = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComp"));
	SetRootComponent(CollisionComp);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);

	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &ADropItem::OnItemOverlap);
}

// Called when the game starts or when spawned
void ADropItem::BeginPlay()
{
	Super::BeginPlay();
	
	PRINTLOG(Log, TEXT("Item Dropped"));
}

void ADropItem::OnItemOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	AMW_Character* player = Cast<AMW_Character>(OtherActor);

	if (!player) return;

	player->Server_UsePotion(HealPoint);
	Destroy();
}

