// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/PlayerAnimInstance.h"
#include "MW/MW_Character.h"
#include "MW/Components/EquipComponent.h"
#include "MW/ComboDataAsset.h"
#include "MW/Components/ComboAttackComponent.h"
#include "MW/Components/AttackComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Bangarang.h"
#include "Components/CapsuleComponent.h"
#include "HS/Enemy/EnemyNeutral.h"

void UPlayerAnimInstance::NativeBeginPlay()
{
	
	Super::NativeBeginPlay ();
	player = Cast<AMW_Character>(TryGetPawnOwner ());
	player->animInstance = this;
	AnimWeaponType = EWeaponType::Max;
}

void UPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation (DeltaSeconds);

	if (!player)
	{
		player = Cast<AMW_Character>(TryGetPawnOwner());
		return;
	}

	if (player->HasAuthority())
	{

		EPlayerMainState newMainState = player->StateComp->GetMainState ();
		EWeaponType newWeaponType = player->EquipComp->GetWeaponType();

		if (AnimMainState != newMainState or AnimWeaponType != newWeaponType)
		{
			PRINTLOG(Warning, TEXT("AnimMainState = % d, AnimWeaponType = % d"), (uint8)newMainState, (uint8)newWeaponType);
			//AnimMainState = newMainState;
			AnimWeaponType = newWeaponType;
		}


	}
	AnimSubState = player->StateComp->GetSubState ();
	//AnimWeaponType = player->EquipComp->GetWeaponType ();
}

void UPlayerAnimInstance::AnimNotify_OnDieEnd() {
	player->Destroy();
}

void UPlayerAnimInstance::AnimNotify_DodgeEnd()
{
	player->StateComp->SetIdleState ();
}

void UPlayerAnimInstance::AnimNotify_AttEnd()
{
	UE_LOG(LogTemp, Log, TEXT("Initialize Combo"));
	player->ComboComp->InitializeCombo ();
	player->StateComp->SetIdleState ();
	IgnoreActor.Empty ();
	//bCanJumpToNextCombo = false;
	//combo = 0;
}

void UPlayerAnimInstance::AnimNotify_NextCombo()
{
	player->ComboComp->isAttacking = false;
	//player->ComboComp->ComboCount++;
	UE_LOG(LogTemp, Log, TEXT("IsAttacking : False"));
}

void UPlayerAnimInstance::AnimNotify_GloveJumpAtt()
{
	playerForwardVector = (player->GetActorForwardVector ()).GetSafeNormal ();
	UE_LOG(LogTemp, Log, TEXT("X: %.2f, Y: %.2f, Z: %.2f"), playerForwardVector.X, playerForwardVector.Y, playerForwardVector.Z);

	playerPos = player->GetActorLocation ();
	player->SetActorLocation(player->GetActorLocation() + FVector(0, 0, 150.f));
	player->GetCapsuleComponent ()->SetCollisionResponseToChannel (ECC_Pawn, ECR_Ignore);
	
	//GetWorld ()->GetTimerManager ().SetTimer(TimerHandle, this, &UPlayerAnimInstance::LerpPos, 0.05f, true);
}

void UPlayerAnimInstance::AnimNotify_GloveLaunch()
{
	playerForwardVector = (player->GetActorForwardVector()).GetSafeNormal();
	UE_LOG(LogTemp, Warning, TEXT("GloveLaunch"));

	FVector playerRightVector = (player->GetActorRightVector ()).GetSafeNormal ();

	FVector targetVector = playerForwardVector.RotateAngleAxis (5, playerRightVector).GetSafeNormal ();

	player->GetCharacterMovement()->bConstrainToPlane = false;
	player->LaunchCharacter(targetVector * 5000.f, true, false);
	
}

void UPlayerAnimInstance::AnimNotify_GloveSkillEnd()
{
	player->GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	player->GetCharacterMovement()->bConstrainToPlane = true;
	player->ComboComp->InitializeCombo();
	player->StateComp->SetIdleState();
}

