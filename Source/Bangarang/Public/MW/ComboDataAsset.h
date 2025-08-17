// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ComboDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UComboDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UComboDataAsset();

	UPROPERTY(EditAnywhere, Category = "Name")
	FString MontageSectionNameProfix;

	UPROPERTY(EditAnywhere, Category = "Name")
	int32 MaxComboCount;

	// 프레임의 기준 재생속도를 지정해, 정확한 타이밍에 체크가 발생하도록 설정
	UPROPERTY(EditAnywhere, Category = "Name")
	float FrameRate;

	//입력이 FrameRate보다 사전에 들어왔는지 검사하는 프레임 지정
	UPROPERTY(EditAnywhere, Category = "Name")
	TArray<float> EffectiveFrameCount;

	
};
