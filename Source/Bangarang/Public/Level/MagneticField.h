// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MagneticField.generated.h"

class UDecalComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFieldUpdate);

UCLASS()
class BANGARANG_API AMagneticField : public AActor
{
	GENERATED_BODY()
	
public:	
	AMagneticField();
	virtual void Tick(float DeltaTime) override;

	FOnFieldUpdate onFieldUpdate;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "MagneticField")
	TObjectPtr<UMaterialInterface> DefaultDecalMaterial;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MagneticField")
	bool bDrawDebug {false};
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "MagneticField")
	float FieldCylinderZScale {20.f};

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> CylinderDynMat;
	
	float InitialRadius {0.f};
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MagneticField")
	float InitialUTiling {12.f};
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MagneticField")
	float InitialVTiling {2.f};

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

	
	// 데칼 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "MagneticField")
	TObjectPtr<UDecalComponent> MagneticFieldDecal;

	// 동적 머티리얼 인스턴스
	UPROPERTY(VisibleAnywhere, Category = "MagneticField")
	TObjectPtr<UMaterialInstanceDynamic> MagneticFieldDecalMat;
	UPROPERTY(EditAnywhere, Category = "MagneticField")
	float CurrentEdgeThickness {20.f};
	UPROPERTY(EditAnywhere, Category = "MagneticField")
	float TargetEdgeThickness {20.f};

	// 데칼 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "MagneticField")
	TObjectPtr<UStaticMeshComponent> FieldCylinder;

public:
	void UpdateTarget(float newRadius, FVector newCenter);
	void StartShrink(float Duration);

protected:
	void UpdateMagneticField();
	void UpdateFieldCylinder();
	
	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	float CurrentRadius = 10000.f; // 월드 단위 (m)
	
	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	FVector CurrentCenter = FVector::ZeroVector;

	UPROPERTY(ReplicatedUsing = OnRep_TargetRadius, EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	float TargetRadius = CurrentRadius;
	UFUNCTION()
	void OnRep_TargetRadius();
	
	UPROPERTY(ReplicatedUsing = OnRep_TargetCenter, EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	FVector TargetCenter = FVector::ZeroVector;
	UFUNCTION()
	void OnRep_TargetCenter();
	
	UPROPERTY(Replicated, EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	bool bIsShrinking = false;
	
	UPROPERTY(EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	float ShrinkDuration = 20.f;
	
	UPROPERTY(EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	float ShrinkElapsedTime = 0.f;

	UPROPERTY(EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	float StartRadius = CurrentRadius;
	
	UPROPERTY(EditAnywhere, Category = "MagneticField", meta = (AllowPrivateAccess = "true"))
	FVector StartCenter = FVector::ZeroVector;

public:
	FORCEINLINE float GetCurrentRadius() const { return CurrentRadius; }
	FORCEINLINE FVector GetCurrentCenter() const { return CurrentCenter; }

// ------- 맵 요소 제거 ------------

protected:
	
	FTimerHandle MapElementDestroyTimerHandle;

	UPROPERTY(EditAnywhere, Category = "MeshDestroy")
	int32 MaxMapElementDestoryPerUpdate {30}; // 한 배치당 최대 제거 수

	UPROPERTY(EditAnywhere, Category = "MeshDestroy")
	float MapElementDestoryInterval {0.1f}; // Cull 주기

	void StartStaticMeshActorDestroy();
	void StopStaticMeshActorDestroy();
	void StaticMeshActorDestroy();
};