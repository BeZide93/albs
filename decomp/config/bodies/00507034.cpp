void MassRupee::calc()
{
    s32 b48[4];
    sead::Vector3f vector;
    s32 newState;
    MassRupeeUnit* massRupeeUnit3;
    MassBlock* p;
    LightTransition* transition;
    MassBlock* p2;
    f32 x;
    s32 i = -1;
    s32 index = 0;
    s32 size = mUnits.mSize;
    MassRupeeUnit* buffer = mUnits.mBuffer;
    if (size != 0) {
        field<s32>(b48, 0xC) = (s32)data_006F5988;
        do {
            s32 ptrNum = mBlocks.mPtrNum;
            i++;
            MassRupeeUnit* unit = &buffer[index];
            MassBlock* block = mBlocks.at(i);
            MassRupeeState state = unit->mState;
            if (state == cMassRupeeState_Wait) {
                unit->mHitInfo->reset();
                s32 v3 = index * 3;
                checkHitInRoom((CollisionShape*)field<s32>(buffer, v3 * 16 + 0xC), (ContactDelegate*)((u8*)buffer + v3 * 16 + 0x14), 0x1F00, NULL, NULL);
                MassRupeeUnit* massRupeeUnit2 = &buffer[index];
                HitKind kind = massRupeeUnit2->mHitInfo->mKind;
                if (kind == cHitKind_Body || kind == cHitKind_Sword) {
                    ((EventPlayer*)((u8*)((u32)mBlockEvents.mPtrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL) + 0x4))->setVariation((s16)((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mColorFrame);
                    xlink::UserInstanceELink* userInstanceELink = (xlink::UserInstanceELink*)field<s32>((u32)mBlockEvents.mPtrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL, 0x24);
                    if (userInstanceELink) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b48, userInstanceELink, "Get");
                    newState = 1;
                    massRupeeUnit3 = &buffer[index];
                } else {
                    if (kind != cHitKind_HookShot && kind != cHitKind_Boomerang) {
                        s32 ptrNum2 = mBlocks.mPtrNum;
                        MassBlock* massBlock2 = mBlocks.at(i);
                        if (massBlock2->mFlagNums[1] == 0) goto L113;
                        MassBlock* massBlock3 = (u32)ptrNum2 > (u32)i ? mBlocks.unsafeAt(i) : NULL;
                        if (massBlock3->mArgs[3] != 0) goto L113;
                        s32 v17 = i;
                        if ((u32)ptrNum2 > (u32)v17) {
                            p = mBlocks.unsafeAt(i);
                        } else {
                            p = NULL;
                        }
                        bool isReleased = ((u32)ptrNum2 > (u32)v17 ? mBlocks.unsafeAt(i) : NULL)->isFlagOn(((u32)ptrNum2 > (u32)v17 ? mBlocks.unsafeAt(i) : NULL)->mFlagNums[1], p->mFlagKinds[1]);
                        if (!isReleased) goto L113;
                        MassRupeeUnit* massRupeeUnit4 = &buffer[index];
                        massRupeeUnit4->mModel->setVisible(false);
                        massRupeeUnit4->mShadow->setVisible(false);
                        (mBlocks.at(i))->setFlag(0, true);
                        vector.x = 0.0f;
                        vector.y = 0.3f;
                        vector.z = 0.0f;
                        spawnRupee(&block->mPosition, ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mKind, 4, &vector, -1);
                        buffer[index].mState = cMassRupeeState_Gone;
                        goto L113;
                    }
                    massRupeeUnit2->mModel->setVisible(false);
                    massRupeeUnit2->mShadow->setVisible(false);
                    (mBlocks.at(i))->setFlag(0, true);
                    spawnRupee(&block->mPosition, ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mKind, 0, (sead::Vector3f*)&sead::Vector3f::zero, -1);
                    newState = 2;
                    massRupeeUnit3 = &buffer[index];
                }
                massRupeeUnit3->mState = (MassRupeeState)newState;
            } else if (state == cMassRupeeState_Taken) {
                s32 isAdded = sPlayerMgr->addRupees((s16)((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mAmount);
                if (isAdded != 0) {
                    MassRupeeUnit* massRupeeUnit5 = &buffer[index];
                    massRupeeUnit5->mModel->setVisible(false);
                    massRupeeUnit5->mShadow->setVisible(false);
                    field<s32>(b48, 0x0) = field<s32>(b48, 0xC);
                    field<s32>(b48, 0x4) = (s32)"SE_PL_RUPEE_GET";
                    sSoundMgr->playSystemSE(*(sead::SafeString*)b48, NULL);
                    (mBlocks.at(i))->setFlag(0, true);
                    buffer[index].mState = cMassRupeeState_Gone;
                }
            } else {
                if (state == cMassRupeeState_Gone) goto L129;
                if (state == cMassRupeeState_Hidden) {
                    s32 v37 = i;
                    if ((u32)ptrNum > (u32)v37) {
                        p2 = mBlocks.unsafeAt(i);
                    } else {
                        p2 = NULL;
                    }
                    bool hasAppeared = ((u32)ptrNum > (u32)v37 ? mBlocks.unsafeAt(i) : NULL)->isFlagOn(((u32)ptrNum > (u32)v37 ? mBlocks.unsafeAt(i) : NULL)->mFlagNums[1], p2->mFlagKinds[1]);
                    if (hasAppeared) {
                        MassRupeeUnit* massRupeeUnit6 = &buffer[index];
                        massRupeeUnit6->mModel->setVisible(true);
                        massRupeeUnit6->mShadow->setVisible(true);
                        buffer[index].mState = cMassRupeeState_Wait;
                    }
                }
            }
        L113:;
            transition = sLightMgr->mTransition;
            if (transition) {
                DarkLightFollower* darkLights = transition->mDarkLights;
                if (darkLights && darkLights->mEntryNum != 0) {
                    bool canBeSeen = isLit(index, buffer);
                    MassRupeeUnit* massRupeeUnit7 = &buffer[index];
                    if (!canBeSeen) {
                        massRupeeUnit7->mIsUnlit = true;
                    } else {
                        massRupeeUnit7->mIsUnlit = false;
                    }
                    updateAlpha(index, buffer);
                }
            }
        L129:;
            index++;
        } while (index != size);
    }
    f32 twinkleFrame = mTwinkleFrame;
    bool v48 = mIsTwinkleLoop;
    f32 frame = twinkleFrame + mTwinkleSpeed;
    mTwinklePrevFrame = twinkleFrame;
    mTwinkleFrame = frame;
    f32 twinkleEndFrame = mTwinkleEndFrame;
    if (!v48) {
        if (frame > twinkleEndFrame) {
            mTwinkleFrame = twinkleEndFrame;
        } else {
            if (!(frame > 0.0f)) frame = 0.0f;
            mTwinkleFrame = frame;
        }
    } else if (!(frame > twinkleEndFrame)) {
        if (frame < 0.0f) {
            mTwinkleLoopNum++;
            mTwinkleFrame = frame + twinkleEndFrame;
        }
    } else {
        mTwinkleLoopNum++;
        mTwinkleFrame = frame - twinkleEndFrame;
    }
    for (s32 j = 0; j < 8; j++) {
        H3dMaterialStates** states = &mColorStates[safeIndex(j, 8)];
        if (*states) {
            mTwinkleAnim->bind(mModelData->mModel, mColorStates[safeIndex(j, 8)]);
            applyMaterialAnim(mColorStates[safeIndex(j, 8)], mTwinkleAnim, &mTwinkleCaches, mTwinkleFrame);
        }
    }
}
