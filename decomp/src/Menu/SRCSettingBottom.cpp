#include "Menu/ShadowLinkSettingModel.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/RenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/EmptyFunction.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCSettingBottom.hpp"
#include "Menu/SRCSettingTop.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/ScreenB.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Message/MessageWriter.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

void func_00231994();
extern s32 sSRCSettingBCameraFovyGuard;
extern f32 sSRCSettingBCameraFovy;

void SRCSettingBottom::leave()
{
    giveUpInput();
    removeFromDrawList();
    if (mNoInfoText) {
    }
    mModel->hide();
}

void ShadowLinkSettingModel::hide()
{
    mPlayerModel->setVisible(false);
    s32 playerAdjust = mSetScreenVisibleAdjust;
    s32 playerModel = (s32)((u8*)mPlayerModel + (playerAdjust >> 1));
    ((void (*)(s32, s32))((playerAdjust & 1) == 0 ? mSetScreenVisibleFunc : field<s32>(field<s32>(playerModel, 0x0), mSetScreenVisibleFunc)))(playerModel, 0);
    ActorModel* shieldModel = mShieldModel;
    if (shieldModel) {
        shieldModel->setVisible(false);
        s32 shieldAdjust = mSetScreenVisibleAdjust;
        s32 visibleShield = (s32)((u8*)mShieldModel + (shieldAdjust >> 1));
        ((void (*)(s32, s32))((shieldAdjust & 1) == 0 ? mSetScreenVisibleFunc : field<s32>(field<s32>(visibleShield, 0x0), mSetScreenVisibleFunc)))(visibleShield, 0);
    }
    mSwordModel->setVisible(false);
    s32 swordAdjust = mSetScreenVisibleAdjust;
    s32 visibleSword = (s32)((u8*)mSwordModel + (swordAdjust >> 1));
    ((void (*)(s32, s32))((swordAdjust & 1) == 0 ? mSetScreenVisibleFunc : field<s32>(field<s32>(visibleSword, 0x0), mSetScreenVisibleFunc)))(visibleSword, 0);
}

void ShadowLinkSettingModel::setSword(s32 level)
{
    ActorModel* swordModel = mSwordModel;
    s32 index = (u32)level >= 4 ? 0 : level;
    bool isVisible = swordModel->mIsVisible;
    swordModel->setVisible(false);
    ActorModel* newModel = mSwordModels.unsafeAt(index);
    mSwordModel = newModel;
    newModel->setVisible(isVisible);
    f32 frame = index == 0 ? 0.0f : 1.0f;
    AnimTrack* track = mSheathAnimator->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
    mSheathAnimator->update();
    mFlags &= ~2;
}

void SRCSettingTop::enterDecidePause()
{
    mModel->playPose(1, 1);
}

void ShadowLinkSettingModel::playPose(u8 pose, s32 blends)
{
    AnimRequest* request;
    u8 index;
    void* animator;
    ActorModel* shieldModel = mShieldModel;
    if (pose >= 2) pose = 0;
    mPose = pose;
    s32 isShieldShown = shieldModel ? 1 : 0;
    if (blends == 0) {
        AnimRequest animRequest(isShieldShown, 0, false);
        request = &animRequest;
        index = mPose;
        if ((u32)mPoseAnimators.mPtrNum > index) goto L15;
    } else {
        AnimRequest animRequest(isShieldShown, 0xA, false);
        request = &animRequest;
        index = mPose;
        if ((u32)mPoseAnimators.mPtrNum > index) goto L15;
    }
    animator = NULL;
    goto L19;
L15:;
    animator = mPoseAnimators.mPtrs[index];
L19:;
    ((Animator*)animator)->play(request);
    mFlags &= ~2;
}

void ShadowLinkSettingModel::setShield(s32 level)
{
    AnimRequest request(1, 0, false);
    u8 pose = mPose;
    ((u32)mPoseAnimators.mPtrNum > pose ? (Animator*)mPoseAnimators.mPtrs[pose] : NULL)->play(&request);
    ActorModel* shieldModel = mShieldModel;
    bool isVisible = false;
    if (shieldModel) {
        isVisible = shieldModel->mIsVisible;
        shieldModel->setVisible(false);
    }
    ActorModel* newModel = mShieldModels.unsafeAt(((u32)level >= 3 ? 0 : level));
    mShieldModel = newModel;
    if (newModel) newModel->setVisible(isVisible);
    mFlags &= ~2;
}

