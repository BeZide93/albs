#include "Actor/Player/PlayerMagicUpdate.hpp"

#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerMagic::reset()
{
    mAmount = (mIsExtended ? 15.0f : 10.0f) * 60.0f;
    mUseRate = 1.0f;
    mWarningTimer = 0;
    mRecoverDelay = 0;
    mRefillTimer = 0;
    mRefillSpeed = 0.0f;
    unk30.mVelocity = 0.0f;
    unk30.mValue = 0.0f;
    mIsInUse = false;
}

// Merging into a wall uses the gauge up. True when it is empty and the player has to leave the wall.
bool PlayerMagic::update(PlayerWallInfo* wallInfo, bool canRunOut, bool isInEvent)
{
    f32 newRefilledAmount;
    if (!isInEvent) {
        f32 zero_ = 0.0f;
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (mRefillTimer <= 0) {
            s32 scale = bits(wallInfo->mScale);
            if (scale == 0x3F800000 && mIsInUse) {
                f32 newAmount = mAmount - mUseRate;
                mAmount = newAmount;
                if (newAmount > zero_) zero_ = newAmount;
                mAmount = zero_;
                return false;
            }
            f32 extendedSeconds = 15.0f;
            if (scale != 0x3F800000) {
                s32 isOut = 0;
                if (!wallInfo->mIsLeavingForbidden) {
                    f32 amount = mAmount;
                    f32 useRate = mUseRate;
                    if (!(amount <= useRate)) {
                        mAmount = amount - useRate;
                    } else if (canRunOut) {
                        isOut = 1;
                        mAmount = zero_;
                        goto L8F;
                    }
                    isOut = 0;
                }
            L8F:;
                if (!mIsExtended) extendedSeconds = 10.0f;
                f32 maxAmount = extendedSeconds * 60.0f;
                f32 amount2 = mAmount;
                if (amount2 > maxAmount) amount2 = maxAmount;
                f32 amountRate = 1.0f / maxAmount * amount2;
                if (amountRate <= 0.3f) {
                    s32 warningTimer = mWarningTimer;
                    if (amountRate > 0.1f) {
                        if ((warningTimer & 0xF) == 0) sSoundMgr2->playSE(sead::SafeString("SE_S_MAGIC_WARNING"), NULL);
                    } else if ((warningTimer & 7) == 0) {
                        sSoundMgr2->playSE(sead::SafeString("SE_S_MAGIC_WARNING_FAST"), NULL);
                    }
                }
                mWarningTimer++;
                return isOut;
            }
            s32 recoverDelay = mRecoverDelay;
            if (recoverDelay > 0) {
                mRecoverDelay = recoverDelay - 1;
            } else if (recoverDelay == 0) {
                f32 x3 = mAmount + 1.0f;
                mAmount = x3;
                bool isExtended = mIsExtended;
                f32 maxSeconds = isExtended ? extendedSeconds : 10.0f;
                if (maxSeconds * 60.0f < x3) {
                    if (!isExtended) extendedSeconds = 10.0f;
                    mAmount = extendedSeconds * 60.0f;
                }
                mWarningTimer = 0;
            }
        } else {
            f32 refilledAmount = mRefilledAmount;
            f32 refillAmount = mRefillAmount;
            f32 refillStep = (refillAmount - refilledAmount) * 0.1f;
            if (!(refillStep > zero_)) refillStep = -refillStep;
            f32 clampedStep = refillStep;
            if (clampedStep < 1.0f) {
                clampedStep = 1.0f;
            } else if (clampedStep > 3.40282347e38f) {
                clampedStep = 3.40282347e38f;
            }
            if (!(refilledAmount < refillAmount)) {
                if (!(refilledAmount > refillAmount)) goto L36;
                newRefilledAmount = refilledAmount - clampedStep;
                if (!(newRefilledAmount <= refillAmount) && !(newRefilledAmount > refilledAmount)) goto L41;
            } else {
                newRefilledAmount = refilledAmount + clampedStep;
                if (!(refillAmount <= newRefilledAmount) && !(refilledAmount > newRefilledAmount)) goto L41;
            }
            mRefilledAmount = refillAmount;
        L36:;
            mRefillTimer = 0;
            sSoundMgr2->playSE(sead::SafeString("SE_S_MAGIC_RECOVER_FIN"), NULL);
            return false;
        L41:;
            mRefilledAmount = newRefilledAmount;
            mAmount = mAmount + (newRefilledAmount - refilledAmount);
            sSoundMgr2->holdSE("SE_S_MAGIC_RECOVER", NULL);
        }
    }
    return false;
}

void PlayerObject::fillUpMagic()
{
    mMagic->fillUp();
}

void PlayerMagic::fillUp()
{
    mAmount = (mIsExtended ? 15.0f : 10.0f) * 60.0f;
}

void PlayerObject::refillMagic()
{
    mMagic->refill();
}

void PlayerMagic::refill()
{
    f32 x3;
    mRefillTimer = 0x1E;
    f32 maxSeconds2 = 15.0f;
    bool isExtended = mIsExtended;
    if (isExtended) x3 = maxSeconds2;
    if (!isExtended) {
        x3 = 10.0f;
        maxSeconds2 = 10.0f;
    }
    f32 amount = mAmount;
    mRefillSpeed = (x3 * 60.0f - amount) * 0.033333335f;
    mRefillAmount = maxSeconds2 * 60.0f - amount;
    mRefilledAmount = 0.0f;
    unk30.mVelocity = 0.0f;
    unk30.mValue = 0.0f;
}
