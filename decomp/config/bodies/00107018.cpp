// Pointers to objects, and the memory that these come from.
template <class T>
struct ObjectArray : public sead::PtrArray<T> {
    void* mFreePlaces; // C  each says where the next one is
    void* mMemory;     // 10

    void clear()
    {
        this->mPtrNum = 0;
        this->mPtrNumMax = 0;
        this->mPtrs = NULL;
        mFreePlaces = NULL;
        mMemory = NULL;
    }

    void allocBuffer(s32 max)
    {
        T* memory = (T*)operator new[](max * (sizeof(T) + sizeof(T*)), NULL, 4);
        if (memory == NULL) return;
        mFreePlaces = memory;
        for (s32 i = 0; i < max - 1; ++i) *(void**)&memory[i] = &memory[i + 1];
        *(void**)&memory[max - 1] = NULL;
        mMemory = memory;
        this->setBuffer(max, &memory[max]);
    }

    // Whether there is room for so many at the front; those that are there move back.
    bool makeRoom(s32 num)
    {
        if (!sead::isRoomInPtrArray(this, 0, num)) return false;
        if (this->mPtrNum > 0) memcpy(&this->mPtrs[num], this->mPtrs, this->mPtrNum * sizeof(T*));
        return true;
    }

    void* takePlace()
    {
        void* place = mFreePlaces;
        if (place != NULL) mFreePlaces = *(void**)place;
        return place;
    }
};

BgmMgr::BgmMgr()
    : mSoundPlayer(NULL),
      unkC0(0),
      mFlags(0),
      mVolume(0, 1.0f),
      mLastBardSong(-1),
      mBardSong(-1),
      mBardFanfareL(-1),
      mBardFanfareD(-1),
      mBardSongIndex(0),
      mBardSongCount(0),
      mPlayedBardSongs(0),
      mCanStart(true),
      mIsPlayerDownEnding(false),
      mHasPlayedBardSong(false),
      mBattleRoomEndTimer(0)
{
    ObjectArray<Bgm>& bgms = (ObjectArray<Bgm>&)mBgms;
    ObjectArray<Fader>& faders = (ObjectArray<Fader>&)mVolumeFaders;
    ObjectArray<VolumeNode>& nodes = (ObjectArray<VolumeNode>&)mVolumeNodes;
    bgms.clear();
    nodes.clear();
    faders.clear();

    bgms.allocBuffer(8);
    if (bgms.makeRoom(8)) {
        for (s32 i = 0; i < 8; ++i) bgms.mPtrs[i] = new (bgms.takePlace()) Bgm(this);
        bgms.mPtrNum += 8;
    }
    mPlaying.mOffset = 0;
    mPreparing.mOffset = 0;
    mPrepared.mOffset = 0;
    mStopping.mOffset = 0;
    mFree.mOffset = 0;
    for (Bgm** bgm = mBgms.ptrs(); bgm != &mBgms.ptrs()[mBgms.mPtrNum]; ++bgm) {
        (*bgm)->reset();
        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)*bgm + mFree.mOffset));
        mFree.mCount++;
    }

    faders.allocBuffer(4);
    if (faders.makeRoom(4)) {
        for (s32 i = 0; i < 4; ++i) faders.mPtrs[i] = new (faders.takePlace()) Fader(1.0f);
        faders.mPtrNum += 4;
    }

    nodes.allocBuffer(3);
    if (nodes.makeRoom(3)) {
        for (s32 i = 0; i < 3; ++i) nodes.mPtrs[i] = new (nodes.takePlace()) VolumeNode(2, 1.0f);
        nodes.mPtrNum += 3;
    }
    for (VolumeNode** node = mVolumeNodes.ptrs(); node != &mVolumeNodes.ptrs()[mVolumeNodes.mPtrNum]; ++node) mVolume.addChild(*node);

    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(0, "cState_Normal", NULL, &BgmMgr::executeNormal, NULL);
    mStateMachine.registerState(1, "cState_PlayerDown", NULL, &BgmMgr::executePlayerDown, NULL);
    mStateMachine.registerState(2, "cState_PlayerDownResurge", NULL, &BgmMgr::executePlayerDownResurge, NULL);
    mStateMachine.change(0);

    static void (BgmMgr::*const cEventFunctions[])() = {
        &BgmMgr::startKinStaAbsorb,
        &BgmMgr::startMediumGanon2ndNextStep,
        &BgmMgr::changeMediumGanon2ndEventTrack,
        &BgmMgr::startMediumGanon2ndEventNextStep,
    };
    for (s32 i = 0; i < 4; ++i) {
        mEventDelegates[i].mObject = this;
        (void (BgmMgr::*&)())mEventDelegates[i].mFunction = cEventFunctions[i];
    }
}
