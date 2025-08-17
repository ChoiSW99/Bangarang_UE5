// Fill out your copyright notice in the Description page of Project Settings.


#include "MW/MW_Character.h"

#include "Bangarang.h"
#include "BangarangPlayerController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "MW/Components/StatusComponent.h"
#include "MW/Components/StateComponent.h"
#include "MW/Components/MoveComponent.h"
#include "../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputSubsystems.h"
#include "../../../../Plugins/EnhancedInput/Source/EnhancedInput/Public/EnhancedInputComponent.h"
#include "Components/MinimapComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "MW/Components/MontageComponent.h"
#include "MW/Components/EquipComponent.h"
#include "MW/Components/AttackComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "GameState/TeamBattleGameState.h"
#include "MW/Components/ComboAttackComponent.h"
#include "Net/UnrealNetwork.h"
#include "PlayerState/BangarangPlayerState.h"
#include "UI/OverheadHPWidget.h"
#include "MW/Weapon/ShotgunMagazineUI.h"

// Sets default values
AMW_Character::AMW_Character()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement (true);
	bAlwaysRelevant = true;

	GetCapsuleComponent ()->InitCapsuleSize (42.f, 96.f);

	//ī�޶� ȸ���� �÷��̾��� ȸ���� ������ ���� �ʵ��� �Ѵ�
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement ()->bOrientRotationToMovement = true;
	GetCharacterMovement ()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement ()->bConstrainToPlane = true;
	GetCharacterMovement ()->bSnapToPlaneAtStart = true;

	ConstructorHelpers::FObjectFinder<USkeletalMesh> TempMesh(TEXT("/Script/Engine.SkeletalMesh'/Game//Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny'"));
	if (TempMesh.Succeeded())
	{ 
		GetMesh ()->SetSkeletalMesh (TempMesh.Object);
		GetMesh ()->SetRelativeLocationAndRotation (FVector(0.f, 0.f, -90.f),FRotator(0.f, -90.f, 0.f));
	}

	SpringArmComp = CreateDefaultSubobject <USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment (RootComponent);
	SpringArmComp->SetUsingAbsoluteRotation (true); // ĳ���Ͱ� ȸ���ص� ���������� ȸ������ �ʰ�
	SpringArmComp->TargetArmLength = ArmLength;
	SpringArmComp->SetRelativeRotation (FRotator(-55.f, 0.f, 0.f));
	SpringArmComp->bDoCollisionTest = false;
	SpringArmComp->bEnableCameraLag = true;

	CameraComp = CreateDefaultSubobject <UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment (SpringArmComp);
	CameraComp->bUsePawnControlRotation = false;

	LeftHandCollision = CreateDefaultSubobject<USphereComponent>(TEXT("LeftHandCollision"));
	LeftHandCollision->SetSphereRadius (10.f);
	LeftHandCollision->AttachToComponent (GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName(TEXT("LNohandSocket")));
	LeftHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	LeftHandCollision->SetCollisionProfileName(FName("Weapon"));

	RightHandCollision = CreateDefaultSubobject<USphereComponent>(TEXT("RightHandCollision"));
	RightHandCollision->SetSphereRadius(10.f);
	RightHandCollision->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName(TEXT("RNohandSocket")));
	RightHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RightHandCollision->SetCollisionProfileName(FName("Weapon"));

	StateComp = CreateDefaultSubobject <UStateComponent>(TEXT("StateComp"));
	StatusComp = CreateDefaultSubobject<UStatusComponent> (TEXT("StatusComp"));
	MoveComp = CreateDefaultSubobject <UMoveComponent>(TEXT("MoveComp"));
	MontageComp = CreateDefaultSubobject <UMontageComponent>(TEXT("MontageComp"));
	EquipComp = CreateDefaultSubobject <UEquipComponent>(TEXT("EquipComp"));
	AttackComp = CreateDefaultSubobject <UAttackComponent>(TEXT("AttackComp"));
	ComboComp = CreateDefaultSubobject<UComboAttackComponent> (TEXT("ComboComp"));

	// �̴ϸ�
	SpringArmCompMinimap = CreateDefaultSubobject <USpringArmComponent>(TEXT("SpringArmCompMinimap"));
	SpringArmCompMinimap->SetupAttachment (RootComponent);
	SpringArmCompMinimap->SetUsingAbsoluteRotation (true); // ĳ���Ͱ� ȸ���ص� ���������� ȸ������ �ʰ�
	SpringArmCompMinimap->TargetArmLength = 1000.f;
	SpringArmCompMinimap->SetRelativeRotation (FRotator(-90.f, 0.f, 0.f));
	SpringArmCompMinimap->bDoCollisionTest = false;
	SpringArmCompMinimap->bEnableCameraLag = true;
	SpringArmCompMinimap->CameraLagSpeed = 50.f;
	
	MinimapComp = CreateDefaultSubobject<UMinimapComponent>(TEXT("MinimapComp"));
	MiniMapScene2D = CreateDefaultSubobject<USceneCaptureComponent2D> (TEXT("MinimapScene2D"));
	MiniMapScene2D->SetupAttachment(SpringArmCompMinimap);
	// MiniMapScene2D->SetUsingAbsoluteRotation(true);
	// MiniMapScene2D->SetRelativeLocationAndRotation(FVector(0, 0, 1000), FRotator(-90, 0, 0));
	MinimapComp->InitializeMinimap(MiniMapScene2D);

	// ü�¹�
	HPBarWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HPBarWidgetComp"));
	HPBarWidgetComp->SetIsReplicated(false);
	HPBarWidgetComp->SetupAttachment(RootComponent);
	HPBarWidgetComp->SetWidgetSpace(EWidgetSpace::World); // 우선 World로 그려야, 모든 클라에서 모든 HPBarWidget이 생성된다. 그 후에 Screen으로 바꿔준다!!
	//HPBarWidgetComp->SetDrawAtDesiredSize(true);
	HPBarWidgetComp->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	ConstructorHelpers::FClassFinder<UOverheadHPWidget> tempOverheadHPWidget (TEXT("/Game/SW/WBP/WBP_OverheadHPWidget.WBP_OverheadHPWidget_C"));
	if (tempOverheadHPWidget.Succeeded())
		OverheadHPWidgetClass = tempOverheadHPWidget.Class;

	ConstructorHelpers::FObjectFinder<UAnimMontage> tempMT_Die (TEXT("/Game/MW/Animations/Die/AM_Mouse_Die.AM_Mouse_Die"));
	if (tempOverheadHPWidget.Succeeded())
		MontageComp->MT_Die = tempMT_Die.Object; 
}

