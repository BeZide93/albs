MosaicOutWhiteFader::MosaicOutWhiteFader(sead::TaskConstructArg* arg) : MosaicFader(arg)
{
    mCapture->mFadesToBlack = false;
}
