MojStatueHint::MojStatueHint(ActorParam* param)
    : Actor(param),
      mBaseModel(NULL),
      mItemModel(NULL),
      mShape(createShape(0)),
      mBody(new CollisionBody()),
      mAngleX(param->mAngleX)
{
    sead::Vector3f shapePosition = mPosition;
    shapePosition.y += getShapeHalfSize(0, 1);
    shapePosition.z += 0.2f;
    mShape->mPosition = shapePosition;
    mShape->update();
    mBody->mShape = mShape;
    s32 ownerId = mId;
    mBody->setOwner(&ownerId);
    mBody->mShape->mAttribute = 0xA4;
    mBody->mRoom = mRoom;
    sCollisionMgr->addStaticBody(mBody, 2);

    ModelResource* modelResource = mProfile->findModelResource_00527934("StatueHint");
    ModelCreateArg baseArg(modelResource->findModel("StatueHint"));
    baseArg.mFlags = 1;
    mBaseModel = createActorModel(&baseArg);

    // The item that the statue tells about.
    switch ((u8)mArgs[0]) {
    case 0:
        mItemModelName.format("Bom");
        break;
    case 1:
        mItemModelName.format("Boomerang");
        break;
    case 2:
        mItemModelName.format("Bow");
        break;
    case 3:
        mItemModelName.format("Hammer");
        break;
    case 4:
        mItemModelName.format("Hookshot");
        break;
    case 5:
        mItemModelName.format("RodFire");
        break;
    case 6:
        mItemModelName.format("RodIce");
        break;
    case 7:
        mItemModelName.format("RodSand");
        break;
    case 8:
        mItemModelName.format("Tornado");
        break;
    case 9:
        mItemModelName.format("Kandelaar");
        break;
    }
    ModelCreateArg itemArg(modelResource->findModel(mItemModelName));
    itemArg.mFlags = 1;
    mItemModel = createActorModel(&itemArg);

    mBaseModel->mFlags |= 0x40000000;
    makeMatrix(&mBaseModel->mMatrix, mAngleX, mAngle, &mPosition);
    mItemModel->mFlags |= 0x40000000;
    makeMatrix(&mItemModel->mMatrix, mAngleX, mAngle, &mPosition);
    mBaseModel->updateMatrix();
    mItemModel->updateMatrix();
}
