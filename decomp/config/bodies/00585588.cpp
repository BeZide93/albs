static void setActionPosition(ActionInfo* info, const MassRock& mass)
{
    s32 index = info->mIndex;
    const MassRockUnit& unit = mass.mUnits[index];
    const sead::Vector3f& position = unit.mCollider.mShape->mPosition;
    info->mPosition.x = position.x;
    info->mPosition.y = position.y;
    info->mPosition.z = position.z;
    info->mPosition.y -= mass.mShapeOffsetY;
}

s32 MassRock::getAction(ActionInfo* info)
{
    s32 level = 0;
    s32 neededLevel = 1;
    s32 action = cPlayerAction_Grab;
    if (getActorId() == cActorId_MassRockL || getActorId() == cActorId_MassRockLDark) {
        neededLevel = 3;
        action = cPlayerAction_GrabHeavy;
    }

    if (sPlayerMgr != NULL) {
        level = sPlayerMgr->getItemLevel(cItem_PowerGlove);
        s32 index = info->mIndex;
        const MassRockUnit& unit = mUnits[index];
        f32 height = sPlayerMgr->mPlayerPosition->y - unit.mCollider.mShape->mPosition.y;
        if (height > (action == cPlayerAction_GrabHeavy ? 0.4f : 0.2f)) return cPlayerAction_None;
    }

    if (info != NULL) {
        setActionPosition(info, *this);
        if (level < neededLevel) return cPlayerAction_CantGrab;
    }
    return action;
}
