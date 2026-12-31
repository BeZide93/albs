#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/EnemyTogegoma.hpp"
#include "Actor/Boss/TogegomaPhase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Gfx/Shadow.hpp"
#include "Types.hpp"

void EnemyTogegoma::exitMove(s32 next)
{
    if (mHasMoveWall == 1) {
        sCollisionMgr->removeBody(mMoveWallBody);
        mHasMoveWall = false;
    }
}

void EnemyTogegoma::exitRide(s32 next)
{
    mBodyAttack.mIsEnabled = true;
}

void EnemyTogegoma::exitStun(s32 next)
{
    mBodyAttack.mIsEnabled = true;
}

void EnemyTogegoma::enterMove()
{
    mSpeed = 0.0f;
    TogegomaPhase phase = mPhase;
    if (phase == cTogegomaPhase_FiveDisks) {
        mMaxSpeed = 0.14f;
    } else {
        mMaxSpeed = phase == cTogegomaPhase_ThreeDisks ? 0.1f : 0.06f;
    }
    BossEvent::startFight();
    if (mLowerDiskNum != 0 && !mHasMoveWall) {
        sCollisionMgr->addBody(mMoveWallBody, 3);
        mHasMoveWall = true;
    }
}

void EnemyTogegoma::enterRide()
{
    AnimRequest animRequest(0xD, 8, false);
    mAnimator->play(&animRequest);
    mSpinsSlowly = true;
    mBodyAttack.mIsEnabled = false;
}

void EnemyTogegoma::enterSpin()
{
    AnimRequest animRequest(0xF, 0xA, false);
    mAnimator->play(&animRequest);
    mTopAttack.mIsEnabled = true;
}

void EnemyTogegoma::enterStun()
{
    AnimRequest animRequest(0xC, 0xA, false);
    mAnimator->play(&animRequest);
    mBodyAttack.mIsEnabled = false;
}

void EnemyTogegoma::enterWait()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mBodyAttack.mIsEnabled = false;
}