void ShadowLinkSettingModel::setClothes(s32 level)
{
    f32 newFrame;
    AnimTrack* track = mClothesAnimator->mTracks;
    f32 frame = track->mFrame;
    if ((u32)level >= 4) {
        newFrame = 0.0f;
        if (frame == newFrame) goto L14;
    } else {
        newFrame = (f32)(u32)level;
        if (frame == newFrame) goto L14;
    }
    track->mFrame = newFrame;
    track->mIsFrameSet = true;
L14:;
    mClothesAnimator->update();
    mFlags &= ~2;
}

void ShadowLinkSettingModel::setPoseFrame(f32 frame)
{
    u8 pose = mPose;
    s32 track = field<s32>((u32)mPoseAnimators.mPtrNum > pose ? mPoseAnimators.mPtrs[pose] : NULL, 0x14);
    if (field<f32>(track, 0x8) != frame) {
        field<f32>(track, 0x8) = frame;
        field<u8>(track, 0x26) = 1;
    }
    mFlags &= ~2;
}

void ShadowLinkSettingModel::setBoots(s32 hasBoots)
{
    f32 frame = hasBoots != 0 ? 1.0f : 0.0f;
    AnimTrack* track = mBootsAnimator->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
    mBootsAnimator->update();
    mFlags &= ~2;
}

void ShadowLinkSettingModel::show()
{
    mPlayerModel->setVisible(true);
    s32 playerAdjust = mSetScreenVisibleAdjust;
    s32 visiblePlayer = (s32)((u8*)mPlayerModel + (playerAdjust >> 1));
    ((void (*)(s32, s32))((playerAdjust & 1) == 0 ? mSetScreenVisibleFunc : field<s32>(field<s32>(visiblePlayer, 0x0), mSetScreenVisibleFunc)))(visiblePlayer, 1);
    ActorModel* shieldModel = mShieldModel;
    if (shieldModel) {
        shieldModel->setVisible(true);
        s32 shieldAdjust = mSetScreenVisibleAdjust;
        s32 visibleShield = (s32)((u8*)mShieldModel + (shieldAdjust >> 1));
        ((void (*)(s32, s32))((shieldAdjust & 1) == 0 ? mSetScreenVisibleFunc : field<s32>(field<s32>(visibleShield, 0x0), mSetScreenVisibleFunc)))(visibleShield, 1);
    }
    mSwordModel->setVisible(true);
    s32 swordAdjust = mSetScreenVisibleAdjust;
    s32 visibleSword = (s32)((u8*)mSwordModel + (swordAdjust >> 1));
    ((void (*)(s32, s32))((swordAdjust & 1) == 0 ? mSetScreenVisibleFunc : field<s32>(field<s32>(visibleSword, 0x0), mSetScreenVisibleFunc)))(visibleSword, 1);
    mAngle = 0;
    mFlags = mFlags & ~2 | 1;
    ActorModel* playerModel = mPlayerModel;
    playerModel->mFlags |= 0x2000;
    ActorModel* shieldModel2 = mShieldModel;
    if (shieldModel2) shieldModel2->mFlags |= 0x2000;
    ActorModel* swordModel = mSwordModel;
    swordModel->mFlags |= 0x2000;
    update();
}

