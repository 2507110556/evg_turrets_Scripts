class Turret_Base extends ItemBase
{
    protected const float TARGET_FIND_TIME = 0.1;
    protected const float IDLE_ANIMATION_CHECKUP = 6;

    protected bool m_bIsShooting, m_bIsInIdleAnimation, m_bIsTGPLocked, m_bCanIdle, m_bExplosiveAmmo, m_bIsTurretDestroyed;

    protected int m_nHitChance, m_nIdleStyle, m_nHitComponentId, m_nCurrentIdleAnimationId, m_nTimeToRespawn;

    protected float m_fGuardRadius, m_fMaxIdleAngle, m_fShootingRPMDelta, m_fTargetFindDeltaTime, m_fShootingDeltaTime, m_fIdleAnimationDeltaTime;

    protected string m_sBulletClassName;

    protected array<string> m_PlayersTargetsList, m_ZombiesTargetsList, m_AnimalsTargetsList, m_VehiclesTargetsList;

    protected TurretTrigger m_tTurretTrigger;
    protected EntityAI m_eLockedTarget;

    protected Particle m_BarrelFlash, m_BloodSplash, m_BrokenSmoke, m_BrokenFire;
    protected EffectSound m_WorkSound;

    void Turret_Base()
    {
        RegisterNetSyncVariableBool("m_bIsTurretDestroyed");

        Init();
    }

    void ~Turret_Base()
    {
        if(GetGame() && GetGame().IsClient())
        {
            if(m_BarrelFlash)
            {
                m_BarrelFlash.StopParticle();
                m_BarrelFlash = null;
            }

            if(m_BloodSplash)
            {
                m_BloodSplash.StopParticle();
                m_BloodSplash = null;
            }

            if(m_BrokenSmoke)
            {
                m_BrokenSmoke.StopParticle();
                m_BrokenSmoke = null;
            }

            if(m_BrokenFire)
            {
                m_BrokenFire.StopParticle();
                m_BrokenFire = null;
            }

            if(m_WorkSound)
            {
                StopSoundSet(m_WorkSound);
				SEffectManager.DestroySound(m_WorkSound);
                m_WorkSound = null;
            }
        }
    }

    protected void Init()
    {
        if(GetGame().IsServer())
        {
            SetAnimationPhase("TurretYaw", 180);
            SetAnimationPhase("TurretPitch", 0);

            m_tTurretTrigger = TurretTrigger.Cast(GetGame().CreateObject("TurretTrigger", GetPosition()));
            if(m_tTurretTrigger) { AddChild(m_tTurretTrigger, -1); }

            m_bIsInIdleAnimation = true;
        }
        else
        {
            if(!m_bIsTurretDestroyed)
            {
                if(!m_WorkSound) { PlaySoundSetLoop(m_WorkSound, "Work_SoundSet", 0, 0); }
            }
        }
    }   

    void TurretTriggerInit()
    {
        if(m_tTurretTrigger) { m_tTurretTrigger.SetupTurretTrigger(m_fGuardRadius); }

        SetEventMask(EntityEvent.SIMULATE);
    }

    override protected void EOnSimulate(IEntity other, float dt)
	{
        if(GetGame().IsServer() && !m_bIsTurretDestroyed)
        {
            if(m_eLockedTarget)
            {
                if(!m_bIsTGPLocked)
                {
                    m_bIsTGPLocked = true;

                    GetEVG_ATT_RPC().SendRPC("ClientTurretEvent", this, new Param1<int>(ATT_DataType.LOCKED));
                }
            }
            else
            {
                if(m_bIsTGPLocked) { m_bIsTGPLocked = false; }
            }

            if(m_bIsInIdleAnimation && m_bCanIdle)
            {
                m_fIdleAnimationDeltaTime += dt;

                if(m_fIdleAnimationDeltaTime >= IDLE_ANIMATION_CHECKUP)
                {
                    UpdateIdleAnimation();

                    m_fIdleAnimationDeltaTime = 0;
                }
            }

            if(m_bIsShooting)
            {
                m_fShootingDeltaTime += dt;
                
                if(m_fShootingDeltaTime >= m_fShootingRPMDelta)
                {
                    SetAnimationPhase("TurretGunAnim", GetAnimationPhase("TurretGunAnim") + 2);

                    HitCalculation();

                    m_fShootingDeltaTime = 0;
                }
            }

            m_fTargetFindDeltaTime += dt;

            if(m_fTargetFindDeltaTime >= TARGET_FIND_TIME)
            {
                if(!m_eLockedTarget)
                {
                    bool isFoundTarget = false;

                    if(m_tTurretTrigger && m_tTurretTrigger.GetInsiders().Count() > 0)
                    {
                        array<ref TriggerInsider> turretTriggerInsiders = new array<ref TriggerInsider>();
                        turretTriggerInsiders = m_tTurretTrigger.GetInsiders();

                        foreach(TriggerInsider insider : turretTriggerInsiders)
                        {
                            EntityAI possibleTarget = EntityAI.Cast(insider.GetObject());

                            if(!possibleTarget.IsAlive() || !IsTarget(possibleTarget)) { continue; }

                            if(IsTargetVisible(possibleTarget))
                            {
                                m_eLockedTarget = possibleTarget;
                                isFoundTarget = true;

                                break;
                            }
                        }
                    }

                    if(!isFoundTarget)
                    {
                        m_eLockedTarget = null;
                        if(m_bIsShooting) { m_bIsShooting = false; }
                    }
                }
                else
                {
                    LockOnTarget(m_eLockedTarget);
                }

                m_fTargetFindDeltaTime = 0;
            }
        }
    }

    protected void UpdateIdleAnimation()
    {
        float newYawValue;
        switch(m_nCurrentIdleAnimationId)
        {
            case 0:
                newYawValue = 180;
            break;
            case 1:
                newYawValue = 180 + m_fMaxIdleAngle;
            break;
            case 2:
                newYawValue = 180;
            break;
            case 3:
                newYawValue = 180 - m_fMaxIdleAngle;
            break;
        }

        SetAnimationPhase("TurretYaw", newYawValue);
		SetAnimationPhase("TurretPitch", 0);

        ++m_nCurrentIdleAnimationId;
        if(m_nCurrentIdleAnimationId > 3) { m_nCurrentIdleAnimationId = 0; }
    }

    protected bool IsTargetVisible(EntityAI target)
    {
        vector rayDir, hitPos, targetDirection;
        set<Object> hitObjects = new set<Object>();

        Transport targetTransport;
        PlayerBase targetPlayer = PlayerBase.Cast(target);
        if(targetPlayer)
        {
            if(targetPlayer.IsInVehicle())
            {
                if(targetPlayer.GetCommand_Vehicle())
                {
                    targetTransport = targetPlayer.GetCommand_Vehicle().GetTransport();
                }
            }
        }

        if(target.HasSelection("pelvis") && !targetTransport) { rayDir = vector.Direction(GetSelectionPositionWS("soundPos"), target.GetSelectionPositionWS("pelvis")); }
        else { rayDir = vector.Direction(GetSelectionPositionWS("soundPos"), target.GetPosition()); }

        vector rayPos = GetSelectionPositionWS("soundPos");
        vector rayEndPoint = rayPos + rayDir * m_fGuardRadius;
        
        DayZPhysics.RaycastRV(rayPos, rayEndPoint, hitPos, targetDirection, m_nHitComponentId, hitObjects, null, this, false, false, ObjIntersectFire);

        Object hitObject;

        if(hitObjects.Count() > 0)
        {
            hitObject = hitObjects.Get(0);

            if(hitObject)
            {
                EntityAI entityObject = EntityAI.Cast(hitObject);
                
                if(entityObject)
                {
                    entityObject = entityObject.GetHierarchyRoot();

                    if(CheckDeadZone(targetDirection.VectorToAngles()[1])) { return false; };

                    if(Transport.Cast(entityObject))
                    {
                        Transport hitTransport = Transport.Cast(entityObject);

                        if(hitTransport)
                        {
                            for(int i = 0, y = hitTransport.CrewSize(); i < y; i++)
                            {
                                if(hitTransport.CrewMember(i))
                                {
                                    if(hitTransport.CrewMember(i).GetNetworkIDString() == target.GetNetworkIDString()) { return true; }
                                }
                            }
                        }

                        return false;
                    }

                    if(entityObject)
                    {
                        if(entityObject.GetNetworkIDString() == target.GetNetworkIDString()) { return true; }
                    }
                }
            }
        }

        return false;
    }

    protected bool CheckDeadZone(float pitchAngle)
    {
        float turnPitch;

		if(pitchAngle > 90) { turnPitch = (360 - pitchAngle) * -1; }
		else { turnPitch = pitchAngle; }

		turnPitch = turnPitch * 2;

		if(turnPitch > 70 || turnPitch < -70) { return true; }

		return false;
    }

    protected void LockOnTarget(EntityAI target)
    {
        if(!IsTargetVisible(target))
        {
            m_eLockedTarget = null;
            if(m_bIsShooting) { m_bIsShooting = false; }

            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SetIdleState, 5000, false);

            return;
        }

        if(m_bIsInIdleAnimation) { m_bIsInIdleAnimation = false; }

        vector targetPosition;

        if(PlayerBase.Cast(target))
        {
            if(PlayerBase.Cast(target).IsPlayerInStance(DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_RAISEDCROUCH)) { targetPosition = target.GetSelectionPositionWS("pelvis") - Vector(0, 0.5, 0); }
            else if(PlayerBase.Cast(target).IsPlayerInStance(DayZPlayerConstants.STANCEMASK_PRONE | DayZPlayerConstants.STANCEMASK_RAISEDPRONE)) { targetPosition = target.GetSelectionPositionWS("pelvis") - Vector(0, 1.1, 0); }
            else { targetPosition = target.GetSelectionPositionWS("pelvis"); }
        }
        else
        {
            if(target.HasSelection("pelvis")) { targetPosition = target.GetSelectionPositionWS("pelvis"); }
            else { targetPosition = target.GetPosition(); }
        }
        
        vector directionToTarget = vector.Direction(GetSelectionPositionWS("lockerPoint"), targetPosition);

        float turnYaw = 360 - (Math.RAD2DEG * Math3D.AngleFromPosition(GetPosition(), GetDirection(), targetPosition) * -1);
        if(turnYaw < 0) { turnYaw += 360; }
        else if(turnYaw > 360) { turnYaw -= 360; }

        float turnPitch;
        turnPitch = Math.Atan2(directionToTarget[1], directionToTarget.Length()) * Math.RAD2DEG;

        SetAnimationPhase("TurretYaw", turnYaw);
		SetAnimationPhase("TurretPitch", turnPitch);

        if(IsLocked(turnYaw, turnPitch))
        {
            ShootAtTarget(target);
        }
        else
        {
            if(m_bIsShooting) { m_bIsShooting = false; }
        }
    }

    protected void ShootAtTarget(EntityAI target)
    {
        if(target.IsAlive())
        {
            if(!m_bIsShooting) { m_bIsShooting = true; }
        }
        else
        {
            if(m_bIsShooting) { m_bIsShooting = false; }
            m_eLockedTarget = null;

            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SetIdleState, 5000, false);
        }
    }

    protected void SetIdleState()
    {
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).RemoveByName(this, "SetIdleState");

        m_fIdleAnimationDeltaTime = 0;
        if(!m_bIsInIdleAnimation) { m_bIsInIdleAnimation = true; }   
    }

    protected void HitCalculation()
    {
        bool wasHit = false;
        int randomChange = Math.RandomIntInclusive(0, 100);
        if(randomChange <= m_nHitChance) { wasHit = true; }

        GetEVG_ATT_RPC().SendRPC("ClientTurretEvent", this, new Param1<int>(ATT_DataType.FIRED));

        if(wasHit)
        {
            PlayerBase targetPlayer = PlayerBase.Cast(m_eLockedTarget);
            if(targetPlayer)
            {
                if(targetPlayer.IsInVehicle())
                {
                    if(targetPlayer.GetCommand_Vehicle())
                    {
                        Transport targetTransport = targetPlayer.GetCommand_Vehicle().GetTransport();

                        if(targetTransport)
                        {
                            TStringArray transportDamageZones = new TStringArray();

                            targetTransport.GetDamageZones(transportDamageZones);
                            if(transportDamageZones.Count() > 0)
                            {
                                for(int i = 0, y = transportDamageZones.Count(); i < y; i++)
                                {
                                    float randomDamage = Math.RandomFloatInclusive(0, 3);

                                    targetTransport.ProcessDirectDamage(DT_FIRE_ARM, this, transportDamageZones.Get(i), m_sBulletClassName, vector.Zero, randomDamage, ProcessDirectDamageFlags.ALL_TRANSFER);
                                }
                            }
                        }
                    } 
                }
            }

            if(m_eLockedTarget) { GetEVG_ATT_RPC().SendRPC("ClientTurretHitEvent", this, new Param3<bool, EntityAI, int>(m_bExplosiveAmmo, m_eLockedTarget, ATT_DataType.HIT)); }

            if(m_bExplosiveAmmo)
            {
                DamageSystem.ExplosionDamage(this, m_eLockedTarget, "Explosion_40mm_Ammo", m_eLockedTarget.GetPosition(), DamageType.EXPLOSION);
            }

            m_eLockedTarget.ProcessDirectDamage(DT_FIRE_ARM, this, m_eLockedTarget.GetDamageZoneNameByComponentIndex(m_nHitComponentId), m_sBulletClassName, vector.Zero, 1.0, ProcessDirectDamageFlags.ALL_TRANSFER);
        }
    }

    protected void ClientTurretEvent(ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        Param1<int> data;
        if(!ctx.Read(data)) { return; }
    
        switch(data.param1)
        {
            case ATT_DataType.FIRED:
                FiredEvent();
            break;
            case ATT_DataType.LOCKED:
                PlayLockSound();
            break;
            case ATT_DataType.DESTROYED:
                TurretDestroyedEvent();
            break;
        }
    }

    protected void TurretDestroyedEvent()
    {
        ParticleManager.GetInstance().PlayInWorld(ParticleList.RGD5, GetSelectionPositionWS("soundPos"));
        if(!m_BrokenSmoke) { m_BrokenSmoke = ParticleManager.GetInstance().PlayInWorld(ParticleList.HATCHBACK_ENGINE_OVERHEATED, GetSelectionPositionWS("soundPos")); }
        if(!m_BrokenFire) { m_BrokenFire = ParticleManager.GetInstance().PlayInWorld(ParticleList.HOUSE_SMALL_FIRE, GetSelectionPositionWS("ce_center")); }

        if(m_WorkSound)
        {
            StopSoundSet(m_WorkSound);
            SEffectManager.DestroySound(m_WorkSound);
            m_WorkSound = null;
        }
    }

    protected void ClientTurretHitEvent(ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        Param3<bool, EntityAI, int> data;
        if(!ctx.Read(data)) { return; }
    
        switch(data.param3)
        {
            case ATT_DataType.HIT:
                HitEvent(data.param1, data.param2);
            break;
        }
    }

    protected void FiredEvent()
    {
        EffectSound shootingSound = SEffectManager.PlaySound(TurretFiringSound(), GetSelectionPositionWS("soundPos"));
        shootingSound.SetAutodestroy(true);

        vector local_rot = vector.Direction(GetSelectionPositionLS("soundPos"), GetSelectionPositionLS("barrelEnd"));
        local_rot = local_rot.VectorToAngles() + Vector(90, 0, 0);
		local_rot = Vector(local_rot[0], local_rot[2], local_rot[1]);

        m_BarrelFlash = ParticleManager.GetInstance().PlayOnObject(TurretBarrelParticle(), this, GetSelectionPositionLS("barrelEnd"), local_rot);
    }

    protected void HitEvent(bool isExplosiveAmmo, EntityAI target)
    {
        vector local_rot = vector.Direction(GetSelectionPositionLS("soundPos"), GetSelectionPositionLS("barrelEnd"));
        local_rot = local_rot.VectorToAngles() + Vector(90, 0, 0);
		local_rot = Vector(local_rot[0], local_rot[2], local_rot[1]);

        if(target.IsPlayer() || target.IsZombie() || target.IsAnimal())
        {
            m_BloodSplash = ParticleManager.GetInstance().PlayOnObject(ParticleList.IMPACT_MEATBONES_ENTER, target, target.GetSelectionPositionLS("pelvis"), local_rot);
        }

        if(isExplosiveAmmo) { ParticleManager.GetInstance().PlayInWorld(ParticleList.EXPLOSION_LANDMINE, target.GetPosition()); }
    }

    protected void PlayLockSound()
    {
        EffectSound lockSound = SEffectManager.PlaySound("Lock_SoundSet", GetSelectionPositionWS("soundPos"));
        lockSound.SetAutodestroy(true);
    }

    protected bool IsLocked(float neededYaw, float neededPitch)
    {
        float currentYaw, currentPich;
        currentYaw = GetAnimationPhase("TurretYaw");
        currentPich = GetAnimationPhase("TurretPitch");

        if(Math.AbsFloat(currentYaw - neededYaw) < 5 && Math.AbsFloat(currentPich - neededPitch) < 5) { return true; }

        return false;
    }

    override void OnVariablesSynchronized()
	{
        super.OnVariablesSynchronized();

        if(!m_bIsTurretDestroyed)
        {
            if(!m_WorkSound) { PlaySoundSetLoop(m_WorkSound, "Work_SoundSet", 0, 0); }
        }
        else
        {
            if(m_WorkSound)
            {
                StopSoundSet(m_WorkSound);
                SEffectManager.DestroySound(m_WorkSound);
                m_WorkSound = null;
            }
        }
    }

    override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

        if(!m_bIsTurretDestroyed && GetGame().IsServer())
        {
            if(IsRuined())
            {
                ClearEventMask(EntityEvent.SIMULATE);

                m_bIsTurretDestroyed = true;
                SetSynchDirty();

                Explode(DT_EXPLOSION, "RGD5Grenade_Ammo");
                GetEVG_ATT_RPC().SendRPC("ClientTurretEvent", this, new Param1<int>(ATT_DataType.DESTROYED));

                GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(RespawnTurret, m_nTimeToRespawn * 1000, false);
            }
        }
    }

    protected void RespawnTurret()
	{
		Turret_Base turret = Turret_Base.Cast(GetGame().CreateObjectEx(GetType(), GetPosition(), ECE_PLACE_ON_SURFACE));
        if(!turret)
        {
            Print("[ERROR] [Automated Turrets] FAILED to respawn Turret.");
            return;
        }

		turret.SetPosition(GetPosition());
        turret.SetOrientation(GetOrientation());

        turret.SetBulletClassName(m_sBulletClassName);

        turret.SetShootingRPMNormalized(m_fShootingRPMDelta);
        turret.SetHitChance(m_nHitChance);

        turret.SetGuardRadius(m_fGuardRadius);
        turret.SetMaxIdleAngle(m_fMaxIdleAngle);

        turret.SetCanIdle(m_bCanIdle);
        turret.SetExplosiveAmmo(m_bExplosiveAmmo);

        if(GetAllowDamage()) { turret.SetTimeToRespawn(m_nTimeToRespawn); }
        else { turret.SetAllowDamage(false); }

        turret.SetPlayersTargetsList(m_PlayersTargetsList);
        turret.SetZombiesTargetsList(m_ZombiesTargetsList);
        turret.SetAnimalsTargetsList(m_AnimalsTargetsList);
        turret.SetVehiclesTargetsList(m_VehiclesTargetsList);

        turret.TurretTriggerInit();
		turret.Update();

		Delete();
	}

    protected bool IsTarget(EntityAI entity)
    {
        protected PlayerBase player;
        protected ZombieBase zombie;
        protected AnimalBase animal;

        if(Class.CastTo(player, entity))
        {
            if(!player.GetIdentity()) { return false; }

            if(!player.IsInVehicle())
            {
                if(m_PlayersTargetsList)
                {
                    if(m_PlayersTargetsList.Find("ALL") > -1) { return true; }
                    else if(m_PlayersTargetsList.Find("NONE") > -1) { return false; }
                    else if(m_PlayersTargetsList.Find("REVERSE") > -1)
                    {
                        if(m_PlayersTargetsList.Find(player.GetIdentity().GetPlainId()) > -1) { return false; }

                        return true;
                    }
                    else
                    {
                        if(m_PlayersTargetsList.Find(player.GetIdentity().GetPlainId()) > -1) { return true; }

                        return false;
                    }
                }
                else { return false; }
            }
            else
            {
                if(!player.GetCommand_Vehicle()) { return false; }
                Transport targetTransport = player.GetCommand_Vehicle().GetTransport();
                if(!targetTransport) { return false;}

                if(m_PlayersTargetsList)
                {
                    if(m_VehiclesTargetsList && (m_VehiclesTargetsList.Find("INGORE PLAYERS LIST") > -1 || m_VehiclesTargetsList.Find("IGNORE PLAYERS LIST") > -1)) // oops...
                    {
                        if(m_VehiclesTargetsList)
                        {
                            if(m_VehiclesTargetsList.Find("ALL") > -1) { return true; }
                            else if(m_VehiclesTargetsList.Find("NONE") > -1) { return false; }
                            else if(m_VehiclesTargetsList.Find("REVERSE") > -1)
                            {
                                if(m_VehiclesTargetsList.Find(targetTransport.GetType()) > -1) { return false; }

                                return true;
                            }
                            else
                            {
                                if(m_VehiclesTargetsList.Find(targetTransport.GetType()) > -1) { return true; }

                                return false;
                            }
                        }
                        else { return false; }
                    }
                    else
                    {
                        if(m_PlayersTargetsList.Find("ALL") > -1 || m_PlayersTargetsList.Find(player.GetIdentity().GetPlainId()) > -1 || (m_PlayersTargetsList.Find("REVERSE") > -1 && m_PlayersTargetsList.Find(player.GetIdentity().GetPlainId()) == -1))
                        {
                            if(m_VehiclesTargetsList)
                            {
                                if(m_VehiclesTargetsList.Find("ALL") > -1) { return true; }
                                else if(m_VehiclesTargetsList.Find("NONE") > -1) { return false; }
                                else if(m_VehiclesTargetsList.Find("REVERSE") > -1)
                                {
                                    if(m_VehiclesTargetsList.Find(targetTransport.GetType()) > -1) { return false; }

                                    return true;
                                }
                                else
                                {
                                    if(m_VehiclesTargetsList.Find(targetTransport.GetType()) > -1) { return true; }

                                    return false;
                                }
                            }
                            else { return false; }
                        }
                    }
                }
                else { return false; }
            }
        }
        else if(Class.CastTo(zombie, entity))
        {
            if(m_ZombiesTargetsList)
            {
                if(m_ZombiesTargetsList.Find("ALL") > -1) { return true; }
                else if(m_ZombiesTargetsList.Find("NONE") > -1) { return false; }
                else if(m_ZombiesTargetsList.Find("REVERSE") > -1)
                {
                    if(m_ZombiesTargetsList.Find(zombie.GetType()) > -1) { return false; }

                    return true;
                }
                else
                {
                    if(m_ZombiesTargetsList.Find(zombie.GetType()) > -1) { return true; }

                    return false;
                }
            }
            else { return false; }
        }
        else if(Class.CastTo(animal, entity))
        {
            if(m_AnimalsTargetsList)
            {
                if(m_AnimalsTargetsList.Find("ALL") > -1) { return true; }
                else if(m_AnimalsTargetsList.Find("NONE") > -1) { return false; }
                else if(m_AnimalsTargetsList.Find("REVERSE") > -1)
                {
                    if(m_AnimalsTargetsList.Find(animal.GetType()) > -1) { return false; }

                    return true;
                }
                else
                {
                    if(m_AnimalsTargetsList.Find(animal.GetType()) > -1) { return true; }

                    return false;
                }
            }
            else { return false; }
        }

        return false;
    }

    protected string TurretFiringSound() { return ""; }
    protected int TurretBarrelParticle() { return 0; }

    void SetBulletClassName(string className) { m_sBulletClassName = className; }

    void SetShootingRPM(int rpm)
    {
        rpm = Math.Clamp(rpm, 1, int.MAX);

        m_fShootingRPMDelta = 60 / rpm;
    }
    void SetShootingRPMNormalized(float rpm) { m_fShootingRPMDelta = rpm; }
    void SetHitChance(int chance)
    {
        chance = Math.Clamp(chance, 0, 100);
        m_nHitChance = chance;
    }

    void SetGuardRadius(float radius) { m_fGuardRadius = radius; }
    void SetMaxIdleAngle(float angle) { m_fMaxIdleAngle = angle; }
    void SetCanIdle(bool state) { m_bCanIdle = state; }
    void SetExplosiveAmmo(bool state) { m_bExplosiveAmmo = state; }
    void SetTimeToRespawn(int time) { m_nTimeToRespawn = time; }

    void SetPlayersTargetsList(array<string> list) { m_PlayersTargetsList = list; }
    void SetZombiesTargetsList(array<string> list) { m_ZombiesTargetsList = list; }
    void SetAnimalsTargetsList(array<string> list) { m_AnimalsTargetsList = list; }
    void SetVehiclesTargetsList(array<string> list) { m_VehiclesTargetsList = list; }

    override bool CanObstruct() { return true; }
	override bool IsHealthVisible() { return false; }
	override bool IsInventoryVisible() { return false; }
	override bool CanPutIntoHands(EntityAI parent) { return false; }
	override bool CanRemoveFromCargo(EntityAI parent) { return false; }
	override bool CanPutInCargo(EntityAI parent) { return false; }
}