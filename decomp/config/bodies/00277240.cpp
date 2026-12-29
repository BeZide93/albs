template <class Array>
static Array makePtrArray(void** buffer, s32 max)
{
    Array array;
    array.mPtrNum = 0;
    array.mPtrNumMax = 0;
    array.mPtrs = NULL;
    array.setBuffer(max, buffer);
    return array;
}

MapRooms::MapRooms()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mActorParams(makePtrArray<sead::PtrArrayImpl>(mActorParamBuffer, 384)),
      mExtraParamNum(0),
      mExtraParamMax(0),
      mExtraParams(NULL),
      mFreeExtraParams(NULL),
      mExtraParamBuffer(NULL),
      mMassBlocks(makePtrArray<sead::PtrArray<MassBlock> >(mMassBlockBuffer, 512)),
      mRoomNum(0),
      mCurrentRoom(-1),
      mPrevRoom(-1),
      mLastSerial(0),
      mLastPlacementId(0),
      mGroundDelegate(this, &MapRooms::onGroundContact)
{
    mRails.mPtrNum = 0;
    mRails.mPtrNumMax = 0;
    mRails.mPtrs = NULL;
}
