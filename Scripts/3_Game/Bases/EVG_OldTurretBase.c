class OLD_Turret_Base {
	protected string turretClassName;
	protected vector turretPosition;
	protected vector turretRotation;
	protected float guardRadius;
	protected string shootingAmmoClassName;
	protected int shootingRPM;
	protected int turretHitChance;
	protected bool useExplosiveRounds;
	protected bool canBeDestroyed;
	protected bool canUseIdleState;
	protected float idleAngle;
	protected int timeToRespawn;
	protected bool enableSounds;
	
	protected ref array<string> TargetsPlayers;
	protected ref array<string> TargetsZombies;
	protected ref array<string> TargetsAnimals;
	
	void OLD_Turret_Base(string t_className, vector t_turretPos, vector t_turretRot, float t_guardRadius, string t_ammoClassName, int t_shootingRPM, int t_turretHitChance, bool t_explosiveRounds, bool t_canBeDestroyed, bool t_canUseIdleState, float t_idleAngle, int t_timeToRespawn, bool t_enableSound, array<string> t_TargetsPlayers, array<string> t_TargetsZombies, array<string> t_TargetsAnimals){
		turretClassName = t_className;
		turretPosition = t_turretPos;
		turretRotation = t_turretRot;
		guardRadius = t_guardRadius;
		shootingAmmoClassName = t_ammoClassName;
		shootingRPM = t_shootingRPM;
		turretHitChance = t_turretHitChance;
		useExplosiveRounds = t_explosiveRounds;
		canBeDestroyed = t_canBeDestroyed;
		canUseIdleState = t_canUseIdleState;
		idleAngle = t_idleAngle;
		timeToRespawn = t_timeToRespawn;
		enableSounds = t_enableSound;
		TargetsPlayers = t_TargetsPlayers;
		TargetsZombies = t_TargetsZombies;
		TargetsAnimals = t_TargetsAnimals;
	}
	
	string GetClassName() { return turretClassName; }
	
	vector GetTurretPosition() { return turretPosition; }
	vector GetTurretDirection() { return turretRotation; }
	
	float GetGuardRadius() { return guardRadius; }
	string GetAmmoClassName() { return shootingAmmoClassName; }
	int GetShootingRPM() { return shootingRPM; }
	int GetTurretHitChance() { return turretHitChance; }
	
	bool GetUseExplosiveRounds() { return useExplosiveRounds; }
	bool GetCanBeDestroyed() { return canBeDestroyed; }
	bool GetCanUseIdleState() { return canUseIdleState; }

	float GetIdleAngle() { return idleAngle; }
	int GetTimeToRespawn() { return timeToRespawn; }
	
	bool GetEnableSound() { return enableSounds; }
	
	array<string> GetTargetsPlayers() { return TargetsPlayers; }
	array<string> GetTargetsZombies() { return TargetsZombies; }
	array<string> GetTargetsAnimals() { return TargetsAnimals; }
}