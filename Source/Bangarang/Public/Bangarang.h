// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

DECLARE_LOG_CATEGORY_EXTERN(LogBangarang, Log, All);

#define LOCAL_ROLE (UEnum::GetValueAsString<ENetRole>(GetLocalRole()))
#define REMOTE_ROLE (UEnum::GetValueAsString<ENetRole>(GetRemoteRole()))
#define NETMODE (GetWorld()->GetNetMode() == ENetMode::NM_Client ? TEXT("CLIENT") : GetWorld()->GetNetMode() == NM_Standalone ? TEXT("Standalone") : TEXT("Server"))
#define CALLINFO (FString(__FUNCTION__) + TEXT("( ") + FString::FromInt(__LINE__) + TEXT(" )"))

// NetMode, 소스 라인번호, 로그 내용 출력
#define PRINTLOG(Verbosity, fmt, ...) UE_LOG(LogBangarang, Verbosity, TEXT("[%s]%s : %s"), NETMODE, *CALLINFO, *FString::Printf(fmt, ##__VA_ARGS__));

// 함수명, 라인 번호, 로그 내용 출력
#define PRINTWARNING(fmt, ...) UE_LOG(LogBangarang, Warning, TEXT("[%s]: %s"), *FString(__FUNCTION__), *FString::Printf(fmt, ##__VA_ARGS__))
#define PRINTERROR(fmt, ...) UE_LOG(LogBangarang, Error, TEXT("[%s] (%d): %s"), *FString(__FUNCTION__), __LINE__, *FString::Printf(fmt, ##__VA_ARGS__))
#define PRINTFATALLOG(fmt, ...) UE_LOG(LogBangarang, Fatal, TEXT("ERROR: [%s] (%d): %s"), *FString(__FUNCTION__), __LINE__, *FString::Printf(fmt, ##__VA_ARGS__))

// Screen 로그
// LOG를 직접 찍는 매크로
#define	LOG_SCREEN(fmt, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT(fmt), ##__VA_ARGS__))
// 위의 함수에 시간을 넣는 매크로.
#define	LOG_SCREEN_T(Time, fmt, ...) GEngine->AddOnScreenDebugMessage(-1, Time, FColor::Red, FString::Printf(TEXT(fmt), ##__VA_ARGS__))
// Screen에다가 LOG를 직접 찍는 매크로, 인덱스, 색 추가
#define	LOG_SCREEN_IDX(idx, color, fmt, ...) GEngine->AddOnScreenDebugMessage(idx, 5.f, color, FString::Printf(TEXT(fmt), ##__VA_ARGS__))

DECLARE_LOG_CATEGORY_EXTERN(LogCSW, Log, All);
#define PRINTLOG_CSW(Verbosity, fmt, ...) UE_LOG(LogCSW, Verbosity, TEXT("& [%s]%s : %s"), NETMODE, *CALLINFO, *FString::Printf(fmt, ##__VA_ARGS__));

DECLARE_LOG_CATEGORY_EXTERN(LogCSW_Level, Log, All);
#define PRINTLOG_CSW_Level(Verbosity, fmt, ...) UE_LOG(LogCSW, Verbosity, TEXT("& [%s]%s : %s"), NETMODE, *CALLINFO, *FString::Printf(fmt, ##__VA_ARGS__));
