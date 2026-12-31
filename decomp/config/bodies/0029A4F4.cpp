// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

TagSoundPlayer::TagSoundPlayer(ActorParam* param)
    : Actor(param),
      mKind(cTagSoundPlayerKind_Mover),
      mFreeMoverNode((TagSoundPlayerNode*)linkBlocks(mMoverNodeBuffer, sizeof(TagSoundPlayerNode), 8)),
      mMoverNodes((TagSoundPlayerNode*)mMoverNodeBuffer),
      mMoverNodeMax(8),
      mFreeRoomNode((TagSoundPlayerNode*)linkBlocks(mRoomNodeBuffer, sizeof(TagSoundPlayerNode), 4)),
      mRoomNodes((TagSoundPlayerNode*)mRoomNodeBuffer),
      mRoomNodeMax(4),
      mIsInitialized(false),
      mPlaysHere(param->mArgs[1] != 0),
      mPlaysInAllRooms(param->mArgs[2] == 1),
      mIsInLinkedRoom(false),
      mCanPlay(true),
      mIsPauseWanted(false)
{
    mName.format("TagSoundPlayer/%d", param->mArgs[0]);
    if (param->mArgs[0] == 2000) {
        mKind = cTagSoundPlayerKind_RoomLink;
    } else if (param->mArgs[0] == 4000) {
        mKind = cTagSoundPlayerKind_EnvSound;
    }
    if (param->mArgs[2] == 1) {
        mRailTurnCondition = 1;
    } else if (param->mArgs[2] == 2) {
        mRailTurnCondition = 2;
    }
    mStartedMovers = 0;
    mRestingMovers = 0xFFFFFFFF;
    mMovingMovers = 0;
    mStoppedMovers = 0xFFFFFFFF;
    for (s32 i = 0; i < 5; i++) mSoundIds[i] = -1;
}
