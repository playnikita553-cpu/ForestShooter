// Copyright ForestShooter. Licensed under MIT.

using UnrealBuildTool;
using System.Collections.Generic;

public class ForestShooterEditorTarget : TargetRules
{
	public ForestShooterEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ForestShooter");
	}
}