void UPlayerAnimInstance::AnimNotify_GloveSkill1Hit()
{
	IgnoreActor.Add(player);

	FVector DamageOrigin = player->GetActorLocation();
	DamageOrigin.Z = player->GetActorLocation().Z;
	float damage = player->EquipComp->GetWeapon()->GetData()->Skill1.AttDamage;
	float ZThreshold = 100.f;
	float DamageRadius = 150.f;

	UGameplayStatics::GetAllActorsOfClass(player->GetWorld(), AMW_Character::StaticClass(), DetactActors);

	for (AActor* actor : DetactActors)
	{
		if (!actor || IgnoreActor.Contains(actor)) continue;

		AMW_Character* target = Cast<AMW_Character>(actor);
		if (!target || target->TeamID == player->TeamID) continue;

		FVector actorLocation = actor->GetActorLocation();
		float dist = FVector::DistXY(actorLocation, DamageOrigin);
		float ZDiff = FMath::Abs(actorLocation.Z - DamageOrigin.Z);

		if (dist <= DamageRadius && ZDiff < ZThreshold)
		{
			UGameplayStatics::ApplyDamage(
				actor,
				damage,
				player->GetInstigatorController(),
				player,
				UDamageType::StaticClass()
			);
		}
	}

	UGameplayStatics::GetAllActorsOfClass(player->GetWorld(), AEnemyNeutral::StaticClass(), DetactActors);

	for (AActor* actor : DetactActors) {
		if (!actor || IgnoreActor.Contains(actor)) continue;

		FVector actorLocation = actor->GetActorLocation();
		float dist = FVector::DistXY(actorLocation, DamageOrigin);
		float ZDiff = FMath::Abs(actorLocation.Z - DamageOrigin.Z);

		if (dist <= DamageRadius && ZDiff < ZThreshold) {
			UGameplayStatics::ApplyDamage(
				actor,
				damage,
				player->GetInstigatorController(),
				player,
				UDamageType::StaticClass()
			);
		}
	}

	//UKismetSystemLibrary::DrawDebugCircle(
	//	player->GetWorld(),
	//	DamageOrigin,
	//	DamageRadius,
	//	50, // 세그먼트 수
	//	FColor::Red,
	//	5.f, // 지속 시간
	//	0.f, // 두께
	//	FVector::RightVector, // 법선 벡터 (Z축, XY 평면에 평행)
	//	FVector::ForwardVector // X축 (월드 X축)
	//);

}

void UPlayerAnimInstance::AnimNotify_HammerSkill1Hit()
{
	//IgnoreActor.Add(this->GetOwningActor ());
	IgnoreActor.Add(player);

	UE_LOG (LogTemp, Warning, TEXT("Notify Call!"));

	FVector newvec = player->GetActorForwardVector().GetSafeNormal() * 200.f;

	FVector DamageOrigin = player->GetActorLocation () + player->GetActorForwardVector ().GetSafeNormal () * 180.f;
	DamageOrigin.Z = player->GetActorLocation ().Z;
	float damage = player->EquipComp->GetWeapon ()->GetData ()->Skill1.AttDamage;
	float ZThreshold = 100.f;
	float DamageRadius = 200.f;

	UGameplayStatics::GetAllActorsOfClass (player->GetWorld (),AMW_Character::StaticClass (), DetactActors);

	for (AActor* actor : DetactActors)
	{
		if (!actor || IgnoreActor.Contains (actor)) continue;

		AMW_Character* target = Cast<AMW_Character>(actor);
		if (!target || target->TeamID == player->TeamID) continue;

		FVector actorLocation = actor->GetActorLocation ();
		float dist = FVector::DistXY(actorLocation, DamageOrigin);
		float ZDiff = FMath::Abs(actorLocation.Z - DamageOrigin.Z);

		if (dist <= DamageRadius && ZDiff < ZThreshold)
		{
			UGameplayStatics::ApplyDamage (
			actor,
			damage,
			player->GetInstigatorController (),
			player,
			UDamageType::StaticClass ()
			);
		}
	}

	UGameplayStatics::GetAllActorsOfClass(player->GetWorld(), AEnemyNeutral::StaticClass(), DetactActors);

	for (AActor* actor : DetactActors) {
		if (!actor || IgnoreActor.Contains(actor)) continue;

		FVector actorLocation = actor->GetActorLocation();
		float dist = FVector::DistXY(actorLocation, DamageOrigin);
		float ZDiff = FMath::Abs(actorLocation.Z - DamageOrigin.Z);

		if (dist <= DamageRadius && ZDiff < ZThreshold) {
			UGameplayStatics::ApplyDamage(
				actor,
				damage,
				player->GetInstigatorController(),
				player,
				UDamageType::StaticClass()
			);
		}
	}

	//UKismetSystemLibrary::DrawDebugCircle(
	//	player->GetWorld(),
	//	DamageOrigin,
	//	DamageRadius,
	//	50, // 세그먼트 수
	//	FColor::Red,
	//	5.f, // 지속 시간
	//	0.f, // 두께
	//	FVector::RightVector, // 법선 벡터 (Z축, XY 평면에 평행)
	//	FVector::ForwardVector // X축 (월드 X축)
	//);
}

