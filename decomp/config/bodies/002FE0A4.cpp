
void MosaicCapture::executeReady()
{
    if (mStep != 0 && mStep < mStepNum) {
        s32 startLine = (8 - mStripsLeft) * sMosaicStripLines;
        s32 endLine = startLine + sMosaicStripLines;
        s32 cellSize = sMosaicCellSizes[mIsFadeIn ? mStepNum - mStep - 1 : mStep - 1];
        f32 brightness = (f32)(mIsFadeIn ? mStep + 1 : mStepNum - mStep) / mStepNum;
        for (s32 eye = 0; eye < 2; eye++) {
            drawMosaic(mMosaicTextures[eye], mTextures[eye * 2], startLine, brightness, endLine, cellSize, cellSize);
        }
        mStripsLeft--;
    } else if (mStep == mStepNum) {
        if (--mStripsLeft < 0) mStripsLeft = 0;
    }
}
