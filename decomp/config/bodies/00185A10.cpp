bool NpcKokkoBig::playAnimByName(const sead::SafeString& name)
{
    if (!NpcBase::playAnimByName(name)) return false;
    if (name.isEqual("dance")) {
        AnimRequest request(0, 0, false);
        mExtraAnimator->play(&request);
        mExtraAnimator->setFrame(0.0f, 1.0f);
    } else {
        mExtraAnimator->setFrame(0.0f, 1.0f);
        updateExtraAnim();
        AnimRequest request(-1, 10, false);
        mExtraAnimator->setRequest(&request);
    }
    return true;
}
