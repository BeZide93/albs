extern f32 sSinCosTable[];

static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static f32 abs(f32 value)
{
    return value > 0.0f ? value : -value;
}

template <class T>
static T clamp(T value, T min, T max)
{
    return value < min ? min : value > max ? max : value;
}

static f32 length(const sead::Vector3f& vector)
{
    return __builtin_sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
}

static bool isZero(const sead::Vector3f& vector)
{
    return vector.x == 0.0f && vector.y == 0.0f && vector.z == 0.0f;
}

static void moveToward(sead::Vector3f* value, const sead::Vector3f& target, f32 rate)
{
    value->x += (target.x - value->x) * rate;
    value->y += (target.y - value->y) * rate;
    value->z += (target.z - value->z) * rate;
}

static void moveToward(f32* value, f32 target, f32 step)
{
    if (*value < target) {
        f32 next = *value + step;
        *value = target <= next || *value > next ? target : next;
    } else if (*value > target) {
        f32 next = *value - step;
        *value = next <= target || next > *value ? target : next;
    }
}

static bool isAcute(s32 angle)
{
    return (u32)absAngle(&angle) < (u32)degToAngle(90.0f);
}

static f32 divideAngle(u32 angle, s32 divisor)
{
    return (f32)(angle / divisor) + (f32)(angle % divisor) / (f32)divisor;
}

static bool isEmpty(const CameraFocus& focus)
{
    return focus.mMin.x > focus.mMax.x || focus.mMin.y > focus.mMax.y || focus.mMin.z > focus.mMax.z;
}

// The kinds where the camera goes ahead of the player.
static bool hasOffset(u8 kind)
{
    return kind == 0 || kind == 4 || kind == 5 || kind == 6;
}

static bool isVsGanon(const PlayerCamera* camera)
{
    return camera->mVsGanonIndex >= 0 && camera->mVsGanonIndex < 1;
}

static bool isHeightFixed(const PlayerCamera* camera)
{
    return camera->mParam->mIsHeightFixed && !(camera->mUsesAddedDistance && sCameraMgr->mIgnoresFixedHeight);
}

// How far the camera is from a point below it when it stays at one height above the floor.
static f32 getFixedHeightDistance(PlayerCamera* camera, f32 y)
{
    return abs(camera->getAddDistance(true) + (camera->mParam->mDistance + camera->mFloorHeight) - y);
}

static f32 getTowerAtHeight(const TowerCameraParam* param)
{
    f32 y = sPlayerMgr->mPlayerPosition->y;
    if (y <= param->mBottomHeight) return param->mLowAtHeight;
    if (param->mBottomHeight + param->mBlendHeight >= y) {
        return param->mLowAtHeight + (param->mAtHeight - param->mLowAtHeight) * ((y - param->mBottomHeight) / param->mBlendHeight);
    }
    return param->mAtHeight;
}

static void updateAddDistance(PlayerCamera* camera)
{
    f32 prevAddDistance = camera->mAddDistance;
    camera->mAddDistance = camera->getAddDistance(false);
    camera->mCurrentAddDistance = camera->getAddDistance(true);
    f32 prevAddAngleX = camera->mAddAngleX;
    camera->mAddAngleX = camera->getAddAngleX(false);
    camera->mCurrentAddAngleX = camera->getAddAngleX(true);
    bool wasHeightFixed = camera->mIsHeightFixed;
    camera->mIsHeightFixed = isHeightFixed(camera);

    if (camera->mAddDistanceFrames == -1) {
        camera->mAddDistanceFrames = -2;
    } else if (camera->mAddDistance != prevAddDistance || camera->mAddAngleX != prevAddAngleX || camera->mIsHeightFixed != wasHeightFixed) {
        camera->mAddDistanceDuration = camera->mAddDistanceFrames >= 0 ? 30.0f : 1.0f;
        camera->mStartAddDistance = prevAddDistance;
        camera->mAddDistanceFrames = 0;
        camera->mCurrentAddDistance = camera->getAddDistance(true);
        camera->mStartAddAngleX = prevAddAngleX;
        camera->mCurrentAddAngleX = camera->getAddAngleX(true);
    } else if (camera->mAddDistanceFrames < 0) {
        camera->mAddDistanceDuration = 1.0f;
        camera->mAddDistanceFrames = 0;
    } else {
        camera->mAddDistanceFrames++;
    }
}

