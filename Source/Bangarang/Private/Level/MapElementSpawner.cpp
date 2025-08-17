// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/MapElementSpawner.h"

#include "Bangarang.h"
#include "Engine/StaticMeshActor.h"
#include "Level/MapGroupRoot.h"
#include "PhysicsEngine/BodySetup.h"
#include "PhysicsEngine/BoxElem.h"
#include "PhysicsEngine/ConvexElem.h"
#include "PhysicsEngine/SphereElem.h"
#include "PhysicsEngine/SphylElem.h"

AMapElementSpawner::AMapElementSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

/*
void AMapElementSpawner::SpawnElements()
{
#if WITH_EDITOR
	if (!ElementToSpawnClass)
	{
		PRINTLOG_CSW_Level(Error, TEXT("!ElementToSpawnClass"));
		return;
	}
	if (OuterSize_X <= 0 || OuterSize_Y <= 0 || OuterSize_Z <= 0)
	{
		PRINTLOG_CSW_Level(Error, TEXT("OuterSize <= 0"));
		return;
	}
	if (OuterSize_X < InnerSize_X || OuterSize_Y < InnerSize_Y || OuterSize_Z < InnerSize_Z)
	{
		PRINTLOG_CSW_Level(Error, TEXT("OuterSize < InnerSize "));
		return;
	}

	// 비워둘 내부 영역 [innerMin, innerMax] 비우기
	const int32 innerMinX = (OuterSize_X - InnerSize_X) / 2;
	const int32 innerMaxX = innerMinX + InnerSize_X - 1;

	const int32 innerMinY = (OuterSize_Y - InnerSize_Y) / 2;
	const int32 innerMaxY = innerMinY + InnerSize_Y - 1;

	const int32 innerMinZ = (OuterSize_Z - InnerSize_Z) / 2;
	const int32 innerMaxZ = innerMinZ + InnerSize_Z - 1;

	const FVector actorLocation = GetActorLocation();
	
	AActor* ElementGroupRoot = GetWorld()->SpawnActor<AMapGroupRoot>(AMapGroupRoot::StaticClass(), actorLocation, FRotator::ZeroRotator);
	if (!ElementGroupRoot)
	{	PRINTLOG_CSW_Level(Error, TEXT("Failed to spawn"));	}
	else
	{
		PRINTLOG_CSW_Level(Warning, TEXT("Spawn ElementGroupRoot: %s"), *actorLocation.ToString());
		ElementGroupRoot->SetActorLabel(TEXT("ElementGroupRoot"));
	}
	
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* tempActor = GetWorld()->SpawnActor<AActor>(ElementToSpawnClass, FVector::ZeroVector, FRotator::ZeroRotator, spawnParams);

	if (!tempActor)
	{
		PRINTLOG_CSW_Level(Error, TEXT("임시 BlockActor 스폰 실패"));
		return;
	}
	UStaticMeshComponent* tempMesh = tempActor->GetComponentByClass<UStaticMeshComponent>();
	FVector boxSize = tempMesh->GetStaticMesh()->GetBoundingBox().GetSize();
	tempActor->Destroy();

	BlockSize_X = boxSize.X;
	BlockSize_Y = boxSize.Y;
	BlockSize_Z = boxSize.Z;

	const float halfSize_X = (OuterSize_X - 1) * 0.5f;
	const float halfSize_Y = (OuterSize_Y - 1) * 0.5f;
	const float halfSize_Z = (OuterSize_Z - 1) * 0.5f;

	// 생성
	for (int32 x = 0; x < OuterSize_X; ++x)
	{
		for (int32 y = 0; y < OuterSize_Y; ++y)
		{
			for (int32 z = 0; z < OuterSize_Z; ++z)
			{
				bool bInner = (x >= innerMinX && x <= innerMaxX)
						   && (y >= innerMinY && y <= innerMaxY)
						   && (z >= innerMinZ && z <= innerMaxZ);
				
				if (InnerSize_X > 0 && InnerSize_Y > 0 && InnerSize_Z > 0 && bInner)
					continue;

				FVector offsetLocation = FVector(
					(x - halfSize_X) * BlockSize_X,
					(y - halfSize_Y) * BlockSize_Y,
					(z - halfSize_Z) * BlockSize_Z);

				FRotator actorRotation  = GetActorRotation();
				FVector rotatedOffset = actorRotation.RotateVector(offsetLocation);

				FVector spawnLocation = actorLocation + rotatedOffset;
				AActor* spawnedElement = GetWorld()->SpawnActor<AActor>(ElementToSpawnClass,
					spawnLocation, actorRotation);

				if (!spawnedElement)
				{
					PRINTLOG_CSW_Level(Error, TEXT("Failed to spawn block"));
					continue;
				}

				spawnedElement->GetComponentByClass<UStaticMeshComponent>()->SetMobility(EComponentMobility::Movable);
				spawnedElement->AttachToComponent(ElementGroupRoot->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
			}
		}
	}
#endif
}
*/


