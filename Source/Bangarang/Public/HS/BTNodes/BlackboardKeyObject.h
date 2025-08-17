// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BlackboardKeyObject.generated.h"

/**
 * Blackboard에서 접근할 수 없는 TArray 등을 사용하기 위한 UObject
 * 데이터 컨테이너 역할만 하고 따로 .cpp 파일은 없음
 */
UCLASS()
class BANGARANG_API UBlackboardKeyObject : public UObject
{
	GENERATED_BODY()
	
public:
	// 주변 탐색에서 검출된 actor들을 담는 배열
	TArray<AActor*> TargetActors;

	// 경로 탐색에서 만들어낸 경로를 담는 배열
	TArray<FVector> MovePaths;
};