static void updateFissureSide(PlayerCamera* camera, PlayerCameraInfo* player, FissureSide prevSide)
{
    sead::Vector3f* position = sPlayerMgr->mPlayerPosition;
    s32 angle = *sPlayerMgr->mPlayerAngle;
    switch (camera->mFissureView) {
    case cFissureView_Search: {
        s32 side = sCameraMgr->findFissure(position, angle, NULL, 6.7599993f, true);
        if (side == cFissureSide_None || side == cFissureSide_Near) side = sCameraMgr->findFissure(position, angle + 0x80000000, NULL, 13.25f, false);
        if (side == cFissureSide_Front || side == cFissureSide_Back) {
            camera->mFissureView = cFissureView_On;
            camera->mFissureSide = (FissureSide)side;
            camera->mFissureFrames = 0;
        }
        break;
    }
    case cFissureView_On:
        camera->mFissureSide = prevSide;
        if (camera->mFissureFrames < 0xFF) camera->mFissureFrames++;
        break;
    default: {
        s32 wallAngle = getAngle(player->mWallInfo->mNormal.x, player->mWallInfo->mNormal.z);
        camera->mFissureSide = (FissureSide)sCameraMgr->findFissure(position, angle, &wallAngle, 13.25f, false);
        if (camera->mFissureSide == cFissureSide_None && (prevSide == cFissureSide_Front || prevSide == cFissureSide_Back)) camera->mLastFissureSide = prevSide;
        break;
    }
    }
}

// Sets the angle that the camera is to look down at; true if it is the one along a wall.
static bool updateTargetAngleX(PlayerCamera* camera, const CameraView* view)
{
    if (camera->mIsWallMode) {
        if (camera->mUraOmoteOutFrames >= 30 || camera->mFissureView == cFissureView_Search || (camera->mFissureView == cFissureView_On && camera->mFissureFrames < 5)) {
            camera->mTargetAngleX = sFissureAngleX;
            return false;
        }
        if (camera->mHasFixedPosition) {
            sead::Vector3f way;
            way.setSub(camera->mFixedPosition, view->mAt);
            camera->mTargetAngleX = getAngle(way.y, __builtin_sqrtf(way.x * way.x + way.z * way.z));
            return false;
        }
        if (camera->mHasFixedAngle) {
            camera->mTargetAngleX = camera->mFixedAngleX;
            return false;
        }
        camera->mTargetAngleX = camera->mIsEnteringWall ? degToAngle(camera->mWallParam->mAngleX) : camera->mWallAngleX;
        if (isVsGanon(camera)) camera->mTargetAngleX += sVsGanonViews[camera->mVsGanonIndex].mAngleX;
        return !camera->mIsEnteringWall;
    }

    if (camera->mTowerCamera != NULL) {
        if (camera->mHasTowerPosition) camera->mTargetAngleX = camera->mTowerCamera->getParam()->mAngleX;
        return false;
    }
    camera->mTargetAngleX = degToAngle(camera->mParam->mAngleX);
    s32 addAngleX = camera->getAddAngleX(true);
    if (addAngleX != 0) camera->mTargetAngleX = clamp(camera->mTargetAngleX + addAngleX, degToAngle(-89.9f), degToAngle(89.9f));
    return false;
}

// Along a wall the angle follows a curve; a new target makes it longer.
static void updateWallAngleX(PlayerCamera* camera, s32 prevTargetAngleX)
{
    s32 prevAngleX = camera->mCurrentAngleX;
    if (camera->mTargetAngleX != prevTargetAngleX) {
        s32 change = prevTargetAngleX - camera->mTargetAngleX;
        camera->mAngleXEndFrame += divideAngle(absAngle(&change), sWallAngleXSpeed);
        if (camera->mAngleXEndFrame - camera->mAngleXFrame < 5.0f) camera->mAngleXEndFrame = camera->mAngleXFrame + 5.0f;
        if (camera->mAngleXEndFrame - camera->mAngleXFrame > 30.0f) camera->mAngleXEndFrame = camera->mAngleXFrame + 30.0f;
        camera->mAngleXStartFrame = camera->mAngleXFrame;
        camera->mAngleXStart = camera->mCurrentAngleX;
        camera->mAngleXStartSpeed = camera->mAngleXSpeed;
        camera->mAngleXFrame += 1.0f;
    } else {
        if (!(camera->mAngleXEndFrame > 0.0f)) return;
        camera->mAngleXFrame += 1.0f;
        if (camera->mAngleXFrame >= camera->mAngleXEndFrame) {
            camera->mCurrentAngleX = camera->mTargetAngleX;
            camera->mAngleXSpeed = 0;
            camera->mAngleXStartSpeed = 0;
            camera->mAngleXFrame = 0.0f;
            camera->mAngleXStartFrame = 0.0f;
            camera->mAngleXEndFrame = 0.0f;
            return;
        }
    }
    camera->mCurrentAngleX = camera->calcWallAngleX();
    camera->mAngleXSpeed = camera->mCurrentAngleX - prevAngleX;
}

