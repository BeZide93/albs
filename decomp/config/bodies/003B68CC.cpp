ShadowLinkItemButton::ShadowLinkItemButton()
    : mItemIcon(NULL),
      mItemNum(0),
      mPrevItemIndex(-1),
      mItemIndex(-1),
      mOtherItemIndex(-1),
      mButtonState(0),
      mIsItemChangeable(true)
{
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ShadowLinkItemButton::enterIdle, &ShadowLinkItemButton::executeIdle, NULL);
    mStateMachine.registerState(cState_PlayAnim, "cState_PlayAnim", &ShadowLinkItemButton::enterPlayAnim, &ShadowLinkItemButton::executePlayAnim, NULL);
    mStateMachine.registerState(cState_SelectItem, "cState_SelectItem", &ShadowLinkItemButton::enterSelectItem, &ShadowLinkItemButton::executeSelectItem, NULL);
    mStateMachine.registerState(cState_Scroll, "cState_Scroll", &ShadowLinkItemButton::enterScroll, &ShadowLinkItemButton::executeScroll, NULL);
}
