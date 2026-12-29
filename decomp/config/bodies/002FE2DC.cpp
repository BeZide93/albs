
void MosaicCapture::enterReady()
{
    mStep = 1;
    mStripsLeft = 8;
    sTaskRender->setWorldHidden(true, true);
    s32 cellSize;
    f32 brightness;
    if (mIsFadeIn) {
        cellSize = sMosaicCellSizes[mStepNum];
        brightness = 1.0f / mStepNum;
    } else {
        cellSize = 8;
        brightness = (f32)(mStepNum - 1) / mStepNum;
        mStep++;
    }
    for (s32 eye = 0; eye < 2; eye++) {
        drawMosaic(mMosaicTextures[eye], mTextures[eye * 2], 0, brightness, 400, cellSize, cellSize);
    }
    CaptureTexture* textures[] = { mMosaicTextures[0], mMosaicTextures[1] };
    convertTextures(textures);
}