static bool isOnMovingGround()
{
    s32 groundId = sPlayerMgr->getGroundActorId();
    if (groundId == 0) return false;
    Actor* ground = sActorMgr->mTable.findById(groundId);
    if (ground == NULL) return false;
    s32 actorId = ground->getActorId();
    return actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapFloatAlways || actorId == cActorId_MapPartsMove;
}

// Whether the player is at the edge of the picture and goes on out of it.
static bool isLeavingView(const PlayerCamera* camera, const sead::Vector3f& move)
{
    if (!(move.x * move.x + move.z * move.z > 0.0f)) return false;
    s32 sides = sCameraMgr->getOutsideFlags(sPlayerMgr->mPlayerPosition, 0.667f);
    if (sides == 0) return false;
    s32 angle = camera->mAngleY - getAngle(move.x, move.z);
    if (sides & 4) {
        if (isAcute(angle + degToAngle(-90.0f))) return true;
    } else if (sides & 8) {
        if (isAcute(angle + degToAngle(90.0f))) return true;
    }
    if (sides & 2) return isAcute(angle);
    return (sides & 1) && isAcute(angle + 0x80000000);
}

// After it was held the camera gets back to the player little by little, faster while the player moves.
static void updateFollowRate(PlayerCamera* camera, const PlayerCameraInfo* player)
{
    if (!(camera->mFollowRate < 1.0f)) return;
    if ((player->mKind == 4 || player->mKind == 5) && (camera->mIsHeld || !camera->mIsHoldRequested)) {
        camera->mFollowRate = 1.0f;
        return;
    }

    sead::Vector3f move;
    sPlayerMgr->getMove(&move);
    f32 moveLengthSq = move.x * move.x + move.y * move.y + move.z * move.z;
    bool isFollowing = true;
    if (moveLengthSq > 0.0004f) {
        camera->mReleaseFrames = 0xFF;
    } else if (camera->mIsHeld || (!camera->mIsHoldRequested && camera->mReleaseFrames >= 5)) {
        camera->mReleaseFrames = 0xFF;
        isFollowing = isOnMovingGround();
    } else {
        camera->mReleaseFrames++;
        if (moveLengthSq < 0.0015f) moveLengthSq = 0.0015f;
    }

    if (isFollowing || isLeavingView(camera, move)) {
        f32 step = __builtin_sqrtf(moveLengthSq) * 0.3f;
        if (step > 0.2f) step = 0.2f;
        f32 rate = camera->mFollowRate + step;
        camera->mFollowRate = rate > 1.0f ? 1.0f : rate;
    } else {
        camera->mFollowRate *= 0.98f;
    }
}

