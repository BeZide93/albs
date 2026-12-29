StageMosaicOutWhiteFader::StageMosaicOutWhiteFader(sead::TaskConstructArg* arg) : StageMosaicFader(arg)
{
    mCapture->mFadesToBlack = false;
}
