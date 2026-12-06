// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class ApothecaryTarget : TargetRules
{
	public ApothecaryTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;

        ExtraModuleNames.AddRange(new string[] { "Apothecary", "ApothecaryEditor" });
    }
}
