#include "Menu/ShadowLinkPanelParts.hpp"

#include "Hud/NumberWidget.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Message/MessageWriter.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ShadowLinkPanel::ShadowLinkPanel(const sead::SafeString& messageFile)
{
    mMessageFile.mStringTop = messageFile.mStringTop;
    mReward = 0;
    mShownReward = 0.0f;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mPlayerNameText = NULL;
    mMedalNumText = NULL;
    mUserNameText = NULL;
    mRoomText = NULL;
    mRewardCounter = new NumberWidget(3);
    mLifeGauge = NULL;
    mItemIconNum = 0;
    mItemIcons = NULL;
    mItemButtonNum = 0;
    mItemButtons = NULL;
    mShoulderButtonNum = 0;
    mShoulderButtons = NULL;
    mPowerUpPlaces.mPtrNum = 0;
    mPowerUpPlaces.mPtrNumMax = 0;
    mPowerUpPlaces.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mPowerUpPlaces)->setBuffer(3, (void*)mPowerUpPlaceBuffer);
    mPowerUpPanes.mPtrNum = 0;
    mPowerUpPanes.mPtrNumMax = 0;
    mPowerUpPanes.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mPowerUpPanes)->setBuffer(3, (void*)mPowerUpPaneBuffer);
    mRewardRank = 0;
    mCreatedParts = 0;
    mHeartLineAnims[0] = NULL;
    s32 v5 = 0;
    s32 v6 = 0;
    mHeartLineAnims[1] = NULL;
    do {
        mHeartPanes[v5] = NULL;
        v6 += 2;
        mHeartPanes[v5 + 1] = NULL;
        v5 += 2;
    } while (v6 < 0x14);
    mRankAnims[0] = NULL;
    mRankAnims[1] = NULL;
    mRankAnims[2] = NULL;
    mRankAnims[3] = NULL;
}