void ShadowLinkSettingModel::update()
{
    sead::Vector3f up;
    sead::Matrix34f rotation;
    sead::Quatf quat;
    f32 x;
    ActorModel* playerModel = mPlayerModel;
    if (playerModel->mIsVisible == 1) {
        u8 flags = mFlags;
        if ((flags & 4) != 0 || (flags & 2) == 0) {
            mClothesAnimator->apply(playerModel, 0);
            mBootsAnimator->apply(mPlayerModel, 0);
            mBraceletAnimator->apply(mPlayerModel, 0);
            mSheathAnimator->apply(mPlayerModel, 0);
            Animator* blinkAnimator = mBlinkAnimator;
            if (blinkAnimator) {
                blinkAnimator->update();
                mBlinkAnimator->apply(mPlayerModel, 0);
            }
            if ((mFlags & 4) != 0) {
                u8 pose = mPose;
                ((u32)mPoseAnimators.mPtrNum > pose ? (Animator*)mPoseAnimators.mPtrs[pose] : NULL)->update();
            }
            void* playedAnimator = (void*)mPose;
            s32 animatorNum = mPoseAnimators.mPtrNum;
            void* index = playedAnimator;
            if ((u32)animatorNum > (u32)(s32)index) playedAnimator = mPoseAnimators.mPtrs[(s32)playedAnimator];
            ActorModel* playerModel2 = mPlayerModel;
            if ((u32)animatorNum <= (u32)(s32)index) playedAnimator = NULL;
            ((Animator*)playedAnimator)->apply(playerModel2, 0);
            if ((mFlags & 1) != 0) {
                up.x = 0.0f;
                up.y = 1.0f;
                up.z = 0.0f;
                makeQuat(&quat, &up, mAngle);
                makeRotation(&rotation, &quat);
                ActorModel* playerModel3 = mPlayerModel;
                playerModel3->mFlags |= 0x40000000;
                copyMatrix(&playerModel3->mMatrix, &rotation);
                mFlags &= ~1;
            }
            mPlayerModel->updateMatrix();
            s32 leftHandJoint = mLeftHandJoint;
            if (leftHandJoint >= 0) {
                ActorModel* swordModel = mSwordModel;
                sead::Matrix34f* swordMatrix = &mPlayerModel->mSkeletonState->mMatrices[leftHandJoint];
                swordModel->mFlags |= 0x40000000;
                copyMatrix(&swordModel->mMatrix, swordMatrix);
                mSwordModel->updateMatrix();
            }
            s32 rightHandJoint = mRightHandJoint;
            if (rightHandJoint >= 0) {
                ActorModel* shieldModel = mShieldModel;
                if (shieldModel) {
                    sead::Matrix34f* shieldMatrix = &mPlayerModel->mSkeletonState->mMatrices[rightHandJoint];
                    shieldModel->mFlags |= 0x40000000;
                    copyMatrix(&shieldModel->mMatrix, shieldMatrix);
                    mShieldModel->updateMatrix();
                }
            }
            mFlags |= 2;
        }
    }
}

void SRCSettingBottom::startWait()
{
    LayoutWidget::startWait();
    if (sShadowLinkMgr->isRegistered()) {
        mModel->show();
        ShadowLinkSettingModel* model = mModel;
        model->mAngle = 0;
        model->mFlags |= 3;
        mModel->playPose(0, 0);
    }
    MenuMgr* menuMgr = sMenuMgr;
    MainSystemBase* mainSystemBase = menuMgr->mMainSystemBase;
    s32 newFlags = mainSystemBase->mFlags & ~1;
    mainSystemBase->mFlags = newFlags;
    menuMgr->mMainSystemBase->mFlags = newFlags & ~2;
    ScreenB* screenB = menuMgr->mScreenB;
    if (screenB) screenB->mFlags &= ~3;
}

void SRCSettingBottom::startIn()
{
    updateInfoVisible();
    showSetting();
    InOutWidget::startIn();
    mLoopAnim.play(1.0f);
}

void SRCSettingBottom::startOut()
{
    InOutWidget::startOut();
    mModel->hide();
    MenuMgr* menuMgr = sMenuMgr;
    MainSystemBase* mainSystemBase = menuMgr->mMainSystemBase;
    s32 newFlags = mainSystemBase->mFlags | 1;
    mainSystemBase->mFlags = newFlags;
    menuMgr->mMainSystemBase->mFlags = newFlags | 2;
    ScreenB* screenB = menuMgr->mScreenB;
    if (screenB) screenB->mFlags |= 3;
    if (!mNoInfoText) return;
    func_005452D4();
}

namespace {

void copyCamera(sead::LookAtCamera* to, sead::LookAtCamera* from)
{
    copyMatrix(&to->mMatrix, &from->mMatrix);
    to->mPosition = from->mPosition;
    to->mAt = from->mAt;
    to->mUp = from->mUp;
}

void copyProjection(sead::PerspectiveProjection* to, sead::PerspectiveProjection* from)
{
    to->mIsDirty = from->mIsDirty;
    to->mIsDeviceDirty = from->mIsDeviceDirty;
    copyMatrix(&to->mMatrix, &from->mMatrix);
    copyMatrix(&to->mDeviceMatrix, &from->mDeviceMatrix);
    to->mDevicePosture = from->mDevicePosture;
    to->mDeviceZScale = from->mDeviceZScale;
    to->mDeviceZOffset = from->mDeviceZOffset;
    to->mNear = from->mNear;
    to->mFar = from->mFar;
    to->mAngle = from->mAngle;
    to->mFovySin = from->mFovySin;
    to->mFovyCos = from->mFovyCos;
    to->mFovyTan = from->mFovyTan;
    to->mAspect = from->mAspect;
    to->mOffset = from->mOffset;
}

} // namespace

