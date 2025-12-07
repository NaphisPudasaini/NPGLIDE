// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class glide : ModuleRules
{
	public glide(ReadOnlyTargetRules Target) : base(Target)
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
			"glide",
			"glide/Variant_Platforming",
			"glide/Variant_Platforming/Animation",
			"glide/Variant_Combat",
			"glide/Variant_Combat/AI",
			"glide/Variant_Combat/Animation",
			"glide/Variant_Combat/Gameplay",
			"glide/Variant_Combat/Interfaces",
			"glide/Variant_Combat/UI",
			"glide/Variant_SideScrolling",
			"glide/Variant_SideScrolling/AI",
			"glide/Variant_SideScrolling/Gameplay",
			"glide/Variant_SideScrolling/Interfaces",
			"glide/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
