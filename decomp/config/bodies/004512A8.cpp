SellKimo::SellKimo()
    : LayoutWindow(1)
{
    s32 paneName[7];
    f32 x;
    mStateMachine.mOwner = NULL;
    mKimoPanes.mPtrNum = 0;
    mKimoPanes.mPtrNumMax = 0;
    mKimoPanes.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mKimoPanes)->setBuffer(3, (void*)mKimoPaneBuffer);
    mButtons.mPtrNum = 0;
    mButtons.mPtrNumMax = 0;
    mButtons.mPtrs = NULL;
    mButtons.setBuffer(5, (void*)mButtonBuffer);
    mShownButtons.mPtrNum = 0;
    mShownButtons.mPtrNumMax = 0;
    mShownButtons.mPtrs = NULL;
    mShownButtons.setBuffer(5, (void*)mShownButtonBuffer);
    mKimoButtons.mPtrNum = 0;
    mKimoButtons.mPtrNumMax = 0;
    mKimoButtons.mPtrs = NULL;
    mKimoButtons.setBuffer(3, (void*)mKimoButtonBuffer);
    mButtonsOutAnim.mMode = 0;
    mButtonsOutAnim.mIndex = -1;
    mButtonsOutAnim.mFrame = 0.0f;
    mButtonsOutAnim.mLayout = NULL;
    mMessageAnim.mMode = 0;
    mMessageAnim.mIndex = -1;
    mMessageAnim.mFrame = 0.0f;
    mMessageAnim.mLayout = NULL;
    mSelected = NULL;
    mPrevSelected = NULL;
    mPriceWriter = new MessageWriter(0x400, NULL, false);
    mPriceText = NULL;
    mMessageText = NULL;
    mPriceBlue = 0;
    mPriceYellow = 0;
    mPricePurple = 0;
    mShownPrice = 0;
    mKindNum = 0;
    mCursorPlaces = 0;
    mIsCanceled = false;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_SelectWait, "cState_SelectWait", &SellKimo::enterSelectWait, &SellKimo::executeSelectWait, NULL);
    mStateMachine.registerState(cState_SelectChange, "cState_SelectChange", &SellKimo::enterSelectChange, &SellKimo::executeSelectChange, NULL);
    mStateMachine.registerState(cState_DecideAnim, "cState_DecideAnim", &SellKimo::enterDecideAnim, &SellKimo::executeDecideAnim, NULL);
    mStateMachine.registerState(cState_DecideWait, "cState_DecideWait", &SellKimo::enterDecideWait, &SellKimo::executeDecideWait, NULL);
    mStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &SellKimo::enterBtnIn, &SellKimo::executeBtnIn, NULL);
    SellKimoTextSearcher textSearcher;
    init(sSellKimoName, &textSearcher);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    for (s32 i = 0; i < 4; i++) {
        layout->addTrack(i, sSellKimoTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mMessageAnim.mLayout = layout;
    mMessageAnim.mIndex = 3;
    mMessageAnim.mMode = 0;
    for (s32 kindIndex = 0; kindIndex != 3; kindIndex++) {
        s32 kindNum = kindIndex + 1;
        KimoPositions* kimoPositions = &mKimoPositions[kindIndex];
        if (kindNum > 0) {
            void* positions = operator new[](kindNum * 0xC, NULL, 4);
            if (positions) {
                kimoPositions->mPositions = (sead::Vector3f*)positions;
                kimoPositions->mNum = kindNum;
            }
        }
        for (s32 j = 0; j < kindNum; j++) {
            new (paneName) sead::FormatFixedSafeString<16>("P_KimoPos%d_%02d", kindNum, j);
            nw::lyt::Pane* pane = layout->findPane(*(sead::SafeString*)paneName);
            if (!pane) {
                KimoPositions* kimoPositions2 = &mKimoPositions[kindIndex];
                sead::Vector3f* vector3f = (u32)kimoPositions2->mNum <= (u32)j ? kimoPositions2->mPositions : &kimoPositions2->mPositions[j];
                if ((sZeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
                    sZeroVector3.x = 0.0f;
                    sZeroVector3.y = 0.0f;
                    sZeroVector3.z = 0.0f;
                }
                vector3f->x = sZeroVector3.x;
                vector3f->y = sZeroVector3.y;
                vector3f->z = sZeroVector3.z;
            } else {
                KimoPositions* kimoPositions3 = &mKimoPositions[kindIndex];
                sead::Vector3f* vector3f2 = (u32)kimoPositions3->mNum > (u32)j ? &kimoPositions3->mPositions[j] : kimoPositions3->mPositions;
                vector3f2->x = pane->mTranslate.x;
                vector3f2->y = pane->mTranslate.y;
                vector3f2->z = pane->mTranslate.z;
            }
        }
    }
    for (s32 k = 0; k < 3; k++) {
        sead::SafeString* safeString = &sSellKimoTPartsNames[k];
        nw::lyt::Pane* pane2 = layout->findPane(*safeString);
        mKimoPanes.pushBack(pane2);
        KimoSelector* kimoButton = new KimoSelector(layout, *safeString);
        s32 v22 = data_006A66E0;
        s32 v23 = data_006A66E4;
        field<s32>(kimoButton, 0x54) = (s32)this;
        field<s32>(kimoButton, 0x58) = v22;
        field<s32>(kimoButton, 0x5C) = v23;
        field<u8>(field<s32>(kimoButton, 0x14), 0x14) = k;
        s32 ptrNum2 = mButtons.mPtrNum;
        if (ptrNum2 < mButtons.mPtrNumMax) {
            mButtons.mPtrs[ptrNum2] = kimoButton;
            mButtons.mPtrNum++;
        }
        s32 ptrNum3 = mKimoButtons.mPtrNum;
        if (ptrNum3 < mKimoButtons.mPtrNumMax) {
            mKimoButtons.mPtrs[ptrNum3] = kimoButton;
            mKimoButtons.mPtrNum++;
        }
    }
    for (s32 m = 0; m < 2; m++) {
        void* shoulderButton = new ShadowLinkItemButton();
        ((ShadowLinkItemButton*)shoulderButton)->create(layout, sSellKimoTShoulderButtonNames[m], true, (s8)(m + 3));
        if (m == 0) {
            field<s32>(shoulderButton, 0x18) |= 64;
            field<s32>(field<s32>(shoulderButton, 0x14), 0x10) = 2;
        }
        s32 ptrNum4 = mButtons.mPtrNum;
        if (ptrNum4 < mButtons.mPtrNumMax) {
            mButtons.mPtrs[ptrNum4] = shoulderButton;
            mButtons.mPtrNum++;
        }
    }
    nw::lyt::Pane* pane3 = layout->findPane("T_RupeeNum_00");
    if (pane3) {
        s32 runtimeTypeInfo = pane3->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L20E;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane3 = NULL;
L20E:;
    mPriceText = (nw::lyt::TextBox*)pane3;
    nw::lyt::Pane* pane4 = layout->findPane(sSellKimoMessagePaneName);
    if (pane4) {
        s32 runtimeTypeInfo7 = pane4->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sTextBoxTypeInfo) goto L220;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane4 = NULL;
L220:;
    mMessageText = (nw::lyt::TextBox*)pane4;
    addToDrawList(2);
}
