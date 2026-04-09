class Turrets_ConfigManager
{
    const protected static string PROFILE_DIR = "$profile:";
    const protected static string FOLDER_NAME = "AutomatedTurrets";
    const protected static string CONFIG_PATH = PROFILE_DIR + FOLDER_NAME + "\\AutomatedTurretsConfig.json";
    
    ref array<ref TurretConfig_Base> Turrets = new array<ref TurretConfig_Base>();

    void LoadConfig()
    {
        if(GetGame().IsServer())
        {
            if(EVG_OldConfigManager.CheckForOldConfig())
            {
                Print("[INFO] [Automated Turrets] Found OLD config.json. Converting it to new AutomatedTurretsConfig.json...");
                Turrets = EVG_OldConfigParser.ParseOldConfig();

                SaveConfig();
                Print("[INFO] [Automated Turrets] Converting to new AutomatedTurretsConfig.json finished.");
            }
            else
            {
                if(FileExist(CONFIG_PATH))
                {
                    Print("[INFO] [Automated Turrets] Found existing AutomatedTurretsConfig. Loading AutomatedTurretsConfig.json...");
                    JsonFileLoader<Turrets_ConfigManager>.JsonLoadFile(CONFIG_PATH, this);
                }
                else
                {
                    Print("[INFO] [Automated Turrets] No existing AutomatedTurretsConfig found. Creating Default AutomatedTurretsConfig...");
                    if(!FileExist(PROFILE_DIR + FOLDER_NAME)) { MakeDirectory(PROFILE_DIR + FOLDER_NAME); }

                    array<string> TargetsPlayers = new array<string>();
                    array<string> TargetsZombies = new array<string>();
                    array<string> TargetsAnimals = new array<string>();
                    array<string> TargetsVehicles = new array<string>();
                    
                    TargetsPlayers.Insert("76561198180634871");
                    TargetsZombies.Insert("REVERSE");
                    TargetsZombies.Insert("ZmbM_PatrolNormal_Summer");
                    TargetsZombies.Insert("ZmbM_NBC_Grey");
                    TargetsZombies.Insert("ZmbF_PoliceWomanNormal");
                    TargetsAnimals.Insert("NONE");
                    TargetsVehicles.Insert("ALL");

                    Turrets.Insert(new TurretConfig_Base("M60_Turret_Bottom_1000HP", "1234 123 1234", "0 0 0", 50, "Bullet_556x45", 650, 80, false, true, 45, true, 3600, TargetsPlayers, TargetsZombies, TargetsAnimals, TargetsVehicles));
                    Turrets.Insert(new TurretConfig_Base("M134_Turret_Bottom_5000HP", "1234 123 1234", "0 0 0", 75, "Bullet_556x45", 6000, 25, false, false, 0, true, 60, TargetsPlayers, TargetsZombies, TargetsAnimals, TargetsVehicles));
                    Turrets.Insert(new TurretConfig_Base("M2_Turret_Top_10000HP", "1234 123 1234", "0 0 0", 150, "Bullet_308Win", 30, 100, true, true, 125, false, 0, TargetsPlayers, TargetsZombies, TargetsAnimals, TargetsVehicles));

                    SaveConfig();
                }
            }
        }
    }

    protected void SaveConfig() { JsonFileLoader<Turrets_ConfigManager>.JsonSaveFile(CONFIG_PATH, this); }
}

static ref Turrets_ConfigManager evg_Turrets_ConfigManager;
static Turrets_ConfigManager GetTurretsServerConfig()
{
    if(!evg_Turrets_ConfigManager)
    {
        evg_Turrets_ConfigManager = new Turrets_ConfigManager();
        if(GetGame().IsServer()) { evg_Turrets_ConfigManager.LoadConfig(); }
    }

    return evg_Turrets_ConfigManager;
}