/*
void AMapElementSpawner::SpawnElements()
{
#if WITH_EDITOR
	if (!ElementToSpawnClass)
	{
		PRINTLOG_CSW_Level(Error, TEXT("!ElementToSpawnClass"));
		return;
	}
	if (OuterSize_X <= 0 || OuterSize_Y <= 0 || OuterSize_Z <= 0)
	{
		PRINTLOG_CSW_Level(Error, TEXT("OuterSize <= 0"));
		return;
	}
	if (OuterSize_X < InnerSize_X || OuterSize_Y < InnerSize_Y || OuterSize_Z < InnerSize_Z)
	{
		PRINTLOG_CSW_Level(Error, TEXT("OuterSize < InnerSize "));
		return;
	}

	// 비워둘 내부 영역 [innerMin, innerMax] 비우기
	const int32 innerMinX = (OuterSize_X - InnerSize_X) / 2;
	const int32 innerMaxX = innerMinX + InnerSize_X - 1;

	const int32 innerMinY = (OuterSize_Y - InnerSize_Y) / 2;
	const int32 innerMaxY = innerMinY + InnerSize_Y - 1;

	const int32 innerMinZ = (OuterSize_Z - InnerSize_Z) / 2;
	const int32 innerMaxZ = innerMinZ + InnerSize_Z - 1;

	const FVector actorLocation = GetActorLocation();
	
	AActor* ElementGroupRoot = GetWorld()->SpawnActor<AMapGroupRoot>(AMapGroupRoot::StaticClass(), actorLocation, FRotator::ZeroRotator);
	if (!ElementGroupRoot)
	{	PRINTLOG_CSW_Level(Error, TEXT("Failed to spawn"));	}
	else
	{
		PRINTLOG_CSW_Level(Warning, TEXT("Spawn ElementGroupRoot: %s"), *actorLocation.ToString());
		ElementGroupRoot->SetActorLabel(TEXT("ElementGroupRoot"));
	}
	
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* tempActor = GetWorld()->SpawnActor<AActor>(ElementToSpawnClass, FVector::ZeroVector, FRotator::ZeroRotator, spawnParams);

	if (!tempActor)
	{
		PRINTLOG_CSW_Level(Error, TEXT("임시 BlockActor 스폰 실패"));
		return;
	}
	// 월드 기준 전체 크기 계산
	FBox BoundingBox = tempActor->GetComponentsBoundingBox(true);
	FVector boxSize = BoundingBox.GetSize();
	tempActor->Destroy();

	BlockSize_X = boxSize.X;
	BlockSize_Y = boxSize.Y;
	BlockSize_Z = boxSize.Z;

	const float halfSize_X = (OuterSize_X - 1) * 0.5f;
	const float halfSize_Y = (OuterSize_Y - 1) * 0.5f;
	const float halfSize_Z = (OuterSize_Z - 1) * 0.5f;

	// 생성
	for (int32 x = 0; x < OuterSize_X; ++x)
	{
		for (int32 y = 0; y < OuterSize_Y; ++y)
		{
			for (int32 z = 0; z < OuterSize_Z; ++z)
			{
				bool bInner = (x >= innerMinX && x <= innerMaxX)
						   && (y >= innerMinY && y <= innerMaxY)
						   && (z >= innerMinZ && z <= innerMaxZ);
				
				if (InnerSize_X > 0 && InnerSize_Y > 0 && InnerSize_Z > 0 && bInner)
					continue;

				FVector offsetLocation = FVector(
					(x - halfSize_X) * BlockSize_X,
					(y - halfSize_Y) * BlockSize_Y,
					(z - halfSize_Z) * BlockSize_Z);

				FRotator actorRotation  = GetActorRotation();
				FVector rotatedOffset = actorRotation.RotateVector(offsetLocation);

				FVector spawnLocation = actorLocation + rotatedOffset;
				AActor* spawnedElement = GetWorld()->SpawnActor<AActor>(ElementToSpawnClass,
					spawnLocation, actorRotation);

				if (!spawnedElement)
				{
					PRINTLOG_CSW_Level(Error, TEXT("Failed to spawn block"));
					continue;
				}

				spawnedElement->GetComponentByClass<UStaticMeshComponent>()->SetMobility(EComponentMobility::Movable);
				spawnedElement->AttachToComponent(ElementGroupRoot->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
			}
		}
	}
#endif
}
*/

