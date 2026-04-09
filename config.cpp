class CfgPatches
{
	class evg_turrets_Scripts
	{
		units[]={};
		weapons[]={};
		requiredAddons[]=
		{
			"DZ_Data",
			"evg_turrets"
		};
	};
};
class CfgMods
{
	class evg_turrets_Scripts
	{
		dir="evg_turrets_Scripts";
		picture="";
		action="";
		hideName=0;
		hidePicture=1;
		name="Automated Turrets";
		credits="Evgeny__N";
		author="Evgeny__N";
		authorID="76561198180634871";
		version="2.0.2";
		storageVersion=1;
		extra=0;
		type="mod";
		defines[]=
		{
			"EVG_AUTOMATED_TURRETS"
		};
		dependencies[]=
		{
			"Game",
			"World",
			"Mission"
		};
		class defs
		{
			class gameScriptModule
			{
				value="";
				files[]=
				{
					"evg_turrets_Scripts/Scripts/3_Game"
				};
			};
			class worldScriptModule
			{
				value="";
				files[]=
				{
					"evg_turrets_Scripts/Scripts/4_World"
				};
			};
			class missionScriptModule
			{
				value="";
				files[]=
				{
					"evg_turrets_Scripts/Scripts/5_Mission"
				};
			};
		};
	};
};
