// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/FogOfWarTeamInfo.h"
#include "Game/TeamInfo.h"
#include "GameFramework/Actor.h"
#include "FogOfWarManager.generated.h"

class UCanvasRenderTarget2D;

UCLASS()
class BANGARANG_API AFogOfWarManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AFogOfWarManager();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

public:
	// TeamID로 팀의 RenderTarget을 꺼내온다
	TObjectPtr<UTextureRenderTarget2D> GetRenderTargetByTeamID(int teamID);

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FogOfWarManager")
	FVector PlaneSpawnLocation {0,0,0};
	
	void InitFogOfWar();
	void UpdateFogOfWar();

	
	void MakeTeamFogOfWarInfo(int32 teamID, FTeamInfo teamInfo);
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<int32, FTeamInfo> TeamInfoMap;

private:
	// 각 팀에서 사용할 FogOfWar 평면, 머티리얼, 렌더타겟 생성 및 초기화
	bool SetupTeamFogOfWar(FFogOfWarTeamInfo& fogOfWarInfo);
};
