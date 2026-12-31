static void hidePane(nw::lyt::Pane* pane)
{
    if (pane != NULL && (pane->mFlags & 1) != 0) pane->mFlags &= ~1;
}

static void showPane(AnimLayout* layout, nw::lyt::Pane* pane)
{
    if (pane != NULL && (pane->mFlags & 1) == 0) {
        pane->mFlags |= 1;
        layout->mFlags |= 2;
    }
}

static void setPaneX(nw::lyt::Pane* pane, f32 x)
{
    if (pane != NULL) {
        pane->mTranslate.x = x;
        pane->mFlags |= 0x10;
    }
}

void GuideWindow::updateText()
{
    if ((u32)mKind >= 2) {
        hidePane(mTextBox);
        hidePane(mShadowTextBox);
        mKind = -1;
        return;
    }
    showPane(mLayout, mTextBox);
    showPane(mLayout, mShadowTextBox);

    MessageInfo message;
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    message.mIndex = -1;
    sMessageMgr->getMessage(&message, sGuideWindowName, sGuideMessageLabels[mKind]);
    sead::WFixedSafeString<64> text;
    message.copyText(&text);
    mTextBox->setString(text.cstr(), 0, text.calcLength());
    mShadowTextBox->setString(text.cstr(), 0, text.calcLength());

    // The arrows stand on both sides of the text.
    nw::ut::Rect rect = getTextDrawRect(mTextBox);
    f32 x = 10.0f + (rect.mRight - rect.mLeft) * 0.5f;
    setPaneX(mLayout->findPane("P_ArrowR_00"), x);
    setPaneX(mLayout->findPane("P_ArrowRS_00"), x);
    setPaneX(mLayout->findPane("P_ArrowL_00"), -x);
    setPaneX(mLayout->findPane("P_ArrowLS_00"), -x);
}