void SRCSettingBottom::setUpCamera()
{
    RenderCamera* camera = sWorldRenderer->mBottomCameras[2];

    sead::LookAtCamera view(&sSRCSettingBCameraPosition, &sSRCSettingBCameraAt, &sSRCSettingBCameraUp);
    view.doUpdateMatrix(&view.mMatrix);
    copyCamera(&camera->mLookAtCamera, &view);
    camera->mFlags &= ~1;

    if ((sSRCSettingBCameraFovyGuard & 1) == 0 && __cxa_guard_acquire(&sSRCSettingBCameraFovyGuard) != 0) {
        sSRCSettingBCameraFovy = 0.7853982f; // 45 degrees
    }
    sead::PerspectiveProjection projection(1.0f, 1000.0f, sSRCSettingBCameraFovy, 1.3333334f);
    copyProjection(&camera->mPerspectiveProjection, &projection);
    camera->mFlags &= ~2;
}

// Without a Shadow Link of one's own there is only a message instead of the numbers.
void SRCSettingBottom::updateInfoVisible()
{
    MessageInfo info;
    AnimLayout* layout = mLayout;
    if (!sShadowLinkMgr->isRegistered()) {
        nw::lyt::Pane* infoPane = layout->findPane("N_Info_00");
        if (infoPane) {
            u8 infoFlags = infoPane->mFlags;
            if ((infoFlags & 1) != 0) infoPane->mFlags = infoFlags & 0xFE;
        }
        nw::lyt::Pane* noInfoPane = layout->findPane("N_NoInfo_00");
        if (noInfoPane) {
            u8 noInfoFlags = noInfoPane->mFlags;
            if ((noInfoFlags & 1) == 0) {
                noInfoPane->mFlags = noInfoFlags & 0xFE | 1;
                layout->mFlags |= 2;
            }
        }
        if (mNoInfoText) {
            info.mText = NULL;
            info.mFile = NULL;
            info.mIndex = -1;
            info.mSize = 0;
            sMessageMgr->getMessage(&info, sSRCSettingBLayoutName, mNoInfoText->mTextId);
            if (info.mText) {
                MessageWriter* messageWriter = mPanel->mMessageWriter;
                messageWriter->start(&info);
                GameTextBox* noInfoText = mNoInfoText;
                messageWriter->mDrawnLineNum = 0;
                messageWriter->mDrawnPauseNum = 0;
                noInfoText->setString(messageWriter->mText, 0, messageWriter->mTextSize >> 1);
            }
        }
    } else {
        nw::lyt::Pane* shownPane = layout->findPane("N_Info_00");
        if (shownPane) {
            u8 shownFlags = shownPane->mFlags;
            if ((shownFlags & 1) == 0) {
                shownPane->mFlags = shownFlags & 0xFE | 1;
                layout->mFlags |= 2;
            }
        }
        nw::lyt::Pane* hiddenPane = layout->findPane("N_NoInfo_00");
        if (hiddenPane) {
            u8 hiddenFlags = hiddenPane->mFlags;
            if ((hiddenFlags & 1) != 0) hiddenPane->mFlags = hiddenFlags & 0xFE;
        }
    }
}

