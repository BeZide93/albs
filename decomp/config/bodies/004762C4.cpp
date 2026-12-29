void DungeonMapFloorButton::updateFloorText()
{
    if (mFloorText == NULL) return;
    sead::FixedSafeString<16> label;
    s32 floor = mFloor;
    if (floor == 0) return;
    if (floor > 0) {
        label.format("FloorNum_%dF", floor);
    } else {
        label.format("FloorNum_B%d", -floor);
    }
    MessageInfo message;
    if (!sMessageMgr->getMessage(&message, "Gm_FloorNumberT", label)) message.mText = sFloorButtonMissingText;
    mFloorText->setString(message.mText, 0);

    // A text that is too wide gets narrower letters.
    f32 width = mFloorText->mOriginalFontSize.x;
    f32 height = mFloorText->mOriginalFontSize.y;
    f32 rate = getTextWidthRate((TextSpan*)&message, mFloorText->mFont, 28.0f);
    if (rate > 1.0f) width = mFloorText->mOriginalFontSize.x * (rate > 1.23f ? 0.65f : 0.8f);
    bool isChanged = mFloorText->mFontSize.x != width || mFloorText->mFontSize.y != height;
    mFloorText->mTextFlags |= isChanged << 2;
    if (isChanged) {
        mFloorText->mFontSize.x = width;
        mFloorText->mFontSize.y = height;
    }
}
