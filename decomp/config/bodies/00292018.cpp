bool PlayerStateMgr::startWalkToTarget(sead::Vector3f* target, s32 angle)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_DemoWalkToTarget);
    if (arg != NULL) {
        arg->mTargetPosition = *target;
        arg->mTargetAngle = angle;
    }
    return true;
}
