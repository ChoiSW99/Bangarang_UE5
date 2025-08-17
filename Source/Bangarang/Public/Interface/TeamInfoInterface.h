// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/TeamInfo.h"
#include "UObject/Interface.h"
#include "TeamInfoInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UTeamInfoInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * TeamInfo를 사용하는 GameState에서 구현 
 */
class BANGARANG_API ITeamInfoInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual TArray<FTeamInfo>& GetTeamInfos() = 0;
	virtual FMemberInfo RemoveMemberFromTeam(int32 prevTeamID, const FUniqueNetIdRepl& uniqueNetID) = 0;
	virtual void MigrateMemberToTeam(int32 newTeamID, FMemberInfo& member) = 0;
};
