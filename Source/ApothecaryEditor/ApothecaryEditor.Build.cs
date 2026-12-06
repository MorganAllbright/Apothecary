using UnrealBuildTool;

public class ApothecaryEditor : ModuleRules
{
    public ApothecaryEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "Apothecary"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Slate",
            "SlateCore",
            "PropertyEditor",
            "UnrealEd"
        });
    }
}