// The camera on the line from the tower through the player.
static void calcTowerPosition(PlayerCamera* camera, const PlayerCameraInfo* player, sead::Vector3f* at)
{
    TowerCameraParam* param = camera->mTowerCamera->getParam();
    TagTowerCamera* tower = camera->mTowerCamera;
    sead::Vector3f* position = sPlayerMgr->mPlayerPosition;
    f32 x = position->x - tower->mPosition.x;
    f32 z = position->z - tower->mPosition.z;
    f32 radius = __builtin_sqrtf(x * x + z * z);
    camera->mTurnsAroundTower = position->y > param->mBottomHeight && param->mInnerRadius <= radius;
    if (camera->mTurnsAroundTower) {
        f32 rate = 1.0f;
        if (param->mOuterRadius > param->mInnerRadius) {
            rate = (radius - param->mInnerRadius) / (param->mOuterRadius - param->mInnerRadius);
            if (rate > 1.0f) rate = 1.0f;
        }
        camera->mTowerRadiusRate = rate;
    }

    f32 y = at->y;
    *at = tower->mPosition;
    at->y = getTowerAtHeight(param) + y;

    sead::Vector3f toTower;
    toTower.setSub(camera->mTowerCamera->mPosition, *player->mPosition);
    if (camera->mTurnsAroundTower) camera->mTowerAngle = getAngle(toTower.x, toTower.z);

    sead::Matrix34f turn;
    makeRotation(&turn, 0, camera->mTowerAngle, 0);
    sead::Matrix34f move = { {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, param->mDistance },
    } };
    sead::Matrix34f tilt;
    makeRotation(&tilt, -param->mAngleX, 0, 0);
    multiplyMatrix(&tilt, &tilt, &move);
    sead::Matrix34f matrix;
    multiplyMatrix(&matrix, &turn, &tilt);
    sead::Vector3f offset = { matrix.m[0][3], matrix.m[1][3], matrix.m[2][3] };
    camera->mTowerPosition.setAdd(*at, offset);
    camera->mHasTowerPosition = true;
    camera->unk249 = 0;
    camera->mIsAtFixedHeight = false;
}

static f32 calcDistance(PlayerCamera* camera, f32 atHeight)
{
    f32 distance = camera->mZoom.mDistance;
    if (!camera->mIsWallMode) {
        if (isHeightFixed(camera)) {
            distance = getFixedHeightDistance(camera, atHeight);
            if (sCameraMgr->mIsAddDistanceChanged || sCameraMgr->mIsAddAngleXChanged || sCameraMgr->mIgnoresFixedHeight) sCameraMgr->mCamera->startShortBlend();
        } else if (camera->mParam->mIsHeightFixed && camera->mAddDistanceFrames >= 0) {
            f32 rate = camera->mAddDistanceFrames / camera->mAddDistanceDuration;
            if (!(rate >= 1.0f)) {
                f32 fixedDistance = getFixedHeightDistance(camera, atHeight);
                distance = fixedDistance + (distance - fixedDistance) * rate;
            }
        }
        camera->mDistance = distance;
    }

    if (camera->mTowerCamera == NULL) {
        camera->mTowerDistance = 0.0f;
        return distance;
    }
    TowerCameraParam* param = camera->mTowerCamera->getParam();
    if (camera->mTowerDistance != 0.0f) {
        moveToward(&camera->mTowerDistance, param->mDistance, param->mDistanceStep);
        return camera->mTowerDistance;
    }
    moveToward(&distance, param->mDistance, 0.08f);
    camera->mTowerDistance = distance;
    return distance;
}

// What there is to see around the player pulls the camera; false if there is nothing.
static bool lookAround(PlayerCamera* camera, PlayerCameraInfo* player, sead::Vector3f* at, f32* distance)
{
    sead::Vector3f base = *at;
    sead::Vector3f move = sead::Vector3f::zero;
    if (camera->mTowerCamera == NULL) camera->mLookAroundFocus.lookAround(at);
    if (camera->mIsFirstCalcDone) {
        if (isEmpty(camera->mLookAroundFocus)) {
            camera->mLookAroundFocus.apply(at, distance, true, true, false);
        } else {
            camera->mLookAroundFocus.apply(at, distance, false, false, true);
            move.setSub(*at, base);
            sead::Vector3f position, offset;
            calcViewPosition(&position, at, camera->mTargetAngleX, camera->mTargetAngleY, *distance);
            camera->mLookAroundFocus.keepPlayerInView(&offset, at, &position, camera->mZoom.getModeAtHeight(false), &camera->mOffset);
            at->setAdd(*at, offset);
            camera->mLookAroundFocus.mPriority = 0;
            camera->mLookAroundFocus.mMaxDistance = 0.0f;
        }
    }
    if (isEmpty(camera->mLookAroundFocus) || (player->mFlags & 4)) return false;

    camera->applyRoomLimit(at, player->mPosition, &base, *distance);
    f32 moveLength = length(move);
    if (camera->mIsJustStarted && moveLength == 0.0f) {
        if (length(camera->mLookAroundOffset) > 0.05f) camera->mFollowRate = camera->mResumeFollowRate;
    } else {
        camera->mLookAroundLength = moveLength;
    }
    if (camera->mFollowRate < 1.0f && camera->mLookAroundLength > 0.0f) {
        sead::Vector3f way = { at->x - base.x, at->y - base.y, at->z - base.z };
        f32 rate = length(way) / camera->mLookAroundLength;
        if (camera->mFollowRate < rate) camera->mFollowRate = rate > 1.0f ? 1.0f : rate;
    }
    return true;
}

