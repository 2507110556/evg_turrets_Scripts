class TurretTrigger extends ManTrigger
{
    void SetupTurretTrigger(float triggerRadius)
    {
        SetCollisionSphere(triggerRadius);
    }

    override protected bool CanAddObjectAsInsider(Object object)
	{
        EntityAI entity = EntityAI.Cast(object);
        if(entity)
        {
            if(entity.IsPlayer() || entity.IsZombie() || entity.IsAnimal()) { return true; }
        }

        return false;
	}
}