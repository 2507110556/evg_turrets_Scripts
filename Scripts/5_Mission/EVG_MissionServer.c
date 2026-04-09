modded class MissionServer extends MissionBase
{
    override void OnMissionStart()
	{
        super.OnMissionStart();

        SpawnTurrets();
    }

    protected void SpawnTurrets()
    {
        Print("[INFO] [Automated Turrets] Starting Turrets Spawning...");
        foreach(TurretConfig_Base turretBase : GetTurretsServerConfig().Turrets)
        {
            Turret_Base turret = Turret_Base.Cast(GetGame().CreateObjectEx(turretBase.GetTurretClassName(), turretBase.GetTurretPosition(), ECE_PLACE_ON_SURFACE));
            if(!turret)
            {
                Print("[ERROR] [Automated Turrets] FAILED to spawn Turret.");
                continue;
            }

            turret.SetPosition(turretBase.GetTurretPosition());
            turret.SetOrientation(turretBase.GetTurretRotation());

            turret.SetBulletClassName(turretBase.GetTurretAmmoClassName());

            turret.SetShootingRPM(turretBase.GetTurretShootingRPM());
            turret.SetHitChance(turretBase.GetTurretHitChance());

            turret.SetGuardRadius(turretBase.GetTurretGuardRadius());
            turret.SetMaxIdleAngle(turretBase.GetTurretMaxIdleAngle());

            turret.SetCanIdle(turretBase.GetTurretCanIdle());
            turret.SetExplosiveAmmo(turretBase.GetTurretExplosiveRounds());

            if(turretBase.GetTurretCanBeDestroyed()) { turret.SetTimeToRespawn(turretBase.GetTurretTimeToRespawn()); }
            else { turret.SetAllowDamage(false); }

            turret.SetPlayersTargetsList(turretBase.GetTurretTargetsPlayers());
            turret.SetZombiesTargetsList(turretBase.GetTurretTargetsZombies());
            turret.SetAnimalsTargetsList(turretBase.GetTurretTargetsAnimals());
            turret.SetVehiclesTargetsList(turretBase.GetTurretTargetsVehicles());

            turret.TurretTriggerInit();
            turret.Update();
        }

        Print("[INFO] [Automated Turrets] Turrets Spawning finished.");
    }
}