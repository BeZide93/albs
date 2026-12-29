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

static void showText(GameTextBox* textBox, MessageWriter* writer, MessageInfo* message)
{
    writer->start(message);
    writer->mDrawnLineNum = 0;
    writer->mDrawnPauseNum = 0;
    textBox->setString(writer->mText, 0, writer->mTextSize / 2);
}

void MainSystemItemTutorial::showItem()
{
    mItemIcon.setItem(mItem, 0);
    ItemIconKind kind = getUsableItemIconKind((ItemId)mItem);
    if ((u32)kind < 32) {
        MessageInfo message;
        sead::FixedSafeString<64> label;
        label.format("is_name_%s", sItemMessageNames[kind]);
        appendLevelSuffix(&label);
        if (sMessageMgr->getMessage(&message, sItemSelectFileName, label)) {
            showText(mNameText, mNameWriter, &message);
            showPane(mLayout, mNameText);
        } else {
            hidePane(mNameText);
        }

        label.format("is_instruction_%s", sItemMessageNames[kind]);
        appendLevelSuffix(&label);
        if (sMessageMgr->getMessage(&message, sItemSelectFileName, label)) {
            showText(mInstructionText, mInstructionWriter, &message);
            showPane(mLayout, mInstructionText);
        } else {
            hidePane(mInstructionText);
        }
    } else {
        hidePane(mNameText);
        hidePane(mInstructionText);
    }
    mShownItem = mItem;
}
