bool EnemyShadowLink::turnFromActor(s32 actorId, s32* angle, f32 range)
{
    sead::Vector3f direction = mMoveDirection;
    makeVector(&direction, *angle, 1.0f);
    direction.y = 0.0f;
    sead::Vector3f center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    ActorBase** it = sActorMgr->findNextActor(actorId, sActorMgr->mTable.mActors);
    while (it != sActorMgr->mTable.mEnd) {
        Actor* actor = sead::DynamicCast<Actor>(*it);
        if (actor != NULL) {
            sead::Vector3f toActor;
            toActor.setSub(actor->mPosition, mPosition);
            bool isNear = toActor.x * toActor.x + toActor.z * toActor.z < range * range;
            if (isNear && direction.x * toActor.x + direction.y * toActor.y + direction.z * toActor.z >= 0.0f) {
                sead::Vector3f toCenter;
                toCenter.x = center.x - mPosition.x;
                toCenter.y = center.y - mPosition.y;
                toCenter.z = center.z - mPosition.z;
                *angle = angleOf(toCenter);
                return true;
            }
        }
        it = sActorMgr->findNextActor(actorId, it + 1);
    }
    return false;
}