static f32 getAtRate(const PlayerCamera* camera, const CameraFollowParam& param)
{
    f32 rate = (1.0f - __builtin_sqrtf(1.0f - param.mRate)) * camera->mFollowRate;
    if (rate != rate) return 1.0f;
    if (rate < 0.2f && camera->mUsesAddedDistance && camera->mAddDistanceFrames >= 0 && sCameraMgr->mAddAngleX != camera->mStartAddAngleX
        && camera->mAddDistanceDuration > camera->mAddDistanceFrames) {
        return 0.2f;
    }
    return rate;
}

static void lookAtTower(PlayerCamera* camera, CameraView* view)
{
    TowerCameraParam* param = camera->mTowerCamera->getParam();
    sead::Vector3f way;
    way.setSub(view->mAt, view->mPosition);
    f32 newLength = param->mDistance;
    f32 sin = sinOf(camera->mAngleX);
    if (sin != 0.0f) newLength += getTowerAtHeight(param) / sin;
    f32 oldLength = length(way);
    if (oldLength > 0.0f) {
        f32 scale = newLength / oldLength;
        way.x *= scale;
        way.y *= scale;
        way.z *= scale;
    }
    view->mAt.setAdd(view->mPosition, way);
}

// Looks at the player from the side of the arena that Ganon isn't at.
static void lookAtVsGanon(PlayerCamera* camera, CameraView* view)
{
    if (!camera->mHasGanonPosition) {
        camera->mVsGanonTargetAngleY = 0;
        camera->mVsGanonAngleY = 0;
        return;
    }
    sead::Vector3f playerWay, ganonWay;
    playerWay.setSub(*sPlayerMgr->mPlayerPosition, camera->mVsGanonCenter);
    ganonWay.setSub(camera->mGanonPosition, camera->mVsGanonCenter);
    s32 playerAngle = getAngle(playerWay.x, playerWay.z);
    s32 angle = playerAngle - getAngle(ganonWay.x, ganonWay.z);
    s32 angleSize = angle;
    angleSize = absAngle(&angleSize);
    s32 maxAngle = sVsGanonViews[camera->mVsGanonIndex].mMaxAngle;
    s32 turn;
    if ((u32)maxAngle > (u32)angleSize) {
        turn = (u32)angleSize / 2;
    } else {
        turn = maxAngle * ((f32)(0x80000000 - angleSize) / (f32)(0x80000000 - maxAngle)) * 0.5f;
    }
    if (angle > 0) turn = -turn;
    camera->mVsGanonTargetAngleY = playerAngle + turn + 0x80000000;

    sead::Matrix34f rotation;
    makeRotation(&rotation, 0, camera->mVsGanonAngleY, 0);
    sead::Vector3f at = { 0.0f, 0.0f, -__builtin_sqrtf(playerWay.x * playerWay.x + playerWay.z * playerWay.z) };
    transformPoint(&at, &rotation, &at);
    f32 y = view->mAt.y;
    view->mAt.setAdd(camera->mVsGanonCenter, at);
    view->mAt.y = y;
}

// The entry into a wall is over once the player moves along it.
static void updateWallEntry(PlayerCamera* camera)
{
    sead::Vector3f* position = sPlayerMgr->mPlayerPosition;
    if (sPlayerMgr->mWallInfo->mScale != 0.0f) {
        camera->mWallEntryPosition = *position;
        return;
    }
    f32 x = camera->mWallEntryPosition.x - position->x;
    f32 y = camera->mWallEntryPosition.y - position->y;
    f32 z = camera->mWallEntryPosition.z - position->z;
    if (x * x + y * y + z * z >= 0.000009f && !(camera->mHasFixedPosition && camera->mIsFixedCameraOnActor)) {
        camera->mIsEnteringWall = false;
        camera->mTurnsSlowly = false;
        camera->mCurrentAngleX = camera->mAngleX;
        camera->mCurrentAngleY = camera->mAngleY;
        camera->mWallAngleX = camera->mAngleX;
        camera->mAngleXStart = camera->mAngleX;
        camera->mAngleXStartFrame = 0.0f;
        camera->mAngleXFrame = 0.0f;
        camera->mAngleXSpeed = 0;
        camera->mAngleXStartSpeed = 0;
        camera->mAngleXEndFrame = 0.0f;
    }
}

