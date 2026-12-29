void FloorNumber::updateText()
{
    if (mText == NULL) return;
    sead::FixedSafeString<16> label;
    s32 floor = mFloor;
    if (floor == 0) return;
    if (floor > 0) {
        label.format("FloorNum_%dF", floor);
    } else {
        label.format("FloorNum_B%d", -floor);
    }
    MessageInfo message;
    if (!sMessageMgr->getMessage(&message, sFloorNumberTLayoutName, label)) message.mText = sFloorNumberMissingText;
    mText->setString(message.mText, 0);
}