// Called when the game starts or when spawned
void AMW_Character::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* pc = Cast<APlayerController>(GetController ());
	if (pc)
	{
		auto* subsys = ULocalPlayer::GetSubsystem <UEnhancedInputLocalPlayerSubsystem>(pc->GetLocalPlayer ());
		if (subsys)
		{
			subsys->AddMappingContext(IMC_Player, 1);
		}
	}
	if (GEngine)
	{
		GEngine->bEnableOnScreenDebugMessages = true;
	}

	//if (!bEnemyAIPlayer)
	//{
		HPBarWidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
		HPBarWidgetComp->SetDrawAtDesiredSize(true);
		HPBarWidgetComp->SetWidgetClass(OverheadHPWidgetClass);
		HPBarWidgetComp->InitWidget();
		if (StatusComp)
		{
			StatusComp->OwnerCharacter = this;
			
			StatusComp->UpdateUI();
			// StatusComp의 BeginPlay는 character의 BeginPlay보다 늦게 호출된다.
			// 발생가능문제) 캐릭터가 아직 Controller를 Possess하지 않았음 / IsLocallyControlled()가 아직 정확하지 않음 / 복제된 Health 값이 아직 덜 도착했을 수 있음

		}
	//}
	
	if (HPBarWidgetComp)
	{
		if (UOverheadHPWidget* HPWidget = Cast<UOverheadHPWidget>(HPBarWidgetComp->GetUserWidgetObject()))
		{
			HPWidget->InitializeDivider(StatusComp);
		}
	}

	// GameState의 AlivePlayerArr에 추가해준다.
	GetWorld()->GetGameState<ATeamBattleGameState>()->AddToAlivePlayerArr(this);
}

// Called every frame
void AMW_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Green, FString::Printf(TEXT("WeaponType : %d"), (int32)EquipComp->GetWeaponType()));
	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Blue, FString::Printf(TEXT("IsEquip : %d"), EquipComp->GetIsEquip()));

}

void AMW_Character::BeginDestroy()
{
	if (GetWorld() && IsValid(GetWorld()))
	{
		GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	}
	StatusComp = nullptr;
	HPBarWidgetComp = nullptr;
	Super::BeginDestroy();
}


// Called to bind functionality to input
void AMW_Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	auto playerInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (playerInput)
	{
		MoveComp->SetupInputBinding (playerInput);
		EquipComp->SetupInputBinding (playerInput);
		AttackComp->SetupInputBinding (playerInput);
	}

}

float AMW_Character::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{ 
	StatusComp->Damage (DamageAmount);
	UE_LOG (LogTemp, Warning, TEXT("%s Now HP : %.2f"), *(this->GetName ()), StatusComp->GetNowHealth ());
	
	if (DamageCauser)
	{
		FVector HitLocation = DamageCauser->GetActorLocation();
		// MulticastPlayHitEffect(HitLocation); // TODO : VFX 처리
	}
	return DamageAmount;
}

void AMW_Character::Server_UsePotion_Implementation(float HealAmount) {
	if (!HasAuthority()) return;

	PRINTLOG(Log, TEXT("Player Healed"));
	StatusComp->HealSelf(HealAmount);
}

void AMW_Character::Server_OnEndAttack_Implementation()
{
	LeftHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RightHandCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackComp->HitActorSet.Empty();
}

void AMW_Character::OnRep_TeamID()
{
	PRINTLOG_CSW(Error, TEXT("==========="));
	PRINTLOG_CSW(Error, TEXT("TeamID = %d"), TeamID);
	PRINTLOG_CSW(Error, TEXT("==========="));
}

void AMW_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMW_Character, TeamID);
	DOREPLIFETIME(AMW_Character, StateComp);
	DOREPLIFETIME(AMW_Character, EquipComp);
}

