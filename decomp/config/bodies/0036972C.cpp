void LiverCounter::initialize(AnimLayout* layout, LayoutWindow* window)
{
    for (s32 i = 0; i < 3; i++) {
        nw::lyt::Pane* pane = layout->findPane(sead::FormatFixedSafeString<32>("N_KimoPos3_%02d", i));
        sead::Vector3f& position = mPositions[safeIndex(i, 3)];
        if (pane) {
            position.x = pane->mTranslate.x;
            position.y = pane->mTranslate.y;
            position.z = pane->mTranslate.z;
        } else {
            if ((sZeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
                sZeroVector3.x = 0.0f;
                sZeroVector3.y = 0.0f;
                sZeroVector3.z = 0.0f;
            }
            position.x = sZeroVector3.x;
            position.y = sZeroVector3.y;
            position.z = sZeroVector3.z;
        }
    }
    LiverNumberCounter* counter = new LiverBlueCounter();
    counter->initializeWithPane(layout, window);
    if (mCounters.mPtrNum < mCounters.mPtrNumMax) mCounters.mPtrs[mCounters.mPtrNum++] = counter;
    counter = new LiverYellowCounter();
    counter->initializeWithPane(layout, window);
    if (mCounters.mPtrNum < mCounters.mPtrNumMax) mCounters.mPtrs[mCounters.mPtrNum++] = counter;
    counter = new LiverPurpleCounter();
    counter->initializeWithPane(layout, window);
    if (mCounters.mPtrNum < mCounters.mPtrNumMax) mCounters.mPtrs[mCounters.mPtrNum++] = counter;
    nw::lyt::Pane* pane = layout->findPane("N_KimoPos_00");
    if (pane) sSingleLiverPosition = pane->mTranslate;
    if (layout) sead::FormatFixedSafeString<32>("share[%s]", layout->mName.cstr());
    mLayout = layout;
    mFlags |= 0x18;
    setShown(0);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
}
