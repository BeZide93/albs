#include "Menu/UVArg.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/DirectTextureCtr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/TextureFilter.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/RayPlane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/ShadowLinkItemButton.hpp"
#include "Menu/ShadowLinkPanel.hpp"
#include "Menu/StringIterator.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sScreenRotationGuard;
extern sead::Matrix34f sScreenRotation;

void SoundHandle::setBaseSound(const sead::SafeString& name)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setBaseSound(name);
}

void ShadowLinkItemButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

bool ShadowLinkItemButton::isInDone()
{
    return true;
}

void ShadowLinkItemButton::updateTouch()
{
    u8 buttonState = mButtonState;
    u16 flags = mTouchArea->mFlags;
    if (buttonState == 0) {
        if ((flags & 4) == 0) {
            if ((flags & 2) == 0) return;
            select();
            return;
        }
    } else {
        if (buttonState != 1) {
            if ((flags & 4) != 0) return;
            mButtonAnim.mLayout = mLayout;
            mButtonAnim.mIndex = 4;
            mButtonAnim.mMode = 0;
            mButtonState = 1;
            mStateMachine.change(cState_PlayAnim);
            return;
        }
        if ((flags & 2) == 0) {
            deselect();
            return;
        }
        if ((flags & 4) == 0) return;
    }
    press();
    return;
}

void ShadowLinkItemButton::startWait()
{
    LayoutWidget::startWait();
    mStateMachine.change(cState_Idle);
}

void ShadowLinkItemButton::executeScroll()
{
    if (mScrollAnim.isDone()) mStateMachine.change(cState_SelectItem);
}

void ShadowLinkItemButton::press()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 3;
    mButtonAnim.mMode = 0;
    mButtonState = 2;
    if ((mFlags & 64) == 0) {
        playOwnSE("SE_S_DECIDE", NULL, 1);
    } else {
        playOwnSE("SE_S_CANCEL", NULL, 1);
    }
    mStateMachine.change(cState_PlayAnim);
}

void ShadowLinkItemButton::setSelected(s32 isSelected)
{
    AnimLayout* layout = mLayout;
    if (isSelected == 0) {
        mButtonAnim.mLayout = layout;
        mButtonAnim.mIndex = 2;
        mButtonAnim.mMode = 2;
        mButtonAnim.showFirstFrame();
        mButtonState = 0;
        mLoopAnim.play(0.0f);
    } else {
        mButtonAnim.mLayout = layout;
        mButtonAnim.mIndex = 1;
        mButtonAnim.mMode = 0;
        mButtonAnim.showLastFrame();
        mButtonState = 1;
        mLoopAnim.play(1.0f);
    }
    TouchArea* touchArea = mTouchArea;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = isSelected != 0 ? flags | 2 : flags & ~2;
}

void ShadowLinkItemButton::select()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 1;
    mButtonAnim.mMode = 0;
    mButtonState = 1;
    playOwnSE("SE_S_SELECT", NULL, 1);
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    mStateMachine.change(cState_PlayAnim);
}

void ShadowLinkItemButton::enterIdle()
{

}

void ShadowLinkItemButton::executePlayAnim()
{
    bool isPlaying = mButtonAnim.isPlaying();
    if (!isPlaying) {
        mPrevItemIndex = (u8)mItemIndex;
        mStateMachine.change(mButtonState == 2 ? 2 : 0);
        if (mButtonState == 1) mLoopAnim.play(1.0f);
    }
}

void ShadowLinkItemButton::setVisible(s32 isVisible)
{
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
    if (rootPane) {
        u8 flags = rootPane->mFlags;
        s32 wasVisible = flags & 1;
        if (wasVisible != 0) wasVisible = 1;
        if (wasVisible != isVisible) {
            rootPane->mFlags = flags & 0xFE | isVisible;
            if (isVisible != 0) layout->mFlags |= 2;
        }
    }
}

void ShadowLinkItemButton::deselect()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 2;
    mButtonAnim.mMode = 2;
    mButtonState = 0;
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
    mStateMachine.change(cState_PlayAnim);
}

void ShadowLinkItemButton::enterScroll()
{
    mScrollAnim.play(1.0f);
}

