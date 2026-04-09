class TurretConfig_Base
{
    protected string m_sTurretClassName;

    protected vector m_vTurretPosition;
    protected vector m_vTurretRotation;

    protected float m_fTurretGuardRadius;
    protected string m_sTurretAmmoClassName;
    protected int m_nTurretShootingRPM;
    protected int m_nTurretHitChance;
    protected bool m_bTurretExplosiveRounds;

    protected bool m_bTurretCanIdle;
    protected float m_fTurretMaxIdleAngle;

    protected bool m_bTurretCanBeDestroyed;
    protected int m_nTurretTimeToRespawn;

    protected ref array<string> m_aTurretTargetsPlayers;
    protected ref array<string> m_aTurretTargetsZombies;
    protected ref array<string> m_aTurretTargetsAnimals;
    protected ref array<string> m_aTurretTargetsVehicles;

    void TurretConfig_Base(string turretClassName, vector turretPosition, vector turretRotation, float turretGuardRadius, string turretAmmoClassName, int turretShootingRPM, int turretHitChance, bool turretExplosiveRounds, bool turretCanIdle, float turretMaxIdleAngle, bool turretCanBeDestroyed, int turretTimeToRespawn, array<string> turretTargetsPlayers, array<string> turretTargetsZombies, array<string> turretTargetsAnimals, array<string> turretTargetsVehicles)
    {
        m_sTurretClassName = turretClassName;

        m_vTurretPosition = turretPosition;
        m_vTurretRotation = turretRotation;

        m_fTurretGuardRadius = turretGuardRadius;
        m_sTurretAmmoClassName = turretAmmoClassName;
        m_nTurretShootingRPM = turretShootingRPM;
        m_nTurretHitChance = turretHitChance;
        m_bTurretExplosiveRounds = turretExplosiveRounds;

        m_bTurretCanIdle = turretCanIdle;
        m_fTurretMaxIdleAngle = turretMaxIdleAngle;

        m_bTurretCanBeDestroyed = turretCanBeDestroyed;
        m_nTurretTimeToRespawn = turretTimeToRespawn;

        m_aTurretTargetsPlayers = turretTargetsPlayers;
        m_aTurretTargetsZombies = turretTargetsZombies;
        m_aTurretTargetsAnimals = turretTargetsAnimals;
        m_aTurretTargetsVehicles = turretTargetsVehicles;
    }

    string GetTurretClassName() { return m_sTurretClassName; }
    
    vector GetTurretPosition() { return m_vTurretPosition; }
    vector GetTurretRotation() { return m_vTurretRotation; }

    float GetTurretGuardRadius() { return m_fTurretGuardRadius; }
    string GetTurretAmmoClassName() { return m_sTurretAmmoClassName; }
    int GetTurretShootingRPM() { return m_nTurretShootingRPM; }
    int GetTurretHitChance() { return m_nTurretHitChance; }
    bool GetTurretExplosiveRounds() { return m_bTurretExplosiveRounds; }

    bool GetTurretCanIdle() { return m_bTurretCanIdle; }
    float GetTurretMaxIdleAngle() { return m_fTurretMaxIdleAngle; }

    bool GetTurretCanBeDestroyed() { return m_bTurretCanBeDestroyed; }
    int GetTurretTimeToRespawn() { return m_nTurretTimeToRespawn; }

    array<string> GetTurretTargetsPlayers() { return m_aTurretTargetsPlayers; }
    array<string> GetTurretTargetsZombies() { return m_aTurretTargetsZombies; }
    array<string> GetTurretTargetsAnimals() { return m_aTurretTargetsAnimals; }
    array<string> GetTurretTargetsVehicles() { return m_aTurretTargetsVehicles; }
}