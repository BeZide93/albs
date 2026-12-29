#include "Message/MessageWindowSystem.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Field/Course.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/SaveIconState.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void MessageWindowSystem::updateWait()
{
    s32 loopCount;
    bool isPlaying;
    s32 nextState;
    MessageWindow::updateWait();
    mTalkStateMachine.execute();
    if ((u16)mActionAnim.mIndex == 2 && !mActionAnim.isPlaying()) {
        mActionAnim.mLayout = mLayout;
        mActionAnim.mIndex = 6;
        mActionAnim.mMode = 0;
        mActionAnim.play(1.0f);
    }
    SaveIconState saveIconState = mSaveIconState;
    if (saveIconState == cSaveIconState_In) {
        AnimLayout* layout = mLayout;
        s16 index = mSaveIconAnim.mIndex;
        AnimLayoutTrack* animLayoutTrack2 = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack2->mIsLoop) return;
        f32 frame = animLayoutTrack2->mFrame;
        if (!(animLayoutTrack2->mRate >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != animLayoutTrack2->mEndFrame) {
            return;
        }
        mSaveIconAnim.mLayout = layout;
        mSaveIconAnim.mIndex = 8;
        mSaveIconAnim.mMode = 0;
        mSaveIconAnim.play(1.0f);
        nextState = 2;
    } else {
        if (saveIconState == cSaveIconState_Loop) {
            u8 saveIconLoopNum = mSaveIconLoopNum;
            if (saveIconLoopNum == 0) return;
            s16 index2 = mSaveIconAnim.mIndex;
            AnimLayout* layout2 = mLayout;
            if (index2 >= 0) {
                s32 trackNum = layout2->mTrackNum;
                AnimLayoutTrack* animLayoutTrack4 = (u32)trackNum > (u32)index2 ? &layout2->mTracks[index2] : layout2->mTracks;
                if (animLayoutTrack4->mIsPlaying) {
                    loopCount = ((u32)trackNum > (u32)index2 ? &layout2->mTracks[index2] : layout2->mTracks)->mLoopCount;
                    goto L84;
                }
            }
            loopCount = 0;
        L84:;
            if (loopCount < saveIconLoopNum) return;
            mSaveIconAnim.mLayout = layout2;
            mSaveIconAnim.mIndex = 7;
            mSaveIconAnim.mMode = 2;
            mSaveIconAnim.play(1.0f);
            mSaveIconState = cSaveIconState_Out;
            return;
        }
        if (saveIconState == cSaveIconState_LoopEnd) {
            isPlaying = mSaveIconAnim.isPlaying();
            if (isPlaying) {
                AnimLayout* layout3 = mLayout;
                s16 index3 = mSaveIconAnim.mIndex;
                AnimLayoutTrack* tracks = layout3->mTracks;
                if ((u32)layout3->mTrackNum > (u32)index3) tracks = &tracks[index3];
                f32 frame2 = tracks->mFrame;
                f32 prevFrame = tracks->mPrevFrame;
                f32 endFrame = tracks->mEndFrame;
                if (!(prevFrame <= frame2)) {
                    if (!(endFrame <= prevFrame)) {
                        if ((!(0.0f > prevFrame) || !(0.0f <= endFrame)) && !(0.0f <= frame2)) return;
                    } else if (!(0.0f <= frame2)) {
                        return;
                    }
                } else if (!(prevFrame < 0.0f) || !(frame2 >= 0.0f)) {
                    return;
                }
            }
            mSaveIconAnim.mLayout = mLayout;
            mSaveIconAnim.mIndex = 7;
            mSaveIconAnim.mMode = 2;
            mSaveIconAnim.play(1.0f);
            mSaveIconState = cSaveIconState_Out;
            return;
        }
        if (saveIconState != cSaveIconState_Out || mSaveIconAnim.isPlaying()) return;
        mSaveIconAnim.stop();
        nextState = 0;
    }
    mSaveIconState = (SaveIconState)nextState;
}

void MessageWindowSystem::startIn()
{
    MessageWindow::startIn();
    mTalkStateMachine.change(cState_WriteMsg);
    if (sStageMgr && !DemoMgr::isDemoStage()) sSoundMgr->startTalk(false, 0);
    mSaveIconState = cSaveIconState_None;
}

void MessageWindowSystem::startSaveIcon(u8 loopNum)
{
    SaveIconState saveIconState = mSaveIconState;
    if (saveIconState != cSaveIconState_In && saveIconState != cSaveIconState_Loop) {
        mSaveIconAnim.mLayout = mLayout;
        mSaveIconAnim.mIndex = 7;
        mSaveIconAnim.mMode = 0;
        mSaveIconAnim.play(1.0f);
        mSaveIconLoopNum = loopNum;
        mSaveIconState = cSaveIconState_In;
    }
}

void MessageWindowSystem::endSaveIcon()
{
    if (mSaveIconLoopNum == 0) {
        SaveIconState saveIconState = mSaveIconState;
        if (saveIconState == cSaveIconState_In || saveIconState == cSaveIconState_Loop) mSaveIconState = cSaveIconState_LoopEnd;
    }
}

MessageWindowSystem::MessageWindowSystem()
    : TalkWindow(9)
{
    AnimLayout* layout2;
    AnimLayout* layout;
    mSaveIconAnim.mMode = 0;
    mSaveIconAnim.mIndex = -1;
    mSaveIconAnim.mFrame = 0.0f;
    mSaveIconAnim.mLayout = NULL;
    mSaveIconState = cSaveIconState_None;
    mSaveIconLoopNum = 0;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        nw::lyt::Pane* pane = mLayout->findPane("P_SaveIconO_00");
        nw::lyt::Pane* pane2 = mLayout->findPane("P_SaveIconU_00");
        switch (sStageMgr2->mLocation.mCourse) {
        case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
            if (pane) {
                u8 flags3 = pane->mFlags;
                if ((flags3 & 1) != 0) pane->mFlags = flags3 & 0xFE;
            }
            layout2 = mLayout;
            if (pane2) {
                u8 flags4 = pane2->mFlags;
                if ((flags4 & 1) == 0) {
                    pane2->mFlags = flags4 & 0xFE | 1;
                    layout2->mFlags |= 2;
                }
            }
            break;
        case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight: default:
            layout = mLayout;
            if (pane) {
                u8 flags = pane->mFlags;
                if ((flags & 1) == 0) {
                    pane->mFlags = flags & 0xFE | 1;
                    layout->mFlags |= 2;
                }
            }
            if (pane2) {
                u8 flags2 = pane2->mFlags;
                if ((flags2 & 1) != 0) pane2->mFlags = flags2 & 0xFE;
            }
            break;
        }
    }
}

bool MessageWindowSystem::isSaveIconShown()
{
    SaveIconState saveIconState = mSaveIconState;
    if (saveIconState != cSaveIconState_None) saveIconState = cSaveIconState_In;
    return saveIconState;
}
