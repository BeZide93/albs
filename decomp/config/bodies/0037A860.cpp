// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

TagHolocaustChecker::TagHolocaustChecker(ActorParam* param)
    : ActorBase(param),
      mFreeNode((ActiveActorNode*)linkBlocks(mNodeBuffer, sizeof(ActiveActorNode), 96)),
      mNodes((ActiveActorNode*)mNodeBuffer),
      mNodeNum(96),
      mAllowedEnemyNum(param->mArgs[0]),
      mWaitFrames(param->mArgs[3]),
      mEndFrames(180),
      mHasListedEnemies(false),
      mSkipsBgmEnd(param->mArgs[1] == 1),
      mHasEndedBgm(false),
      unk7C3(1)
{
}
