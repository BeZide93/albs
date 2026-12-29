// Prints a number where the text has the next mark, by the format that stands there.
static sead::PrintFormatter* print(sead::PrintFormatter* formatter, s32 value)
{
    char mark[32];
    if (formatter->proceedToFormatMark(mark)) printInt(&value, mark[0] == '\0' ? NULL : mark, formatter->mOutput);
    return formatter;
}

void EnemyDeguRockJointCallback::findJoints()
{
    for (u32 i = 0; i < 6; i++) {
        sead::FixedSafeString<32> name;
        sead::PrintFormatter formatter(&name);
        print(formatter.print("head%d"), i + 1)->flush();
        mNeckJoints[i] = mModel->findJoint(name.cstr());
        mModel->mSkeletonState->mTransforms[mNeckJoints[i]].mFlags |= 0x10;
    }

    mRootJoint = mModel->findJoint("skl_root");
    mModel->mSkeletonState->mTransforms[mRootJoint].mFlags |= 0x10;
    mForeheadJoint = mModel->findJoint("forehead");
}
