// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BoxFighting2 : ModuleRules
{
	public BoxFighting2(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"BoxFighting2",
			"BoxFighting2/Variant_Platforming",
			"BoxFighting2/Variant_Platforming/Animation",
			"BoxFighting2/Variant_Combat",
			"BoxFighting2/Variant_Combat/AI",
			"BoxFighting2/Variant_Combat/Animation",
			"BoxFighting2/Variant_Combat/Gameplay",
			"BoxFighting2/Variant_Combat/Interfaces",
			"BoxFighting2/Variant_Combat/UI",
			"BoxFighting2/Variant_SideScrolling",
			"BoxFighting2/Variant_SideScrolling/AI",
			"BoxFighting2/Variant_SideScrolling/Gameplay",
			"BoxFighting2/Variant_SideScrolling/Interfaces",
			"BoxFighting2/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