void ShadowLinkItemButton::executeSelectItem()
{
    u8* otherItem;
    u8* otherItem2;
    u32 isItemChangeable = mIsItemChangeable;
    if ((s32)isItemChangeable != 0) {
        u8 padIndex = mWindow->mPadIndex;
        isItemChangeable = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(isItemChangeable & 0x440000) != 0) {
            s8 otherItemIndex = mOtherItemIndex;
            do {
                s32 prevIndex = (s8)((u8)mItemIndex - 1);
                mItemIndex = prevIndex;
                if (prevIndex < 0) mItemIndex = (u8)mItemNum - 1;
                if (otherItemIndex != mItemIndex || otherItemIndex < 0 || mItemNum <= otherItemIndex) break;
                otherItem = &mItems[safeIndex(otherItemIndex, 32)];
            } while (*otherItem != 32);
            mScrollAnim.mLayout = mLayout;
            mScrollAnim.mIndex = 6;
            mScrollAnim.mMode = 0;
            mStateMachine.change(cState_Scroll);
            playSE(sead::SafeString("SE_S_CROSS_SETTING_CHANGE_ITEM"), NULL);
        } else if ((s32)(isItemChangeable & 0x880000) != 0) {
            s8 otherItemIndex2 = mOtherItemIndex;
            s8 itemNum = mItemNum;
            do {
                s32 nextIndex = (s8)((u8)mItemIndex + 1);
                mItemIndex = nextIndex;
                if (itemNum <= nextIndex) mItemIndex = 0;
                if (otherItemIndex2 != mItemIndex || otherItemIndex2 < 0 || itemNum <= otherItemIndex2) break;
                otherItem2 = &mItems[safeIndex(otherItemIndex2, 32)];
            } while (*otherItem2 != 32);
            mScrollAnim.mLayout = mLayout;
            mScrollAnim.mIndex = 5;
            mScrollAnim.mMode = 0;
            mStateMachine.change(cState_Scroll);
            playSE(sead::SafeString("SE_S_CROSS_SETTING_CHANGE_ITEM"), NULL);
        } else if ((s32)(isItemChangeable & 1) == 0) {
            if ((s32)(isItemChangeable & 2) == 0) return;
            mItemIndex = (u8)mPrevItemIndex;
            mTouchArea->reset();
            TouchArea* touchArea = mTouchArea;
            touchArea->mFlags |= 2;
            playOwnSE("SE_S_CANCEL", NULL, 1);
        } else {
            mTouchArea->reset();
            TouchArea* touchArea2 = mTouchArea;
            touchArea2->mFlags |= 2;
            playOwnSE("SE_S_DECIDE", NULL, 1);
        }
        isItemChangeable = mItemIndex;
        if (mItemIcon) {
            if ((s32)isItemChangeable < 0 || (s32)isItemChangeable >= mItemNum) mItemIndex = (u8)mItemNum - 1;
            s8 itemIndex = mItemIndex;
            u8 itemKind = mItems[safeIndex(itemIndex, 32)];
            mItemIcon->setIcon((ItemIconKind)itemKind, mItemLevels.mLevels[safeIndex(itemKind, 0x2D)], 0);
        }
    }
}

void ShadowLinkItemButton::enterPlayAnim()
{
    mLoopAnim.play(0.0f);
    mButtonAnim.play(1.0f);
}

void ShadowLinkItemButton::enterSelectItem()
{

}

void ShadowLinkItemButton::onHidden()
{
    LayoutWidget::onHidden();
    mLoopAnim.stop();
}

void ShadowLinkItemButton::executeIdle()
{

}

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

void sead::PrimitiveRenderer::drawTexturedQuad(sead::DirectTextureCtr* texture, sead::QuadArg* arg, sead::UVArg* uv)
{
    sead::Vector3f turnedSize;
    sead::Vector3f size;
    sead::Matrix34f quadMatrix;
    sead::Matrix34f matrix;
    sead::Vector3f rotation;
    f32 x = arg->mSize.x;
    f32 y = arg->mSize.y;
    if (!arg->mIsHorizontal) {
        size.y = y;
        size.x = x;
        size.z = 1.0f;
        makeScaleTranslationMatrix(&quadMatrix, &size, &arg->mCenter);
    } else {
        turnedSize.x = y;
        turnedSize.y = x;
        turnedSize.z = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 1.5707964f;
        makeSrtMatrix(&quadMatrix, &turnedSize, &rotation, &arg->mCenter);
    }
    multiplyMatrix(&matrix, &mModelMatrix, &quadMatrix);
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->drawTexturedQuadImpl(matrix, texture, arg->mColor0, arg->mColor1, uv->mMin, (&uv->mMin)[1]);
}

bool ShadowLinkItemButton::isFixed()
{
    return false;
}

bool ShadowLinkItemButton::isIdle()
{
    return true;
}

