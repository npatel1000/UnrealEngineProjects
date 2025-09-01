// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class VolumeImporterPlugin : ModuleRules
{
	public VolumeImporterPlugin(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(
			new string[] { });

		PrivateIncludePaths.AddRange(
			new string[] { });

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"UnrealEd"
			});

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				"UnrealEd",
				"AssetTools"
			});

		DynamicallyLoadedModuleNames.AddRange(
			new string[] { });
	}
}
