using UnrealBuildTool;
using System.Collections.Generic;

public class Zadanie3Target : TargetRules
{
	public Zadanie3Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("Zadanie3");
	}
}
