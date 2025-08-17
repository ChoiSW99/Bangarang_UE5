// Fill out your copyright notice in the Description page of Project Settings.


#include "FogOfWar/FogOfWarVisionComponent.h"

#include "Bangarang.h"
#include "FogOfWar/FogOfWarManager.h"
#include "FogOfWar/FogOfWarPlane.h"
#include "GameMode/TeamBattleGameMode.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetRenderingLibrary.h"

UFogOfWarVisionComponent::UFogOfWarVisionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
	static ConstructorHelpers::FObjectFinder<UMaterial> FogOfWarVisionMaterial (TEXT("/Game/SW/FogOfWar/M_FogOfWarVision.M_FogOfWarVision"));
	if (!FogOfWarVisionMaterial.Succeeded())
		PRINTLOG(Warning, TEXT("FObjectFinder Failed ) !FogOfWarVisionMaterial.Succeeded()"))
	M_FogOfWarVision = FogOfWarVisionMaterial.Object;
}

// void UFogOfWarVisionComponent::InitializeComponent()
// {
// 	Super::InitializeComponent();
// }

void UFogOfWarVisionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// if (!OwnerCharacter)
	// {
	// 	OwnerCharacter = CastChecked<ACharacter>(GetOwner());
	// 	return;
	// }

	FVector2D uv (0, 0);
	bool bFoundUV = FindCollisionUV(uv);
	if (bFoundUV)
	{
		PRINTLOG(Log, TEXT("Found UV: %f %f"), uv.X, uv.Y);
		
		ForwardDirection = OwnerCharacter->GetActorForwardVector();
		
		UpdateFogOfWarVision(uv);
	}
}

void UFogOfWarVisionComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner())
		OwnerCharacter = CastChecked<ACharacter>(GetOwner());

	FindFogOfWarPlane();

	CalculateFogOfWarPlaneSize();

	SetupMaterial();
}

// ------------------------------

bool UFogOfWarVisionComponent::FindFogOfWarPlane()
{
	AActor* plane = UGameplayStatics::GetActorOfClass(GetWorld(), AFogOfWarPlane::StaticClass());
	if (!plane)
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed ) UGameplayStatics::GetActorOfClass(GetWorld(), AFogOfWarPlane::StaticClass())"));
		return false;
	}
	
	FogOfWarPlane = Cast<AFogOfWarPlane>(plane);
	if (!FogOfWarPlane)
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed ) Cast<AFogOfWarPlane>(plane)"));
		return false;
	}
	return true;
}

void UFogOfWarVisionComponent::CalculateFogOfWarPlaneSize()
{
	auto planeMesh = FogOfWarPlane->PlaneMesh;
	if (!planeMesh)
	{
		PRINTLOG(Warning, TEXT("Failed ) planeMesh"));
		return;
	}
	FogOfWarPlaneSize = planeMesh->GetStaticMesh()->GetBoundingBox().GetSize()
						* FogOfWarPlane->GetActorScale3D();
}

void UFogOfWarVisionComponent::SetupMaterial()
{
	auto world = GetWorld()->GetAuthGameMode();
	if (!world)
	{
		PRINTLOG(Warning, TEXT("Failed ) world"));
		return;
	}
	auto battleGM = Cast<ATeamBattleGameMode>(world);
	if (!battleGM || !battleGM->FogOfWarManager)
	{
		PRINTLOG(Warning, TEXT("Failed ) battleGM or FogOfWarManager"));
		return;
	}
	// 팀ID로 렌더 타겟 가져오기
	if (!RenderTarget)
		RenderTarget = battleGM->FogOfWarManager->GetRenderTargetByTeamID(0).Get(); // Cast<TeamABattlePlayerState>(OwnerCharacter->GetPlayerState())
	
	
	//RenderTarget = battleGM->FogOfWarManager->GetRenderTargetByTeamID(PlayerState->GetTeamID());
	if (!RenderTarget)
	{
		PRINTLOG(Warning, TEXT("Failed ) RenderTarget"));
		return;
	}

	// 초기 클리어 (검은색으로)
	UKismetRenderingLibrary::ClearRenderTarget2D(GetWorld(), RenderTarget, FLinearColor::Black);

	// FogOfWarPlane에 0번 머티리얼을 만들어서 넣어주기 -> 게임모드의 FogOfWarManager로 옮김
	/*UMaterialInstanceDynamic* fogOfWarPlaneMat0 = FogOfWarPlane->PlaneMesh->CreateAndSetMaterialInstanceDynamic(0);
	if (fogOfWarPlaneMat0)
	{
		fogOfWarPlaneMat0->SetTextureParameterValue(FName("RenderTarget"), RenderTarget);
	}*/
	
	MI_FogOfWarVision = UMaterialInstanceDynamic::Create(M_FogOfWarVision, this);
	if (MI_FogOfWarVision)
	{
		MI_FogOfWarVision->SetScalarParameterValue(FName("SightAngle"), SightAngle);
		MI_FogOfWarVision->SetScalarParameterValue(FName("SightDistance"), SightDistance/FogOfWarPlaneSize.X);
		MI_FogOfWarVision->SetScalarParameterValue(FName("SphereRadius"), SightSphereRadius/FogOfWarPlaneSize.X);
	}
}

bool UFogOfWarVisionComponent::FindCollisionUV(FVector2D& UV) const
{
	FVector ownerLocation = OwnerCharacter->GetActorLocation();
	FHitResult hitResult;
	FCollisionQueryParams params;
	params.AddIgnoredActor(OwnerCharacter);
	params.bTraceComplex = true;
	params.bReturnFaceIndex = true;
	FVector startLocation = ownerLocation + FVector(0, 0, 500);
	FVector endLocation = ownerLocation + FVector(0, 0, -500);

	//DrawDebugLine(GetWorld(), startLocation, endLocation, FColor::Red, false, 1, 0, 0);
	
	bool bHit = GetWorld()->LineTraceSingleByChannel(hitResult, startLocation, endLocation, TraceChannels, params);
	if (!bHit)
	{
		PRINTLOG(Warning, TEXT("Failed ) bHit == false"));
		return false;
	}

	//UE_LOG(LogTemp, Log, TEXT("Hit Component: %s"), *GetNameSafe(hitResult.Component.Get()));
	bool bFindUV = UGameplayStatics::FindCollisionUV(hitResult, 0, UV);
	if (!bFindUV)
	{
		PRINTLOG(Warning, TEXT("Failed ) bFindUV == false"));
		return false;
	}
	
	return true;
}
void UFogOfWarVisionComponent::UpdateFogOfWarVision(FVector2D uv)
{
	// TODO : 모든 팀원의 시야가 그려지도록 해야한다. 
	MI_FogOfWarVision->SetVectorParameterValue(FName("CenterPosition"), FVector(uv.X, uv.Y, 0));
	MI_FogOfWarVision->SetVectorParameterValue(FName("ForwardDirection"), ForwardDirection);
		
	/*UKismetRenderingLibrary::ClearRenderTarget2D(GetWorld(), RenderTarget, ClearColor);*/
	
	UKismetRenderingLibrary::DrawMaterialToRenderTarget(GetWorld(), RenderTarget, MI_FogOfWarVision);
}
