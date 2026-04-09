class M134_Turret_Base extends Turret_Base
{
    override protected string TurretFiringSound()
    {
        return "M134_SoundSet";
    }

    override protected int TurretBarrelParticle()
    {
        return ParticleList.GUN_AK101;
    }
}