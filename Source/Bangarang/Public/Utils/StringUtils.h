// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "StringUtils.generated.h"

/**
 * 
 */
UCLASS()
class BANGARANG_API UStringUtils : public UObject
{
	GENERATED_BODY()

public:	 /* 다국어 인코딩 */
	static FString StringBase64Encode(const FString& str);
	static FString StringBase64Decode(const FString& str);

};
