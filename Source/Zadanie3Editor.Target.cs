using UnrealBuildTool;
using System.Collections.Generic;

public class Zadanie3EditorTarget : TargetRules
{
	public Zadanie3EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("Zadanie3");
	}
}
