// The pane as a text box, or NULL if it is none.
static GameTextBox* toTextBox(nw::lyt::Pane* pane)
{
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sTextBoxTypeInfo) return (GameTextBox*)pane;
        }
    }
    return NULL;
}

void ShadowLinkPanel::setTextBoxes(AnimLayout* layout, const sead::SafeString& playerName, const sead::SafeString& medalNum)
{
    if (layout == NULL) return;
    mPlayerNameText = toTextBox(layout->findPane(playerName.cstr()));
    if (medalNum.mStringTop[0] != '\0') mMedalNumText = toTextBox(layout->findPane(medalNum.cstr()));
}