void PlayerCamera::calc(CameraView* view, PlayerCameraInfo* player)
{
    bool isZoomResetRequested = sCameraMgr->mIsZoomResetRequested;
    sCameraMgr->mIsZoomResetRequested = false;
    if (isZoomResetRequested) mZoom.reset();
    updateAddDistance(this);
    if (mIsWallViewKept && isVsGanon(this) && !mKeepsWallView) toggleWallMode();
    if (mIsHeld && !mIsHoldRequested) view->mAt = mHeldPosition;

    FissureSide prevFissureSide = mFissureSide;
    mFissureSide = cFissureSide_None;
    if (mIsWallMode) {
        if (mFissureView != cFissureView_Off || mUraOmoteOutFrames < 10) updateFissureSide(this, player, prevFissureSide);
    } else if (mTowerCamera != NULL) {
        f32 y = player->mPosition->y;
        f32 x = mTowerCamera->mPosition.x;
        f32 z = mTowerCamera->mPosition.z;
        view->mAt.y = y + getTowerAtHeight(mTowerCamera->getParam());
        view->mAt.x = x;
        view->mAt.z = z;
    }

    bool wasFixedCameraOnActor = mIsFixedCameraOnActor;
    if (!mIsWallMode || !mIsEnteringWall) mIsFixedCameraOnActor = false;
    bool isModeChanged = mIsModeChanged;
    f32 prevFovy = view->mFovy;
    if (isModeChanged) {
        startMode(view, player);
        mIsEnteringWall = mIsWallMode;
        if (mIsWallMode) {
            mIsEdgeResetNeeded = true;
            mHadNoEdgeSide = false;
            mIsFirstEntryFrame = true;
            mIsEntryTurnDone = false;
            mEdgeFrames = 0;
            mKeepInViewFrames = 0;
        }
        mFollowRate = 1.0f;
    }
    if (!mIsWallMode) {
        f32 step = abs((player->mFloorHeight - mFloorHeight) * (mIsJustStarted ? 1.0f : 0.1f));
        moveToward(&mFloorHeight, player->mFloorHeight, clamp(step, 0.01f, 3.40282347e38f));
    }
    if (mBlendRate > 0.0f) moveToward(&view->mAt, mBlendAt, mBlendRate);

    s32 prevTargetAngleX = mTargetAngleX;
    bool isWallAngleX = updateTargetAngleX(this, view);
    if (mFissureView == cFissureView_On && mFissureFrames >= 5) {
        chase(&mCurrentAngleX, mTargetAngleX, degToAngle(1.0f));
    } else if (isWallAngleX) {
        updateWallAngleX(this, prevTargetAngleX);
    } else {
        chase(&mCurrentAngleX, mTargetAngleX, mUraOmoteOutFrames < 0 ? degToAngle(2.5f) : degToAngle(0.5f));
    }
    mAngleX = mCurrentAngleX;
    calcAngleY(player, &view->mAt);

    if (hasOffset(player->mKind) || player->mKind == 8) {
        bool hasNoFocus = player->mKind == 8 && isEmpty(mFocus);
        sead::Vector3f at = view->mAt;
        at.y -= mAtHeight;
        if (mIsJustStarted) at.setSub(at, mLookAroundOffset);
        mOffset.calc(player, &at, hasNoFocus);
    } else {
        mOffset.reset(false);
    }
    mZoom.calc();
    mAtHeight += (mZoom.getAtHeight(player) - mAtHeight) * sAtHeightRate;
    updateFollowRate(this, player);

    sead::Vector3f targetAt;
    f32 distance;
    for (bool isFirstTry = true;; isFirstTry = false) {
        targetAt = *player->mPosition;
        if (mIsWallMode && mHasFixedPosition) mOffset.reset(false);
        sead::Vector3f offset;
        mOffset.get(&offset, !mIsWallMode, NULL);
        targetAt.setAdd(targetAt, offset);
        targetAt.y += mIsWallMode ? mWallAtHeight : mAtHeight;
        if (!mIsWallMode && mTowerCamera != NULL) {
            calcTowerPosition(this, player, &targetAt);
        } else {
            mTowerTurnRate = 0.0f;
        }
        distance = calcDistance(this, targetAt.y);

        if (!mIsFirstCalcDone) break;
        if (isEmpty(mFocus)) {
            mFocus.apply(&targetAt, &distance, true, true, false);
            break;
        }
        mFocus.apply(&targetAt, &distance, isFirstTry, false, false);
        if (!mIsWallMode && isFirstTry) {
            sead::Vector3f position;
            calcViewPosition(&position, &targetAt, mTargetAngleX, mTargetAngleY, distance);
            if (!mOffset.keepPlayerInView(&targetAt, &position, mZoom.getModeAtHeight(false))) continue;
        }
        mFocus.mPriority = 0;
        mFocus.mMaxDistance = 0.0f;
        break;
    }
    if (!mIsWallMode && !(player->mFlags & 4)) applyRoomLimit(&targetAt, player->mPosition, NULL, distance);
    if (mIsWallMode || !lookAround(this, player, &targetAt, &distance)) {
        mLookAroundOffset.x = 0.0f;
        mLookAroundOffset.y = 0.0f;
        mLookAroundOffset.z = 0.0f;
    }
    mIsFirstCalcDone = true;

    const CameraFollowParam& followParam = sFollowParams[mIsEnteringWall ? 7 : player->mKind];
    f32 rate = getAtRate(this, followParam);
    sead::Vector3f prevAt = view->mAt;
    if ((!mIsHeld || mIsHoldRequested) && !(mIsWallMode && !mIsEnteringWall && isVsGanon(this) && mHasGanonPosition)) {
        chaseRate(&view->mAt, wasFixedCameraOnActor ? mFixedCameraActorPosition : targetAt, rate, followParam.mMinStep, followParam.mMaxStep);
    }
    if (mBlendRate > 0.0f) moveToward(&view->mAt, prevAt, mBlendRate);

    if (mIsEnteringWall) {
        calcWallEntry(view, player, isModeChanged, distance, rate, followParam.mMinStep, followParam.mMaxStep, (player->mFlags & 2) || isModeChanged);
    } else {
        calcPosition(view, player, isModeChanged, distance, (player->mFlags & 2) || isModeChanged);
        if (mIsWallMode) {
            if (mFissureView == cFissureView_Off) mOffset.stopAtWalls(&view->mAt, player->mPosition);
        } else if (!isEmpty(mLookAroundFocus) && !isZero(mLookAroundOffset) && hasOffset(player->mKind)) {
            sead::Vector3f push = { 0.0f, 0.0f, 0.0f };
            if (sMapMgr->limitCamera(&push, &view->mPosition, player->mPosition) && !isZero(push)) {
                view->mPosition.setAdd(view->mPosition, push);
                view->mAt.setAdd(view->mAt, push);
            }
        }
    }
    if (!mIsWallMode && mTowerCamera != NULL) lookAtTower(this, view);
    if (mIsWallMode && !mIsEnteringWall && isVsGanon(this)) {
        lookAtVsGanon(this, view);
        mOffset.reset(false);
    }

    view->mFovy = mIsWallMode ? mWallFovy : mZoom.mFovy;
    if (mIsEnteringWall) {
        view->mFovy = prevFovy + (view->mFovy - prevFovy) * rate;
        if (!isModeChanged && !player->mIsPreWallIn) updateWallEntry(this);
    }
    mIsJustStarted = false;
    if (mIsHeld && mIsHoldRequested) mHeldPosition = view->mAt;
    mIsHoldRequested = false;
    Event* event = sEventMgr->mCurrent;
    if (!sead::IsDerivedFrom<RoomChangeEvent>(event)) {
        mFissureView = cFissureView_Off;
        if (event == NULL) mTowerCamera = NULL;
    }
    CameraController::calc(view, player);
}
