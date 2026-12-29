void DemoActor::startFade(s32 frameNum, f32 start, f32 end)
{
    if (frameNum == 0) {
        mIsFading = false;
        mFade = end;
        mModel->setDrawAlpha(0, end);
        return;
    }
    if (start < 0.0f) start = mFade;
    mFadeFrame = 0;
    mFadeStart = start;
    mFadeEnd = end;
    mFadeFrameNum = frameNum;
    mIsFading = true;
}
