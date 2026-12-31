// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

TagActivateChecker::TagActivateChecker(ActorParam* param)
    : ActorBase(param),
      mFreeTarget((ActivateTarget*)linkBlocks(mTargetBuffer, sizeof(ActivateTarget), 96)),
      mTargetMemory((ActivateTarget*)mTargetBuffer),
      mTargetMax(96),
      mCondition((ActivateCondition)param->mArgs[0]),
      mDelay(param->mArgs[3]),
      mHasTargets(false),
      mIsFulfilled(false),
      mIsDone(false),
      mNeededNum(1)
{
}
