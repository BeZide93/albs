#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjVolcanicBomb.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Types.hpp"

void ObjVolcanicBomb::exitFall(s32 next)
{
    mViewDistanceSq = mProfile->mShapeTable.mExecutableDistance;
}

void ObjVolcanicBomb::enterFall()
{
    s16 args = mArgs[2];
    mFrames = args;
    if (args == 0) {
        mShadow->setVisible(true);
        mVelocity.y = -0.5f;
    }
    mViewDistanceSq = -1.0f;
    xlink::EventELink* event = mFallEffect.mEvent;
    if (!event || event->mId != mFallEffect.mId) return;
    event->mFlags = event->mFlags & ~0x44 | 8;
    event->killEmitterSet();
}

void ObjVolcanicBomb::enterWait()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mCollider.mIsEnabled = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    f32 startX = mStartPosition.x;
    f32 startY = mStartPosition.y + 60.0f;
    f32 startZ = mStartPosition.z;
    f32 randomX = sPadMgr->mRandom.getF32() * 2.0f - 1.0f + startX;
    mPrevPosition.x = randomX;
    mPrevPosition.y = startY;
    mPrevPosition.z = startZ;
    mPosition.x = randomX;
    mPosition.y = startY;
    mPosition.z = startZ;
}

void ObjVolcanicBomb::enterDelete()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mFrames = 2;
}

void ObjVolcanicBomb::enterRegist()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mCollider.mIsEnabled = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}