void UPlayerAnimInstance::AnimNotify_HammerSkill2Hit()
{
	FVector DamageOrigin = player->GetActorLocation();
	DamageOrigin.Z = player->GetActorLocation().Z;
	float damage = player->EquipComp->GetWeapon()->GetData()->Skill2.AttDamage;
	float ZThreshold = 100.f;
	float DamageRadius = 200.f;

	UGameplayStatics::GetAllActorsOfClass(player->GetWorld(), AMW_Character::StaticClass(), DetactActors);

	for (AActor* actor : DetactActors)
	{
		if (!actor || actor == player) continue;

		AMW_Character* target = Cast<AMW_Character>(actor);
		if (!target || target->TeamID == player->TeamID) continue;

		FVector actorLocation = actor->GetActorLocation();
		float dist = FVector::DistXY(actorLocation, DamageOrigin);
		float ZDiff = FMath::Abs(actorLocation.Z - DamageOrigin.Z);

		if (dist <= DamageRadius && ZDiff < ZThreshold)
		{
			UGameplayStatics::ApplyDamage(
				actor,
				damage,
				player->GetInstigatorController(),
				player,
				UDamageType::StaticClass()
			);
		}
	}

	UGameplayStatics::GetAllActorsOfClass(player->GetWorld(), AEnemyNeutral::StaticClass(), DetactActors);

	for (AActor* actor : DetactActors) {
		if (!actor || actor == player) continue;

		FVector actorLocation = actor->GetActorLocation();
		float dist = FVector::DistXY(actorLocation, DamageOrigin);
		float ZDiff = FMath::Abs(actorLocation.Z - DamageOrigin.Z);

		if (dist <= DamageRadius && ZDiff < ZThreshold) {
			UGameplayStatics::ApplyDamage(
				actor,
				damage,
				player->GetInstigatorController(),
				player,
				UDamageType::StaticClass()
			);
		}
	}

	//UKismetSystemLibrary::DrawDebugCircle(
	//	player->GetWorld(),
	//	DamageOrigin,
	//	DamageRadius,
	//	50, // 세그먼트 수
	//	FColor::Yellow,
	//	5.f, // 지속 시간
	//	0.f, // 두께
	//	FVector::RightVector, // 법선 벡터 (Z축, XY 평면에 평행)
	//	FVector::ForwardVector // X축 (월드 X축)
	//);
}

void UPlayerAnimInstance::LerpPos()
{
	elapedTime += GetWorld()->GetDeltaSeconds();

	float alpha = FMath::Clamp (elapedTime / 0.28f, 0.f, 1.f);
	alpha = (alpha < 0.5f ? 
	(1 - FMath::Sqrt(1 - FMath::Pow(2 * alpha, 2))) / 2 
	: (FMath::Sqrt(1 - FMath::Pow(-2 * alpha + 2, 2)) + 1) / 2);

	FVector TargetPos = FVector(playerPos.X, playerPos.Y, playerPos.Z + 150.f);

	FVector newPos = FMath::Lerp(playerPos, TargetPos, alpha);

	player->SetActorLocation (newPos);

	if (alpha >= 1.f)
	{
		GetWorld()->GetTimerManager ().ClearTimer (TimerHandle);
		elapedTime = 0.f;
	}

}

void UPlayerAnimInstance::OnRep_AnimMainStateChanged()
{
	//AnimMainState = player->StateComp->GetMainState();
}

void UPlayerAnimInstance::OnRep_AnimWeaponTypeChanged()
{
	//AnimWeaponType = player->EquipComp->GetWeaponType();
}

void UPlayerAnimInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UPlayerAnimInstance, AnimMainState);
	DOREPLIFETIME(UPlayerAnimInstance, AnimWeaponType);
}
