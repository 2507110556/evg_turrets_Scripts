class M2_Turret_Base extends Turret_Base
{
    override protected string TurretFiringSound()
    {
        return "M2_SoundSet";
    }

    override protected int TurretBarrelParticle()
    {
        return ParticleList.GUN_AK101;
    }
}