bool LayoutAnim::isDone()
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
            if (!animLayoutTrack->mIsLoop) {
                if (!(animLayoutTrack->mRate >= 0.0f)) {
                    if (animLayoutTrack->mFrame <= 0.0f) return true;
                } else if (animLayoutTrack->mFrame == animLayoutTrack->mEndFrame) {
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

s32 LayoutAnim::getFrame()
{
    f32 frame;
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            frame = ((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mFrame;
            return toInt(frame);
        }
    }
    frame = 0.0f;
    return toInt(frame);
}

bool LayoutAnim::isPlaying()
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            bool isPlaying = ((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mIsPlaying;
            if (isPlaying) isPlaying = true;
            return isPlaying;
        }
    }
    return false;
}

void WorldCapture::draw(bool isLeftEye, f32 alpha)
{
    sead::UVArg uv;
    sead::QuadArg quad;
    s32 color[4];
    f32 r;
    s32 pixelAddress;
    f32 x;
    if ((u8)mStateMachine.mState == cState_Ready) {
        ((sead::Color4f*)color)->r = 1.0f;
        ((sead::Color4f*)color)->g = 1.0f;
        ((sead::Color4f*)color)->b = 1.0f;
        ((sead::Color4f*)color)->a = alpha;
        nn::gr::TextureUnit textureUnit;
        textureUnit.mWidth = mTextures[0]->mWidth;
        textureUnit.mHeight = mTextures[0]->mHeight;
        if (mKind == 2) {
            textureUnit.mMagFilter = 1;
            textureUnit.mMinFilter = cTextureFilter_Linear;
        }
        textureUnit.mWrapS = 0;
        textureUnit.mWrapT = 0;
        textureUnit.mFormat = 3;
        CaptureTexture** eyeTextures = &mTextures[(isLeftEye ^ 1) * 2];
        if (mKind == 0) {
            pixelAddress = nngxGetPhysicalAddr((*eyeTextures)->mPixels);
        } else {
            pixelAddress = nngxGetPhysicalAddr(eyeTextures[1]->mPixels);
        }
        textureUnit.mMaxLod = 0;
        sead::DirectTextureCtr texture;
        texture.mWidth = textureUnit.mWidth;
        texture.mHeight = textureUnit.mHeight;
        texture.mAddress = pixelAddress;
        texture.mFormat = textureUnit.mFormat;
        texture.mMaxLod = textureUnit.mMaxLod;
        sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
        if ((sScreenRotationGuard & 1) == 0 && __cxa_guard_acquire(&sScreenRotationGuard) != 0) {
            sScreenRotation.m[0][0] = 0.0f;
            sScreenRotation.m[0][1] = -1.0f;
            sScreenRotation.m[0][2] = 0.0f;
            sScreenRotation.m[0][3] = 0.0f;
            sScreenRotation.m[1][0] = 1.0f;
            sScreenRotation.m[1][1] = 0.0f;
            sScreenRotation.m[1][2] = 0.0f;
            sScreenRotation.m[1][3] = 0.0f;
            sScreenRotation.m[2][0] = 0.0f;
            sScreenRotation.m[2][1] = 0.0f;
            sScreenRotation.m[2][2] = 1.0f;
            sScreenRotation.m[2][3] = 0.0f;
        }
        sPrimitiveRenderer2->begin();
        sPrimitiveRenderer2->setModelMatrix(&sScreenRotation);
        RenderViewport* viewport = sTaskRender->mViewport;
        f32 y = viewport->mMin.y;
        f32 viewportWidth = viewport->mMax.x - viewport->mMin.x;
        f32 y2 = viewport->mMax.y;
        uv.mMin.x = 0.0f;
        uv.mMin.y = 0.0f;
        uv.mSize.x = 1.0f;
        uv.mSize.y = 1.0f;
        if (mKind == 2) {
            uv.mMin.y = 1.0f;
        } else {
            uv.mMin.y = 1.0f - viewportWidth / (f32)(u32)textureUnit.mHeight;
            uv.mSize.x = (y2 - y) / (f32)(u32)textureUnit.mWidth;
            uv.mSize.y = viewportWidth / (f32)(u32)textureUnit.mHeight;
        }
        f32 centerX = sead::Vector3f::zero.x;
        f32 y3 = sead::Vector3f::zero.y;
        quad.mCenter.z = sead::Vector3f::zero.z;
        quad.mCenter.x = centerX;
        quad.mCenter.y = y3;
        quad.mColor0 = *&sWhite;
        r = sWhite.r;
        f32 vector3f = flt((s32)data_0079DFD0);
        f32 x16 = data_0079DFD4;
        quad.mColor1.a = data_0079DFD8;
        quad.mColor1.r = r;
        quad.mColor1.g = vector3f;
        quad.mColor1.b = x16;
        quad.mIsHorizontal = false;
        quad.mSize.x = y2 - y;
        quad.mSize.y = viewportWidth;
        quad.setColorVertical(((sead::Color4f*)color), ((sead::Color4f*)color));
        sPrimitiveRenderer2->drawTexturedQuad(&texture, &quad, &uv);
        sPrimitiveRenderer2->end();
        texture.sead::DirectTextureCtr::getDirectTexture();
    }
}

bool LayoutWidget::playOwnSE(const sead::SafeString& name, SoundHandle* handle, s32 playsPlainSound)
{
    return sSoundMgr->playLayoutSE(name, this, handle, playsPlainSound);
}

bool ShadowLinkItemButton::isReady()
{
    return (u8)mStateMachine.mState != cState_PlayAnim ? 1 : 0;
}

bool ShadowLinkItemButton::isChanged()
{
    s32 result;
    u8 buttonState = mButtonState;
    u16 flags = mTouchArea->mFlags;
    if (buttonState == 0) {
        if ((flags & 2) != 0) return true;
        result = flags & 4;
        if (result != 0) return true;
    } else if (buttonState == 1) {
        if ((flags & 2) == 0) return true;
        result = flags & 4;
        if (result != 0) return true;
    } else {
        if ((flags & 4) == 0) return true;
        result = 0;
    }
    return result;
}

s32 ShadowLinkPanel::getDecidedButton()
{
    ShadowLinkItemButton* shadowLinkItemButton;
    s32 itemButtonNum = mItemButtonNum;
    ShadowLinkItemButton* itemButtons = mItemButtons;
    s32 i = 0;
    s32 buttonIndex = i;
    if (itemButtonNum != 0) {
        while (itemButtons[buttonIndex].mButtonState != 2) {
            buttonIndex++;
            if (buttonIndex == itemButtonNum) goto L10;
        }
        shadowLinkItemButton = &itemButtons[buttonIndex];
        return (s8)shadowLinkItemButton->mTouchArea->mPriority;
    }
L10:;
    s32 shoulderButtonNum = mShoulderButtonNum;
    ShadowLinkItemButton* shoulderButtons = mShoulderButtons;
    if (shoulderButtonNum != 0) {
        while (shoulderButtons[i].mButtonState != 2) {
            i++;
            if (i == shoulderButtonNum) return -1;
        }
        shadowLinkItemButton = &shoulderButtons[i];
        return (s8)shadowLinkItemButton->mTouchArea->mPriority;
    }
    return -1;
}

bool ShadowLinkItemButton::isPressed()
{
    s32 isTouched = mTouchArea->mFlags & 4;
    if (isTouched != 0) isTouched = 1;
    return isTouched;
}

// Plays the sound made for this layout: the name, the layout's name and that of its root pane, or without one of these two; if there is none, the plain one when that is wanted.
bool SoundMgr::playLayoutSE(const sead::SafeString& name, LayoutWidget* widget, SoundHandle* handle, s32 playsPlainSound)
{
    s32 ownHandle[25];
    s32 isPositionPlayed;
    const char* layoutString;
    const char* layoutName2;
    SoundHandle* soundHandle = handle;
    s32 isPlayed = 0;
    new (((SoundHandle*)ownHandle)) SoundHandle();
    if (!soundHandle) soundHandle = ((SoundHandle*)ownHandle);
    if (widget) {
        AnimLayout* layout = widget->mLayout;
        if (layout) {
            sead::FixedSafeString<64> fullName;
            nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
            if (rootPane) {
                const char* layoutName = layout->mName.cstr();
                fullName.format("%s_%s_%s", name.cstr(), layoutName, &rootPane->mName[0]);
                const char* fullString = fullName.cstr();
                if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(fullString) != -1) {
                    isPositionPlayed = playPanePositionSE(fullName, widget, soundHandle);
                    if (isPositionPlayed == 0) goto L83;
                    goto L59;
                }
                fullName.format("%s_%s", name.cstr(), &rootPane->mName[0]);
                const char* paneString = fullName.cstr();
                if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(paneString) != -1) {
                    isPositionPlayed = playPanePositionSE(fullName, widget, soundHandle);
                    if (isPositionPlayed == 0) goto L83;
                    goto L59;
                }
            }
            layoutName2 = layout->mName.cstr();
            fullName.format("%s_%s", name.cstr(), layoutName2);
            layoutString = fullName.cstr();
            if (((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(layoutString) == -1) goto L88;
            isPositionPlayed = playPanePositionSE(fullName, widget, soundHandle);
            if (isPositionPlayed == 0) goto L83;
        L59:;
            soundHandle->setBaseSound(name);
        L83:;
            ((SoundHandle*)ownHandle)->SoundHandle::~SoundHandle();
            return isPositionPlayed;
        }
    }
L88:;
    if (playsPlainSound != 0) isPlayed = playPanePositionSE(name, widget, soundHandle);
    ((SoundHandle*)ownHandle)->SoundHandle::~SoundHandle();
    return isPlayed;
}
