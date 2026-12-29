#include "Menu/FileSelectTShowFile.hpp"

#include "Layout/FileSelectLayoutMgr.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/FileSelectT.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void FileSelectT::enterChangeEnd()
{
    mChangeAnim.play(1.0f);
    mChangeAnim.setFrame(4);
    updateFile();
}

void FileSelectT::enterScrollOut()
{
    mAttentionTextAnim.mMode = 2;
    mAttentionTextAnim.play(1.0f);
}

void FileSelectT::enterScrollNone()
{
    mAttentionTextAnim.mMode = 0;
    mAttentionTextAnim.showFirstFrame();
}

void FileSelectT::enterScrollWait()
{
    f32 x;
    mScroll = 0.0f;
    mAttentionTextAnim.mMode = 0;
    mAttentionTextAnim.play(1.0f);
    nw::lyt::Pane* attentionTextPane = mAttentionTextPane;
    attentionTextPane->mTranslate.x = -mScroll;
    attentionTextPane->mTranslate.y = 0.0f;
    attentionTextPane->mTranslate.z = 0.0f;
    attentionTextPane->mFlags = attentionTextPane->mFlags & 0xEF | 16;
}

void FileSelectT::enterChangeStart()
{
    mChangeAnim.play(1.0f);
}

void FileSelectLayoutMgr::showFile(u8 file)
{
    mFileSelectT->showFile(file);
}

void FileSelectT::showFile(u8 file)
{
    s32 nextState;
    StateMachine<FileSelectT>* stateMachine;
    if ((u8)mState != 3 || (u8)mNextState != 3 || mFile != file) {
        mFile = file;
        s32 v = (s16)file * (s16)0x581;
        if (!((SaveFile*)((u8*)sSaveMgr + v * 4 + 0x9CC))->isNew() || !((SaveFilePlayer*)&sSaveMgr->mSaveData.mFiles[0].mPlayerInfo.mName[v * 2])->isNameEmpty()) {
            s8 state = mInOutStateMachine.mState;
            if (state != 1 && state != 2) {
                updateFile();
                mInOutStateMachine.change(1);
                return;
            }
            mFile = file;
            s8 state2 = mStateMachine.mState;
            if (state2 != 0) {
                if (state2 != 2) return;
                mChangeAnim.play(1.0f);
                mChangeAnim.setFrame(4);
                updateFile();
                return;
            }
            nextState = 1;
            stateMachine = &mStateMachine;
        } else {
            s8 state3 = mInOutStateMachine.mState;
            if (state3 != 1 && state3 != 2) return;
            nextState = 3;
            stateMachine = &mInOutStateMachine;
        }
        stateMachine->change(nextState);
    }
}

void FileSelectLayoutMgr::hideFile()
{
    mFileSelectT->hideFile();
}

void FileSelectT::hideFile()
{
    s8 state = mInOutStateMachine.mState;
    if (state != 1 && state != 2) return;
    mInOutStateMachine.change(3);
}

void FileSelectT::executeIn()
{
    if (!mInOutAnim.isPlaying()) mInOutStateMachine.change(2);
}

void FileSelectT::executeOut()
{
    if (!mInOutAnim.isPlaying()) mInOutStateMachine.change(0);
}
