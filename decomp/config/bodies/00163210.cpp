void EnemyOmugai::postCalc(s32 result)
{
    if (result == 0 && sEventMgr->mCurrent != NULL) {
        if (mHasShell) {
            placeOnGround(1.0f);
            updateModel(NULL, false);
            ObjOmugaiShell* shell = (ObjOmugaiShell*)sActorMgr->mTable.findById(mShellId);
            if (shell != NULL) shell->attachTo(&mModel->mSkeletonState->mMatrices[mShellJoint], &mPosition, &mAngle);
        } else if (tryFall(false, NULL, false, false)) {
            mFlags |= 2;
            mStateMachine.change(cState_Reaction);
        }
    }
    EnemyBase::postCalc(result);
}
