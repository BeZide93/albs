void ItemMenu::exitCourse()
{
    if (mGuideMask != NULL) {
        mGuideMask->removeFromDrawList();
        delete mGuideMask;
        mGuideMask = NULL;
    }
    if (mGuideX != NULL) {
        mGuideX->removeFromDrawList();
        delete mGuideX;
        mGuideX = NULL;
    }
    if (mGuideY != NULL) {
        mGuideY->removeFromDrawList();
        delete mGuideY;
        mGuideY = NULL;
    }
    unk310 = 0;
}