void SRCSettingBottom::showSetting()
{
    s32 playerName[3];
    bool isRegistered = sShadowLinkMgr->isRegistered();
    if (!isRegistered) return;
    ShadowLinkPacket* ownPacket = sShadowLinkMgr->getOwnPacket();
    ((sead::WSafeString*)playerName)->mStringTop = &ownPacket->mPlayerName[0];
    field<s32>(((sead::WSafeString*)playerName), 0x0) = (s32)data_006F599C;
    mPanel->showPlayerName((*(sead::WSafeString*)playerName));
    mPanel->showUserName(&ownPacket->mUserName[0]);
    mPanel->showMedalNum(ownPacket->mBits >> 0x1A);
    s32 reward = ownPacket->getReward();
    mPanel->showReward(reward, 0);
    mPanel->showHearts(ownPacket->mBits & 0x1F);
    mPanel->showItem(0, cItemIconKind_Sword, (s32)(ownPacket->mBits << 0x19 >> 0x1E) + 2);
    u32 bits = ownPacket->mBits;
    mPanel->showItem(1, (ItemIconKind)((s32)(bits & 0x180) == 0 ? 32 : 1), (s32)(bits << 0x17 >> 0x1E) + 1);
    mPanel->showItem(2, cItemIconKind_Clothes, (s32)(ownPacket->mBits << 0x15 >> 0x1E) + 2);
    ItemIconKind itemX = getShadowLinkItemIconKind((ShadowLinkItem)(ownPacket->mBits << 0xC >> 0x1B));
    mPanel->showItem(4, itemX, (s32)(ownPacket->mBits << 0x13 >> 0x1E) + 1);
    ItemIconKind itemY = getShadowLinkItemIconKind((ShadowLinkItem)(ownPacket->mBits << 7 >> 0x1B));
    mPanel->showItem(3, itemY, (s32)(ownPacket->mBits << 0x11 >> 0x1E) + 1);
    s32 versionFlags = ownPacket->mVersionFlags;
    mPanel->showPowerUps((u32)versionFlags >> 0x1F, (ownPacket->mBits & 0x2000000) >> 0x19, (u32)(versionFlags & 0x40000000) >> 0x1E);
    nw::lyt::Pane* powerUpSwordPane = mPowerUpSwordPane;
    if (powerUpSwordPane) {
        u8 flags = powerUpSwordPane->mFlags;
        AnimLayout* layout = mLayout;
        s32 wasVisible = flags & 1;
        s32 isVisible = (u32)(ownPacket->mVersionFlags & 0x20000000) >> 0x1D;
        if (wasVisible != 0) wasVisible = 1;
        if (wasVisible != isVisible) {
            powerUpSwordPane->mFlags = flags & 0xFE | isVisible;
            if (isVisible != 0) layout->mFlags |= 2;
        }
    }
    mModel->setClothes(ownPacket->mBits << 0x15 >> 0x1E);
    mModel->setShield(ownPacket->mBits << 0x17 >> 0x1E);
    mModel->setSword(ownPacket->mBits << 0x19 >> 0x1E);
    mModel->setBoots((ownPacket->mBits & 0x2000000) >> 0x19);
    mModel->setPoseFrame(0.0f);
}

void SRCSettingBottom::update()
{
    s32 widgetsOffset = mWidgetsOffset;
    Widget* widget = (Widget*)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while ((u32)(s32)widget != (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        if (widget->isActive()) widget->update();
        widget = (Widget*)(field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset);
    }
    Widget::update();
    mModel->update();
    if ((u8)mState == 0 && (u8)mNextState == 0) return;
    SRCSettingBottom::setUpCamera();
}

void SRCSettingBottom::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
}

SRCSettingBottom::SRCSettingBottom()
    : LayoutWindow(3)
{
    s32 buffer[452];
    sead::BufferedSafeString* heartName;
    void* rankAnims;
    s32 rank;
    mModel = new ShadowLinkSettingModel(0);
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mHeartOneLineAnim.mMode = 0;
    mHeartOneLineAnim.mIndex = -1;
    mHeartOneLineAnim.mFrame = 0.0f;
    mHeartOneLineAnim.mLayout = NULL;
    mHeartTwoLinesAnim.mMode = 0;
    mHeartTwoLinesAnim.mIndex = -1;
    mHeartTwoLinesAnim.mFrame = 0.0f;
    mHeartTwoLinesAnim.mLayout = NULL;
    mRankAnimNum = 0;
    mRankAnims = NULL;
    mPanel = new ShadowLinkPanel(sSRCSettingBLayoutName);
    mPowerUpSwordPane = NULL;
    mNoInfoText = NULL;
    sAreTextCommandsDynamic = true;
    init(sSRCSettingBLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(9);
    for (s32 i = 0; i < 5; i++) {
        layout->addTrack(i, sSRCSettingBAnimNames[i], NULL);
    }
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 0;
    mLoopAnim.mMode = 0;
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 2;
    mHeartOneLineAnim.mLayout = layout;
    mHeartOneLineAnim.mIndex = 3;
    mHeartOneLineAnim.mMode = 0;
    mHeartTwoLinesAnim.mLayout = layout;
    mHeartTwoLinesAnim.mIndex = 4;
    mHeartTwoLinesAnim.mMode = 0;
    field<s32>(buffer, 0xC) = (s32)"T_PlayerName_00";
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)buffer + 16), (void*)&func_00688F10, 0x2C, 0x14);
    s32 heart = 0;
