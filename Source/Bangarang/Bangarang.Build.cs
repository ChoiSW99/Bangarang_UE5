// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Bangarang : ModuleRules
{
	public Bangarang(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
	        "Core", "CoreUObject", "Engine", "InputCore", "NavigationSystem", "AIModule", 
	        "Niagara", "EnhancedInput", "UMG", "Slate", "SlateCore", "UnrealEd",
	        "OnlineSubsystem", "OnlineSubsystemSteam", "RenderCore"
        });
    }
}
