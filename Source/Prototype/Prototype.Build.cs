// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Prototype : ModuleRules
{
	public Prototype(ReadOnlyTargetRules Target) : base(Target)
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
            "PhysicsCore",
			"Niagara",
            "Slate",
            "MoviePlayer", 
            "LevelSequence",
            "MovieScene",
            "Slate",       
            "SlateCore",
 "GeometryCollectionEngine",
    "FieldSystemEngine",
    "Chaos",
    "RHI",
    "RenderCore"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Prototype",
			"Prototype/Variant_Horror",
			"Prototype/Variant_Horror/UI",
			"Prototype/Variant_Shooter",
			"Prototype/Variant_Shooter/AI",
			"Prototype/Variant_Shooter/UI",
			"Prototype/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
