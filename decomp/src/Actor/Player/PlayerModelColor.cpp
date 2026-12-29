#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PlayerModel::copyGroundTo(ActorModel* model)
{
    model->setGroundMaterial(mModel->getGroundMaterial());
    model->setGroundKind(mModel->getGroundKind());
}

void PlayerModel::setColor(s32 index, sead::Color4u8* color)
{
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; num > i; i++) {
        mModel->setConstantColor(i, index, (u32*)color);
    }
}

void PlayerModel::restoreColor(s32 index)
{
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; i < num; i++) {
        mModel->setConstantColor(i, index, (u32*)((u8*)this + index * 4 + 0x108));
    }
}

void PlayerModel::setFace(s32 face)
{
    AnimTrack* track = mFaceAnimator->mTracks;
    if (track->mFrame != (f32)(u32)face) {
        track->mFrame = (f32)(u32)face;
        track->mIsFrameSet = true;
    }
    mFaceAnimator->update();
}

void PlayerModel::setLookAt(bool isOn, sead::Vector3f* position, f32 rate, f32 a4)
{
    mIsLookingAt = isOn;
    mLookAtPosition.x = position->x;
    mLookAtPosition.y = position->y;
    mLookAtPosition.z = position->z;
    mLookAtRate = rate;
    mLookAtDamping = a4;
    if (isOn) mIsHeadTurned = true;
}
