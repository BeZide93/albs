DarkLightFollower::DarkLightFollower()
{
    mEntryNum = 0;
    mEntryNumMax = 18;
    mEntries = unk10;
    for (s32 i = 0; i < 3; i++) mPositions[i] = sead::Vector3f::zero;
    mFrame = 0;
    mFlags = 0;
    mFrameNum = 0;
    mStep = 0.0f;
    mKind = 0;
    mDirection = sead::Vector3f::ey;
    mTargetRate = 0.0f;
    mRate = 0.0f;
    mDistance = 0.0f;
    mLevel = -1;
    mTimer.start(0xFFFF);
    mLitNum = 0;
}
