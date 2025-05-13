// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Rendu_CPP_BP : ModuleRules
{
	public Rendu_CPP_BP(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