void AMapElementSpawner::SpawnElements()
{
#if WITH_EDITOR
	if (!ElementToSpawnClass)
	{
		PRINTLOG_CSW_Level(Error, TEXT("!ElementToSpawnClass"));
		return;
	}
	if (OuterSize_X <= 0 || OuterSize_Y <= 0 || OuterSize_Z <= 0)
	{
		PRINTLOG_CSW_Level(Error, TEXT("OuterSize <= 0"));
		return;
	}
	if (OuterSize_X < InnerSize_X || OuterSize_Y < InnerSize_Y || OuterSize_Z < InnerSize_Z)
	{
		PRINTLOG_CSW_Level(Error, TEXT("OuterSize < InnerSize "));
		return;
	}

	// 비워둘 내부 영역 [innerMin, innerMax] 비우기
	const int32 innerMinX = (OuterSize_X - InnerSize_X) / 2;
	const int32 innerMaxX = innerMinX + InnerSize_X - 1;

	const int32 innerMinY = (OuterSize_Y - InnerSize_Y) / 2;
	const int32 innerMaxY = innerMinY + InnerSize_Y - 1;

	const int32 innerMinZ = (OuterSize_Z - InnerSize_Z) / 2;
	const int32 innerMaxZ = innerMinZ + InnerSize_Z - 1;

	const FVector actorLocation = GetActorLocation();
	
	AActor* ElementGroupRoot = GetWorld()->SpawnActor<AMapGroupRoot>(AMapGroupRoot::StaticClass(), actorLocation, FRotator::ZeroRotator);
	if (!ElementGroupRoot)
	{	PRINTLOG_CSW_Level(Error, TEXT("Failed to spawn"));	}
	else
	{
		PRINTLOG_CSW_Level(Warning, TEXT("Spawn ElementGroupRoot: %s"), *actorLocation.ToString());
		ElementGroupRoot->SetActorLabel(TEXT("ElementGroupRoot"));
	}
	
	FActorSpawnParameters spawnParams;
spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

AActor* tempActor = GetWorld()->SpawnActor<AActor>(ElementToSpawnClass, FVector::ZeroVector, FRotator::ZeroRotator, spawnParams);

if (!tempActor)
{
	PRINTLOG_CSW_Level(Error, TEXT("임시 BlockActor 스폰 실패"));
	return;
}

FBox CollisionOnlyBox(ForceInit);

TArray<UPrimitiveComponent*> Components;
tempActor->GetComponents<UPrimitiveComponent>(Components);

for (UPrimitiveComponent* Comp : Components)
{
	if (!Comp->IsCollisionEnabled())
		continue;

	// 이 콤포넌트의 실제 충돌 형상을 가져와 월드 공간 AABB 계산
	UBodySetup* BodySetup = Comp->GetBodySetup();
	if (!BodySetup)
		continue;

	// 여러 collision shape들을 world transform에 맞게 변환해서 포함
	for (const FKBoxElem& Box : BodySetup->AggGeom.BoxElems)
	{
		FTransform BoxTransform = Box.GetTransform() * Comp->GetComponentTransform();
		FBox WorldBox = FBox::BuildAABB(BoxTransform.GetLocation(), FVector(Box.X, Box.Y, Box.Z));
		CollisionOnlyBox += WorldBox;
	}
	for (const FKSphereElem& Sphere : BodySetup->AggGeom.SphereElems)
	{
		FVector WorldOrigin = Comp->GetComponentTransform().TransformPosition(Sphere.Center);
		FBox SphereBox = FBox::BuildAABB(WorldOrigin, FVector(Sphere.Radius));
		CollisionOnlyBox += SphereBox;
	}
	for (const FKSphylElem& Capsule : BodySetup->AggGeom.SphylElems)
	{
		FTransform CapsuleTransform = Capsule.GetTransform() * Comp->GetComponentTransform();
		FVector Extent(Capsule.Radius, Capsule.Radius, Capsule.Length * 0.5f);
		FBox CapsuleBox = FBox::BuildAABB(CapsuleTransform.GetLocation(), Extent);
		CollisionOnlyBox += CapsuleBox;
	}
	for (const FKConvexElem& Convex : BodySetup->AggGeom.ConvexElems)
	{
		const FTransform& CompTransform = Comp->GetComponentTransform();
		FBox ConvexBox = Convex.ElemBox.TransformBy(CompTransform);
		CollisionOnlyBox += ConvexBox;
	}
}

FVector BoxSize = CollisionOnlyBox.GetSize();
tempActor->Destroy();

BlockSize_X = BoxSize.X;
BlockSize_Y = BoxSize.Y;
BlockSize_Z = BoxSize.Z;

	const float halfSize_X = (OuterSize_X - 1) * 0.5f;
	const float halfSize_Y = (OuterSize_Y - 1) * 0.5f;
	const float halfSize_Z = (OuterSize_Z - 1) * 0.5f;

	// 생성
	for (int32 x = 0; x < OuterSize_X; ++x)
	{
		for (int32 y = 0; y < OuterSize_Y; ++y)
		{
			for (int32 z = 0; z < OuterSize_Z; ++z)
			{
				bool bInner = (x >= innerMinX && x <= innerMaxX)
						   && (y >= innerMinY && y <= innerMaxY)
						   && (z >= innerMinZ && z <= innerMaxZ);
				
				if (InnerSize_X > 0 && InnerSize_Y > 0 && InnerSize_Z > 0 && bInner)
					continue;

				FVector offsetLocation = FVector(
					(x - halfSize_X) * BlockSize_X,
					(y - halfSize_Y) * BlockSize_Y,
					(z - halfSize_Z) * BlockSize_Z);

				FRotator actorRotation  = GetActorRotation();
				FVector rotatedOffset = actorRotation.RotateVector(offsetLocation);

				FVector spawnLocation = actorLocation + rotatedOffset;
				AActor* spawnedElement = GetWorld()->SpawnActor<AActor>(ElementToSpawnClass,
					spawnLocation, actorRotation);

				if (!spawnedElement)
				{
					PRINTLOG_CSW_Level(Error, TEXT("Failed to spawn block"));
					continue;
				}

				spawnedElement->GetComponentByClass<UStaticMeshComponent>()->SetMobility(EComponentMobility::Movable);
				spawnedElement->AttachToComponent(ElementGroupRoot->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
			}
		}
	}
#endif
}
