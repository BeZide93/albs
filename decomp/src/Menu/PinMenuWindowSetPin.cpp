#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/PinMenuWindow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PinMenuWindow::setPin(sead::Vector2f* position, PinColor color)
{
    f32 y;
    f32 offset;
    mPosition.x = position->x;
    mPosition.y = position->y;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    copy<2>(&rootPane->mTranslate, position);
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    y = position->y;
    if (y > 20.0f) {
        mIsPinLow = false;
    } else {
        mIsPinLow = true;
    }
    f32 x2 = position->x;
    f32 frame = y <= 20.0f ? 0.0f : 1.0f;
    if (x2 < -50.0f) {
        offset = 2.0f;
    } else {
        if (x2 <= 30.0f) goto L26;
        offset = 4.0f;
    }
    frame += offset;
L26:;
    mLayout->play(mBalloonAnim.mIndex, 0.0f, 0.0f);
    AnimLayout* layout = mLayout;
    s16 index = mBalloonAnim.mIndex;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    tracks->mFrame = frame;
    tracks->mTransform->mFrame = frame;
    mColor = color;
    if (color == cPinColor_Red) {
        mRedAnim.showLastFrame();
        mBlueAnim.stop();
        mYellowAnim.stop();
        mRedCheckOutAnim.stop();
        mBlueCheckOutAnim.showLastFrame();
        mYellowCheckOutAnim.showLastFrame();
        return;
    }
    if (color == cPinColor_Blue) {
        mRedAnim.stop();
        mBlueAnim.showLastFrame();
        mYellowAnim.stop();
        mRedCheckOutAnim.showLastFrame();
        mBlueCheckOutAnim.stop();
        mYellowCheckOutAnim.showLastFrame();
        return;
    }
    if (color != cPinColor_Yellow) return;
    mRedAnim.stop();
    mBlueAnim.stop();
    mYellowAnim.showLastFrame();
    mRedCheckOutAnim.showLastFrame();
    mBlueCheckOutAnim.showLastFrame();
    mYellowCheckOutAnim.stop();
}
