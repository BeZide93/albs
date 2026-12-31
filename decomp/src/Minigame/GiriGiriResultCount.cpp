#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/TextBox.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/GiriGiriResult.hpp"
#include "Menu/GiriGiriResultParts.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void GiriGiriResult::executeBonus()
{
    MessageInfo message;
    AnimLayout* layout = mLayout;
    s16 index = mStateAnim.mIndex;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    f32 frame = tracks->mFrame;
    f32 prevFrame = tracks->mPrevFrame;
    f32 endFrame = tracks->mEndFrame;
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(15.0f > prevFrame) || !(15.0f <= endFrame)) && !(15.0f <= frame)) goto L4C;
        } else if (!(15.0f <= frame)) {
            goto L4C;
        }
    } else if (!(prevFrame < 15.0f) || !(frame >= 15.0f)) {
        goto L4C;
    }
    if (mResultText && mBonusLabel) {
        message.mSize = 0;
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        sMessageMgr->getMessage(&message, sGiriGiriResultTLayoutName, *mBonusLabel);
        if (message.mText) {
            nw::lyt::TextBox* resultText = mResultText;
            resultText->setString(message.mText, 0, (u32)(message.mSize << 0xF) >> 16);
        }
    }
    sSoundMgr->playBgmNow("FANFARE_GIRIGIRI_BONUS");
L4C:;
    if ((s32)mStateMachine.mTimer < 0x1E) return;
    mStateAnim.isPlaying();
}

void GiriGiriResult::executeCount()
{
    if (updateCount() && mStateAnim.isDone()) mStateMachine.change(cState_EndWait);
}
