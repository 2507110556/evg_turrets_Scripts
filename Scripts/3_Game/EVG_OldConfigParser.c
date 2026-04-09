class EVG_OldConfigManager
{
    const protected static string PROFILE_DIR = "$profile:";
	const protected static string FOLDER_NAME = "AutomatedTurrets";
	const protected static string CONFIG_PATH = PROFILE_DIR + FOLDER_NAME + "\\config.json";

    ref array<ref OLD_Turret_Base> TurretBase = new array<ref OLD_Turret_Base>();

    void LoadConfig()
    {
        if(FileExist(CONFIG_PATH)) { JsonFileLoader<EVG_OldConfigManager>.JsonLoadFile(CONFIG_PATH, this); }
    }

    void RenameOldConfig()
    {
        if(FileExist(CONFIG_PATH))
        {
            CopyFile(CONFIG_PATH, EVG_OldConfigParser.OLDCONFIG_PATH);
            DeleteFile(CONFIG_PATH);
        }
    }

    static bool CheckForOldConfig()
    {
        if(FileExist(CONFIG_PATH)) { return true; }

        return false;
    }
}

class EVG_OldConfigParser
{
    const protected static string PROFILE_DIR = "$profile:";
	const protected static string FOLDER_NAME = "AutomatedTurrets";
    const static string OLDCONFIG_PATH = PROFILE_DIR + FOLDER_NAME + "\\config.old";

    static array<ref TurretConfig_Base> ParseOldConfig()
    {
        array<ref TurretConfig_Base> newConfigManagerData = new array<ref TurretConfig_Base>();
        EVG_OldConfigManager oldConfigManager = new EVG_OldConfigManager();
        oldConfigManager.LoadConfig();

        array<string> TargetsVehicles = new array<string>();
        TargetsVehicles.Insert("NONE");

        foreach(OLD_Turret_Base oldTurretBase : oldConfigManager.TurretBase)
        {
            newConfigManagerData.Insert(new TurretConfig_Base(GetNewTurretClassName(oldTurretBase.GetClassName()), GetNewTurretPosition(oldTurretBase.GetClassName(), oldTurretBase.GetTurretPosition()), oldTurretBase.GetTurretDirection(), oldTurretBase.GetGuardRadius(), oldTurretBase.GetAmmoClassName(), oldTurretBase.GetShootingRPM(), oldTurretBase.GetTurretHitChance(), oldTurretBase.GetUseExplosiveRounds(), oldTurretBase.GetCanUseIdleState(), oldTurretBase.GetIdleAngle(), oldTurretBase.GetCanBeDestroyed(), oldTurretBase.GetTimeToRespawn(), oldTurretBase.GetTargetsPlayers(), oldTurretBase.GetTargetsZombies(), oldTurretBase.GetTargetsAnimals(), TargetsVehicles));
        }

        oldConfigManager.RenameOldConfig();

        return newConfigManagerData;
    }

    static vector GetNewTurretPosition(string oldClassName, vector oldPosition)
    {
        switch(oldClassName)
        {
            case "land_evg_turret1_bot_1000HP":
            case "land_evg_turret1_bot_5000HP":
            case "land_evg_turret1_bot_10000HP":
                return oldPosition - Vector(0.005371, -0.000742, 0.008056); // 0.005371 ; -0.000742 ; 0.008056
            
            case "land_evg_turret1_top_1000HP":
            case "land_evg_turret1_top_5000HP":
            case "land_evg_turret1_top_10000HP":
                return oldPosition - Vector(0.002197, -0.726347, -0.12207);  // 0.002197 ; -0.726347 ; -0.12207

            case "land_evg_turret2_bot_1000HP":
            case "land_evg_turret2_bot_5000HP":
            case "land_evg_turret2_bot_10000HP":
                return oldPosition - Vector(0.001343, -0.4819, -0.207031);  // 0.001343 ; -0.4819 ; -0.207031

            case "land_evg_turret2_top_1000HP":
            case "land_evg_turret2_top_5000HP":
            case "land_evg_turret2_top_10000HP":
                return oldPosition - Vector(0.004882, -0.725842, -0.202392);  // 0.004882 ; -0.725842 ; -0.202392

            case "land_evg_turret3_bot_1000HP":
            case "land_evg_turret3_bot_5000HP":
            case "land_evg_turret3_bot_10000HP":
                return oldPosition - Vector(-0.000854, -0.481718, -0.111817);  // -0.000854 ; -0.481718 ; -0.111817

            case "land_evg_turret3_top_1000HP":
            case "land_evg_turret3_top_5000HP":
            case "land_evg_turret3_top_10000HP":
                return oldPosition - Vector(-0.002075, -0.72543, -0.117675);  // -0.002075 ; -0.72543 ; -0.117675
        }

        return oldPosition;
    }

    static string GetNewTurretClassName(string oldClassName)
    {
        switch(oldClassName)
        {
            case "land_evg_turret1_bot_1000HP": return "M60_Turret_Bottom_1000HP";
            case "land_evg_turret1_bot_5000HP": return "M60_Turret_Bottom_5000HP";
            case "land_evg_turret1_bot_10000HP": return "M60_Turret_Bottom_10000HP";
            
            case "land_evg_turret1_top_1000HP": return "M60_Turret_Top_1000HP";
            case "land_evg_turret1_top_5000HP": return "M60_Turret_Top_5000HP";
            case "land_evg_turret1_top_10000HP": return "M60_Turret_Top_10000HP";

            case "land_evg_turret2_bot_1000HP": return "M134_Turret_Bottom_1000HP";
            case "land_evg_turret2_bot_5000HP": return "M134_Turret_Bottom_5000HP";
            case "land_evg_turret2_bot_10000HP": return "M134_Turret_Bottom_10000HP";

            case "land_evg_turret2_top_1000HP": return "M134_Turret_Top_1000HP";
            case "land_evg_turret2_top_5000HP": return "M134_Turret_Top_5000HP";
            case "land_evg_turret2_top_10000HP": return "M134_Turret_Top_10000HP";

            case "land_evg_turret3_bot_1000HP": return "M2_Turret_Bottom_1000HP";
            case "land_evg_turret3_bot_5000HP": return "M2_Turret_Bottom_5000HP";
            case "land_evg_turret3_bot_10000HP": return "M2_Turret_Bottom_10000HP";

            case "land_evg_turret3_top_1000HP": return "M2_Turret_Top_1000HP";
            case "land_evg_turret3_top_5000HP": return "M2_Turret_Top_5000HP";
            case "land_evg_turret3_top_10000HP": return "M2_Turret_Top_10000HP";
        }

        return oldClassName;
    }
}