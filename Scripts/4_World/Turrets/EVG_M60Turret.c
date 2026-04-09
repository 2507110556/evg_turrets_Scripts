class M60_Turret_Base extends Turret_Base
{
    override protected string TurretFiringSound()
    {
        return "M60E4_SoundSet";
    }

    override protected int TurretBarrelParticle()
    {
        return ParticleList.GUN_AK101;
    }
}