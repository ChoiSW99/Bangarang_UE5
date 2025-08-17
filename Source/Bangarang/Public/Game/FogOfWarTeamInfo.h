#pragma once

#include "CoreMinimal.h"

#include "FogOfWarTeamInfo.generated.h"

class AFogOfWarPlane;

USTRUCT(BlueprintType)
struct FFogOfWarTeamInfo
{
	GENERATED_BODY()

	// 팀이 공유 사용할 FogOfWarPlane
	// 외부에서 스폰, 제거되고 이 구조체 내에서 생명주기를 다루면 안되기에 WeakPtr사용 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, category = "FogOfWarInfo")
	TWeakObjectPtr<AFogOfWarPlane> Plane;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, category = "FogOfWarInfo")
	FVector PlaneSize {1,1,1}; 

	// 팀이 공유 사용할 RenderTarget
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, category = "FogOfWarInfo")
	TWeakObjectPtr<UTextureRenderTarget2D> RenderTarget; // 

	// 팀이 공유 사용할 Material
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, category = "FogOfWarInfo")
	TWeakObjectPtr<UMaterialInstanceDynamic> Material;	
};
