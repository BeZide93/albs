static f32 clamp(f32 value, f32 min, f32 max)
{
    return value > max ? max : value > min ? value : min;
}

void EnemyShadowLink::avoidObstacles(s32* angle)
{
    if (mIsSandPillarAhead) {
        mMove = cShadowLinkMove_Toward;
        if (mTouchesCode6) {
            sead::Vector3f toPlayer = *Actor::getPlayerPosition();
            toPlayer.x = clamp(toPlayer.x, -8.0f, 8.0f);
            toPlayer.z = clamp(toPlayer.z, -8.0f, 8.0f);
            toPlayer.setSub(toPlayer, mPosition);
            *angle = angleOf(toPlayer);
            return;
        }
    }

    if (mIsOnSandPillar) {
        if (mPosition.y < 2.0f) {
            bool isFound = false;
            if (mToPlayer.x >= 0.0f) {
                if (sweepAhead(0x40000000, 3.0f, 0.1f)) {
                    *angle = 0x40000000;
                    isFound = true;
                }
            } else if (sweepAhead(0xC0000000, 3.0f, 0.1f)) {
                *angle = 0xC0000000;
                isFound = true;
            }
            if (mToPlayer.z >= 0.0f) {
                if (sweepAhead(0, 3.0f, 0.1f)) {
                    *angle = 0;
                    return;
                }
            } else if (sweepAhead(0x80000000, 3.0f, 0.1f)) {
                *angle = 0x80000000;
                return;
            }
            if (isFound) return;
        }
    } else if (mTouchesSandPillar) {
        mMove = cShadowLinkMove_Toward;
        if (avoidSandPillar(angle)) return;
    }

    if (!mTouchesSandPillar && mIsPushingWall && !mTouchesCode6 && mMove == cShadowLinkMove_Toward) {
        sead::Vector3f alongWall = mMoveDirection;
        alongWall.setAdd(alongWall, mPushedWallNormal);
        *angle = angleOf(alongWall);
    }

    if (mAvoidsPlayer && !isPlayerOpen()) {
        sead::Vector3f center;          // in front of the player
        sead::Vector3f side;
        sead::Vector3f fromCenter;
        sead::Vector3f target;          // stays unset if the danger isn't on this side of the player
        makeVector(&center, *sPlayerMgr->mPlayerAngle, mDangerDistance);
        center.y = 0.0f;
        center.setAdd(center, *Actor::getPlayerPosition());
        makeVector(&side, *sPlayerMgr->mPlayerAngle + 0x40000000, 1.0f);
        side.y = 0.0f;
        fromCenter.setSub(mPosition, center);
        f32 distance = mDangerDistance;
        if (distance <= 0.0f) {
            distance = 5.0f;
            center = *Actor::getPlayerPosition();
        }
        s32 turn = mIsPushingWall || mTouchesCode6 ? 0x238E38E3 : 0x71C71C7;       // 50 or 10 degrees

        bool avoids = true;
        if (mDangerDistance > 0.0f) {
            sead::Vector3f toCenter;
            toCenter.setSub(center, *Actor::getPlayerPosition());
            if (toCenter.x * mFromPlayer.x + toCenter.y * mFromPlayer.y + toCenter.z * mFromPlayer.z >= 0.3f) {
                bool isBeside = side.x * fromCenter.x + side.y * fromCenter.y + side.z * fromCenter.z > 0.0f;
                makeVector(&target, isBeside ? angleOf(fromCenter) + turn : angleOf(fromCenter) - turn, distance);
                target.y = 0.0f;
            }
        } else if ((mWeapons.isFarItem(mWeapons.mItemX) || mWeapons.isFarItem(mWeapons.mItemY)) && ++mAvoidFrames < 300) {
            makeVector(&target, angleOf(fromCenter) + turn, distance);
            target.y = 0.0f;
            ShadowLinkState* state = mStateMgr->mCurrentState;
            if (state == &mStateMgr->mSwordState && (s32)state->getStateMachine()->mTimer >= 10) mWantsOtherWeapon = true;
        } else {
            avoids = false;
        }
        if (avoids) {
            target.setAdd(target, center);
            fromCenter.setSub(target, mPosition);
            *angle = angleOf(fromCenter);
        }
    } else {
        mAvoidFrames = 0;
    }

    if (!avoidActor(cActorId_ObjFirePillar, angle, NULL, 4.0f, NULL) && !avoidActor(cActorId_ObjTornade, angle, NULL, 8.0f, NULL)) {
        if (mStateMgr->mCurrentState == &mStateMgr->mBombState || !avoidActor(cActorId_ObjBombS, angle, NULL, 4.0f, NULL)) avoidBoomerang(angle);
    }
    f32 enemyDistance = 0.0f;
    s32 enemyAngle = 0;
    if (avoidActor(cActorId_EnemyDeviland, angle, &enemyDistance, 4.0f, &enemyAngle)) EnemyDeviland::getRuntimeTypeInfoStatic();
    if (avoidActor(cActorId_EnemyBee, angle, &enemyDistance, 1.0f, &enemyAngle)) {
        if (mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
            mTargetAngle = enemyAngle;
            mAngle = enemyAngle;
        }
        mIsBeeNear = true;
    }
    avoidActor(cActorId_MojLavaUp, angle, NULL, 3.0f, NULL);

    if (sStageMgr->mLocation.mCourse == cCourse_CrossBattle && sStageMgr->mLocation.mStage == 3) {
        sead::Vector3f ahead;
        makeVector(&ahead, *angle, 2.0f);
        ahead.y = 0.0f;
        ahead.setAdd(ahead, mPosition);
        if (isWithoutGround(&ahead) || mIsIceAhead) *angle += 0x40000000;
        turnFromActor(cActorId_MojBlockBound, angle, 3.0f);
    }
}
