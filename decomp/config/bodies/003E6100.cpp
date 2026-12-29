void nn::hid::TouchPanelLifoRing::read(nn::hid::TouchPanelStatus* out, s32 num, s32* outReadNum, s64* tick, s32* index)
{
    *outReadNum = 0;
    if (num <= 0) return;
    if (num > 7) num = 7;

    // The system writes the ring at any time: what was read counts only if the ring is the same afterward.
    const volatile nn::hid::TouchPanelLifoRing* ring = this;
    s32 startIndex;
    s32 latestIndex;
    s32 readNum;
    s64 newTick;
    s64 previousTick;
    do {
        startIndex = ring->mIndex;
        newTick = ring->mTick;
        previousTick = ring->mPreviousTick;
        if (startIndex < 0) return;
        latestIndex = startIndex;
        if (startIndex == 0 && newTick == previousTick) {
            if (newTick < 0) return;
            latestIndex = 7;
        }

        if (*tick >= newTick) {
            readNum = latestIndex - *index;
        } else if (previousTick < 0) {
            readNum = latestIndex + 1;
        } else if (*tick < previousTick) {
            readNum = num;
        } else {
            readNum = latestIndex - *index + 8;
        }
        if (readNum > num) readNum = num;

        for (s32 i = 0; i < readNum; i++) {
            const volatile nn::hid::TouchPanelStatus& status = ring->mStatuses[(latestIndex - i + 8) % 8];
            out[i].mX = status.mX;
            out[i].mY = status.mY;
            out[i].mIsTouched = status.mIsTouched;
        }
    } while (ring->mIndex != startIndex || ring->mTick != newTick || ring->mPreviousTick != previousTick);

    *outReadNum = readNum;
    *tick = newTick;
    *index = latestIndex;
}
