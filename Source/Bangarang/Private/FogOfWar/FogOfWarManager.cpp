// Fill out your copyright notice in the Description page of Project Settings.


#include "FogOfWar/FogOfWarManager.h"

#include "Bangarang.h"
#include "Engine/CanvasRenderTarget2D.h"
#include "FogOfWar/FogOfWarPlane.h"
#include "Kismet/KismetRenderingLibrary.h"

// Sets default values
AFogOfWarManager::AFogOfWarManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFogOfWarManager::BeginPlay()
{
	Super::BeginPlay();
	InitFogOfWar();
}

void AFogOfWarManager::InitFogOfWar()
{
}

// Called every frame
void AFogOfWarManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateFogOfWar();
}


void AFogOfWarManager::UpdateFogOfWar()
{
}

bool AFogOfWarManager::SetupTeamFogOfWar(FFogOfWarTeamInfo& fogOfWarInfo)
{
	 // 평면 생성
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AFogOfWarPlane* FogOfWarPlane = GetWorld()->SpawnActor<AFogOfWarPlane>(PlaneSpawnLocation, FRotator(0), spawnParams);

	fogOfWarInfo.Plane = FogOfWarPlane;
	fogOfWarInfo.PlaneSize = FogOfWarPlane->PlaneMesh->GetStaticMesh()->GetBoundingBox().GetSize()
								* FogOfWarPlane->GetActorScale3D();
	
	 // 렌더타겟 생성
	UCanvasRenderTarget2D* RenderTarget = UCanvasRenderTarget2D::CreateCanvasRenderTarget2D(GetWorld(), UCanvasRenderTarget2D::StaticClass(),
			1024, 1024);
	if (!RenderTarget)
	{
		PRINTLOG(Warning, TEXT("Failed ) RenderTarget"));
		return false;
	}
	fogOfWarInfo.RenderTarget = RenderTarget;
	 // 렌더타겟 Clear
	UKismetRenderingLibrary::ClearRenderTarget2D(GetWorld(), RenderTarget, FLinearColor::Black);
	
	 // 머티리얼 생성
	UMaterialInstanceDynamic* fogOfWarPlaneMat0 = FogOfWarPlane->PlaneMesh->CreateAndSetMaterialInstanceDynamic(0);
	if (!fogOfWarPlaneMat0)
	{
		PRINTLOG(Warning, TEXT("Failed ) fogOfWarPlaneMat0"));
		return false;
	}
	// 머티리얼의 RenderTarget 파라미터 설정
	fogOfWarPlaneMat0->SetTextureParameterValue(FName("RenderTarget"), RenderTarget);
	return true;
}

void AFogOfWarManager::MakeTeamFogOfWarInfo(int32 teamID, FTeamInfo teamInfo)
{
	SetupTeamFogOfWar(teamInfo.FogOfWarInfo);
	TeamInfoMap.Add(teamID, teamInfo);
}

TObjectPtr<UTextureRenderTarget2D> AFogOfWarManager::GetRenderTargetByTeamID(int teamID)
{
	return TeamInfoMap[teamID].FogOfWarInfo.RenderTarget.Get();
}
