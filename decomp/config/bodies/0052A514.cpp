static void setActionPosition(ActionInfo* info, const MassIceBlock& mass)
{
    s32 index = info->mIndex;
    const MassIceBlockUnit& unit = mass.mUnits[index];
    const sead::Vector3f& position = unit.mCollider.mShape->mPosition;
    info->mPosition.x = position.x;
    info->mPosition.y = position.y;
    info->mPosition.z = position.z;
    info->mPosition.y -= mass.mShapeOffsetY;
}

s32 MassIceBlock::getAction(ActionInfo* info)
{
    if (sPlayerMgr == NULL || sPlayerMgr->getItemLevel(cItem_PowerGlove) < 1) {
        setActionPosition(info, *this);
        return cPlayerAction_CantGrab;
    }
    if (info != NULL) setActionPosition(info, *this);
    return cPlayerAction_Grab;
}
