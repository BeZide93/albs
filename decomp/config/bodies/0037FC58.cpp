static void setMatrixY(ActorModel* model, s32 angle, sead::Vector3f* position)
{
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, angle, position);
}

static void setScale(ActorModel* model, const sead::Vector3f& modelScale, f32 rate)
{
    sead::Vector3f scale;
    scale.setMul(modelScale, rate);
    model->mFlags |= 0x40000000;
    model->mScale = scale;
}

static void setPosition(xlink::HandleELink* effect, sead::Vector3f* position)
{
    if (!effect->isAlive()) return;
    xlink::EventELink* event = effect->mEvent;
    if (event != NULL && event->mId == effect->mId) event->setPosition(position);
}

void EnemyIronSoldierBase::updateBall()
{
    sead::Matrix34f joint;
    mHandleModel->mFlags |= 0x40000000;
    copyMatrix(&mHandleModel->mMatrix, &mModel->mSkeletonState->mMatrices[mLeftHandJoint]);
    copyMatrix(&joint, &mModel->mSkeletonState->mMatrices[mModel->findJoint("Larm0")]);
    mLeftArmPosition.x = joint.m[0][3];
    mLeftArmPosition.y = joint.m[1][3];
    mLeftArmPosition.z = joint.m[2][3];
    setScale(mHandleModel, mModelScale, 1.0f);
    mHandleModel->mTiltBackRate = 0.0f;
    mHandleModel->updateMatrix();

    if (mChainJoint == 0) {
        if (getActorId() == cActorId_EnemyIronSoldierFire) {
            mChainJoint = mHandleModel->findJoint("loc_Heishi_great_ironball_handle");
        } else {
            mChainJoint = mHandleModel->findJoint("loc_Heishi_ironball_handle");
        }
    }
    copyMatrix(&joint, &mHandleModel->mSkeletonState->mMatrices[mChainJoint]);
    mHandlePosition.x = joint.m[0][3];
    mHandlePosition.y = joint.m[1][3];
    mHandlePosition.z = joint.m[2][3];
    if (!mIsBallPlaced) {
        mBallPosition = mHandlePosition;
        for (s32 i = 0; i < 10; i++) mChain[i].mPosition = mHandlePosition;
        mIsBallPlaced = true;
    }
    updateChain();

    f32 x = mBallPosition.x - mHandlePosition.x;
    f32 z = mBallPosition.z - mHandlePosition.z;
    mBallDistance = __builtin_sqrtf(x * x + z * z);
    for (s32 i = 0; i < 10; i++) {
        EnemyIronSoldierChainLink* link = &mChain[i];
        setMatrixY(link->mModel, 0, &link->mPosition);
        setScale(link->mModel, mModelScale, 1.0f);
        link->mModel->updateMatrix();
    }
    if (getActorId() == cActorId_EnemyIronSoldierFire) {
        setPosition(&mBallFireLight, &mBallPosition);
        setPosition(&mBallFire, &mBallPosition);
        setPosition(&mBallIdleFireLight, &mBallPosition);
        setPosition(&mBallIdleFire, &mBallPosition);
    }

    setMatrixY(mBallModel, mBallAngle, &mBallPosition);
    sead::Matrix34f roll;
    s32 rollAngles[] = { 0, 0, mBallRoll };
    makeMatrixZXY(&roll, rollAngles, (sead::Vector3f*)&sead::Vector3f::zero);
    mBallModel->mFlags |= 0x40000000;
    multiplyMatrix(&mBallModel->mMatrix, &mBallModel->mMatrix, &roll);
    mBallScale += (1.0f - mBallScale) * 0.5f;
    setScale(mBallModel, mModelScale, mBallScale);

    sead::Vector3f shapeSize;
    ActorModel* model = mBallModel;
    multiplyComponents(&shapeSize, &model->mScale, &mProfile->mShapeTable.getShape(1)->mSize);
    if (mBallShape != NULL) mBallShape->setTransform(&shapeSize, &model->mMatrix, &mBallPosition);
    if (mBallShape2 != NULL && mBallShape2 != mBallShape) mBallShape2->setTransform(&shapeSize, &model->mMatrix, &mBallPosition);

    sead::Vector3f* attackDirection = &mBallCollider->mAttr.mAttackDirection;
    makeVector(attackDirection, mStateMachine.mState == cState_FightAttack ? mAngle : sIronSoldierSwingHitAngle + mBallAngle, 1.0f);
    attackDirection->y = 0.0f;
}
