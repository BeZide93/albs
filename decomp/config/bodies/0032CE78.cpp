static s32 constructHandles(s32* handles, s32 num)
{
    for (s32 i = 0; i < num; ++i) constructActorHandle(&handles[i]);
    return num;
}

BlackShueyesBallGroup::BlackShueyesBallGroup(EnemyBlackShueyes* owner, bool isMain)
    : mOwner((constructHandles(mBallIds, 3), owner)),
      mFormation(owner, isMain),
      mTriangleShape(NULL),
      mTriangleCollider(NULL),
      mTriangleModel(NULL),
      mCalculatedMask(0),
      mTriangleTimer(0),
      mShotBallNum(0),
      mIsMain(isMain)
{
    mJointCallback.mOwner = owner;
    mJointCallback.mTopJoint = -1;
    mJointCallback.mLeftJoint = -1;
    mJointCallback.mRightJoint = -1;
    mJointCallback.mIsMain = isMain;

    CollisionShapeSphere* sphere = (CollisionShapeSphere*)owner->createShape(2);
    sphere->mPosition = sead::Vector3f::zero;
    sphere->mRadius = 0.5f;
    sphere->update();
    mTriangleShape = sphere;
    mTriangleCollider = new Collider();
    HitAttr* hitAttr = owner->getHitAttr(2);
    s32 ownerId = owner->mId;
    initCollider(mTriangleCollider, mTriangleShape, hitAttr, &ownerId, owner->mRoom, NULL, 0x100);
    mTriangleCollider->mIsEnabled = false;

    owner->mTriangleHeap.create(false);
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    sead::Heap* triangleHeap = owner->mTriangleHeap.mHeap;
    sead::Heap* previousHeap = triangleHeap != NULL ? sHeapMgr->setCurrentHeap(triangleHeap) : cUnchanged;
    mTriangleModel = owner->createModelByName("BlackShueyes_Triangle", 1, 3, false, 1, 0);
    mTriangleModel->setMaterialFlag400(1, 0);
    s32 topJoint = mTriangleModel->findJoint("top");
    s32 leftJoint = mTriangleModel->findJoint("left");
    s32 rightJoint = mTriangleModel->findJoint("right");
    if (topJoint != 0xFFFF && leftJoint != 0xFFFF && rightJoint != 0xFFFF) {
        mJointCallback.mTopJoint = topJoint;
        mJointCallback.mLeftJoint = leftJoint;
        mJointCallback.mRightJoint = rightJoint;
        mTriangleModel->mSkeletonState->mTransforms[topJoint].mFlags |= 0x10;
        mTriangleModel->mSkeletonState->mTransforms[leftJoint].mFlags |= 0x10;
        mTriangleModel->mSkeletonState->mTransforms[rightJoint].mFlags |= 0x10;
        mTriangleModel->mJointCallback = (JointCallback*)&mJointCallback;
        mTriangleModel->setMeshVisible(false, 0);
        mTriangleModel->setMeshVisible(false, 1);
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
}