L76:;
    for (;;) {
        heartName = (sead::BufferedSafeString*)((s32)buffer + heart * 0x2C + 16);
        for (;;) {
            heartName->format("P_Heart_%02d", heart);
            heart++;
            s32 v16 = heart;
            if (v16 >= 0x14) break;
            if ((u32)v16 < 0x14) goto L76;
            heartName = (sead::BufferedSafeString*)((s32)buffer + 16);
        }
        field<s32>(buffer, 0x0) = (s32)&func_00491188;
        field<s32>(buffer, 0x0) = (s32)__aeabi_vec_cctor_nocookie_nodtor((void*)((s32)buffer + 0x380), (void*)((s32)buffer + 16), 0x2C, 0x14, (void*)field<s32>(buffer, 0x0));
        field<s32>(buffer, 0x4) = 0;
        field<s32>(buffer, 0x8) = 0;
        mPanel->createHearts(layout, &mHeartOneLineAnim, &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(buffer, 0x0), field<s32>(buffer, 0x4), (LayoutWindow*)field<s32>(buffer, 0x8));
        __aeabi_vec_dtor((void*)((s32)buffer + 0x380), (void*)&func_00491254, 0x2C, 0x14);
        __aeabi_vec_dtor((void*)((s32)buffer + 16), (void*)&func_00491254, 0x2C, 0x14);
        mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
        field<s32>(buffer, 0x0) = (s32)this;
        mPanel->createItemIcons(layout, 5, &sSRCSettingBPartsNames[0], (LayoutWindow*)field<s32>(buffer, 0x0));
        rankAnims = operator new[](0x30, NULL, 4);
        if (rankAnims) {
        LAE:;
            __aeabi_vec_ctor_nocookie_nodtor(rankAnims, (void*)&func_00231994, 0xC, 4);
            if (rankAnims) {
                mRankAnims = (LayoutAnim*)rankAnims;
                mRankAnimNum = 4;
            }
        }
        rank = 0;
    LB8:;
        do {
            layout->addTrack(rank + 5, sSRCSettingBLevelAnimNames[rank], NULL);
            LayoutAnim* rankAnim = (u32)mRankAnimNum > (u32)rank ? &mRankAnims[rank] : mRankAnims;
            s32 slot = (s32)buffer + (safeIndex(rank, 4) << 2) + 8;
            rankAnim->mMode = 0;
            rankAnim->mLayout = layout;
            rankAnim->mIndex = rank + 5;
            s32 rankAnimNum = mRankAnimNum;
            s32* p8 = &mRankAnimNum;
            s32 v31 = rankAnimNum;
            s32 v32 = rank;
            if ((u32)v31 > (u32)v32) {
                rankAnimNum = p8[1];
                p8 = (s32*)(rank * 3);
            }
            rank++;
            field<s32>(slot, 0x0) = (u32)v31 > (u32)v32 ? rankAnimNum + ((s32)p8 << 2) : p8[1];
        } while (rank < 4);
        field<s32>(buffer, 0x0) = field<s32>(buffer, 0x14);
        mPanel->setRankAnims((LayoutAnim*)field<s32>(buffer, 0x8), (LayoutAnim*)field<s32>(buffer, 0xC), (LayoutAnim*)field<s32>(buffer, 0x10), (LayoutAnim*)field<s32>(buffer, 0x0));
        field<s32>(buffer, 0x0) = 0;
        field<s32>(buffer, 0x4) = 0;
        field<s32>(buffer, 0x8) = 0;
        ((sead::PtrArrayImpl*)buffer)->setBuffer(3, (void*)((s32)buffer + 0xC));
        if (field<s32>(buffer, 0x4) > field<s32>(buffer, 0x0)) {
            field<s32>(field<s32>(buffer, 0x8), field<s32>(buffer, 0x0) * 4) = (s32)sSRCSettingBPowerUpPaneNames;
            field<s32>(buffer, 0x0)++;
        }
        if (field<s32>(buffer, 0x0) < field<s32>(buffer, 0x4)) {
            field<s32>(field<s32>(buffer, 0x8), field<s32>(buffer, 0x0) * 4) = (s32)data_00713790;
            field<s32>(buffer, 0x0)++;
        }
        if (field<s32>(buffer, 0x0) < field<s32>(buffer, 0x4)) {
            field<s32>(field<s32>(buffer, 0x8), field<s32>(buffer, 0x0) * 4) = (s32)data_00713798;
            field<s32>(buffer, 0x0)++;
        }
        field<s32>(buffer, 0x18) = 0;
        field<s32>(buffer, 0x1C) = 0;
        field<s32>(buffer, 0x20) = 0;
        ((sead::PtrArrayImpl*)((s32)buffer + 0x18))->setBuffer(3, (void*)((s32)buffer + 0x24));
        if (field<s32>(buffer, 0x18) < field<s32>(buffer, 0x1C)) {
            field<s32>(field<s32>(buffer, 0x20), field<s32>(buffer, 0x18) * 4) = (s32)sSRCSettingBPowerUpPlaceNames;
            field<s32>(buffer, 0x18)++;
        }
        if (field<s32>(buffer, 0x18) < field<s32>(buffer, 0x1C)) {
            field<s32>(field<s32>(buffer, 0x20), field<s32>(buffer, 0x18) * 4) = (s32)data_007137A8;
            field<s32>(buffer, 0x18)++;
        }
        if (field<s32>(buffer, 0x18) < field<s32>(buffer, 0x1C)) {
            field<s32>(field<s32>(buffer, 0x20), field<s32>(buffer, 0x18) * 4) = (s32)data_007137B0;
            field<s32>(buffer, 0x18)++;
        }
        mPanel->setPowerUpPanes(layout, (sead::PtrArrayImpl*)buffer, (sead::PtrArrayImpl*)((s32)buffer + 0x18));
        mPowerUpSwordPane = layout->findPane("P_PowerUpSword_00");
        nw::lyt::Pane* noInfoPane = mLayout->findPane("T_NoInfo_00");
        if (noInfoPane) {
            s32 textTypeInfo = noInfoPane->getRuntimeTypeInfo();
            while ((u32)textTypeInfo != (u32)(s32)&sTextBoxTypeInfo) {
                textTypeInfo = field<s32>(textTypeInfo, 0x0);
                if (textTypeInfo == 0) goto L174;
            }
            if (noInfoPane) {
                s32 gameTextTypeInfo = noInfoPane->getRuntimeTypeInfo();
                do {
                    if ((u32)gameTextTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L175;
                    gameTextTypeInfo = field<s32>(gameTextTypeInfo, 0x0);
                } while (gameTextTypeInfo != 0);
            }
        }
    L174:;
        noInfoPane = NULL;
    L175:;
        mNoInfoText = (GameTextBox*)noInfoPane;
        mPriority = 0x13;
        updateInfoVisible();
        sAreTextCommandsDynamic = false;
        return;
    }
    field<s32>(buffer, 0x0) = (s32)&func_00491188;
    field<s32>(buffer, 0x0) = (s32)__aeabi_vec_cctor_nocookie_nodtor((void*)((s32)buffer + 0x380), (void*)((s32)buffer + 16), 0x2C, 0x14, (void*)field<s32>(buffer, 0x0));
    field<s32>(buffer, 0x4) = 0;
    field<s32>(buffer, 0x8) = 0;
    mPanel->createHearts(layout, &mHeartOneLineAnim, &mHeartTwoLinesAnim, (sead::FixedSafeString<32>*)field<s32>(buffer, 0x0), field<s32>(buffer, 0x4), (LayoutWindow*)field<s32>(buffer, 0x8));
    __aeabi_vec_dtor((void*)((s32)buffer + 0x380), (void*)&func_00491254, 0x2C, 0x14);
    __aeabi_vec_dtor((void*)((s32)buffer + 16), (void*)&func_00491254, 0x2C, 0x14);
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    field<s32>(buffer, 0x0) = (s32)this;
    mPanel->createItemIcons(layout, 5, &sSRCSettingBPartsNames[0], (LayoutWindow*)field<s32>(buffer, 0x0));
    rankAnims = operator new[](0x30, NULL, 4);
    if (rankAnims) goto LAE;
    rank = 0;
    goto LB8;
}
