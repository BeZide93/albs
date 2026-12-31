static void setActionPosition(ActionInfo* info, const MassPot& mass)
{
    s32 index = info->mIndex;
    const MassPotUnit& unit = mass.mUnits[index];
    const sead::Vector3f& position = unit.mCollider.mShape->mPosition;
    info->mPosition.x = position.x;
    info->mPosition.y = position.y;
    info->mPosition.z = position.z;
    info->mPosition.y -= mass.mShapeOffsetY;
}

s32 MassPot::getAction(ActionInfo* info)
{
    if (info != NULL) setActionPosition(info, *this);
    return cPlayerAction_Grab;
}
