static inline void disappear(ObjSwordBeam* beam)
{
    if (beam->mIsDead) return;
    beam->mIsDead = true;
    beam->playSE("SE_SwordBeam_DISAPPEAR", NULL);
}

bool ObjSwordBeam::onHit(ContactInfo* contact)
{
    if ((1 << (contact->mAttribute & 0x1F) & 0xD80) != 0) return true;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor == NULL) return false;
    if (!sCameraMgr->isInScreen(&mCenter, 1.02f)) return false;
    sead::IsDerivedFrom<Actor>(actor);  // nothing depends on the answer

    s32 actorId = actor->getActorId();
    if (actorId == cActorId_MassGrass || actorId == cActorId_MassGrassDark || actorId == cActorId_MassGrassHole) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else if (actorId == cActorId_ObjPotLight || actorId == cActorId_ObjPotSkull || actorId == cActorId_MassPotLight ||
               actorId == cActorId_MassPotSkull) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else if (actorId == cActorId_ObjRockSDark || actorId == cActorId_MassRockSDark) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else if (actorId == cActorId_MassLawnLight || actorId == cActorId_MassLawnDark) {
        if (!isInFront(&contact->mOtherPosition)) return false;
    } else if (actorId == cActorId_MojSwitchColor || actorId == cActorId_MojSwitchHit) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else {
        if (mTimer.mTime < 6) return false;
        const HitAttr* attr = contact->mQueryAttr;
        if (attr != NULL && (attr->mDamages[6] & 0xFF) != 0) {
            disappear(this);
        } else if (!isInFront(&contact->mOtherPosition)) {
            return false;
        }
    }
    return true;
}
