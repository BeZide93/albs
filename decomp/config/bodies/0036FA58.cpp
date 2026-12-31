extern f32 sSinCosTable[];

static f32 cosOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[2] + entry[3] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static f32 dot(const sead::Vector3f& a, const sead::Vector3f& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static f32 lengthOf(const sead::Vector3f& vector)
{
    return __builtin_sqrtf(dot(vector, vector));
}

static bool isMerged(const PlayerCameraInfo* player)
{
    return player->mWallInfo->mScale != 1.0f;
}

// The kinds that look as far ahead as the camera can.
static bool isLookingFar(u8 kind)
{
    return kind == 4 || kind == 5 || kind == 6;
}

static bool isMoving(const PlayerCameraInfo* player)
{
    if (player->mSpeed > 0.0f && !(player->mFlags & 1)) return true;
    return player->mCarryMove.x != 0.0f || player->mCarryMove.y != 0.0f || player->mCarryMove.z != 0.0f;
}

// How far the camera goes ahead of the player: less to the sides than up and down.
static f32 getMaxLength(s32 angle)
{
    f32 sin, cos;
    sinCos(&sin, &cos, angle);
    f32 x = sin * 2.0f;
    f32 z = cos * 2.5f;
    return __builtin_sqrtf(x * x + z * z);
}

static void scaleToLength(sead::Vector3f* vector, f32 newLength)
{
    f32 oldLength = lengthOf(*vector);
    if (oldLength > 0.0f) {
        f32 scale = newLength / oldLength;
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}

static void chase(sead::Vector3f* value, const sead::Vector3f& target, f32 step)
{
    sead::Vector3f way;
    way.setSub(target, *value);
    f32 distance = lengthOf(way);
    if (distance <= step) {
        *value = target;
        return;
    }
    f32 scale = 1.0f / distance;
    way.x *= scale;
    way.y *= scale;
    way.z *= scale;
    value->setMulAdd(step, way, *value);
}

// Along a wall the offset gets to the line that the player looks along sooner than to its end.
static void chaseMerged(sead::Vector3f* offset, const sead::Vector3f& target, f32 rate)
{
    sead::Vector3f last = *offset;
    chaseRate(offset, target, rate, 0.01f, 0.5f);

    sead::Vector3f way;
    way.setSub(*offset, last);
    f32 step = way.normalize();
    if (!(step > 0.0f)) return;

    sead::Vector3f line = target;
    line.y = 0.0f;
    line.normalize();
    s32 lineAngle = angleOf(line);
    f32 cos = dot(line, way);
    if (!(cos > -1.0f && cos < 1.0f)) return;

    f32 sideStep = __builtin_sqrtf(1.0f - cos * cos) * step;
    s32 angle = lineAngle + degToAngle(90.0f) - angleOf(way);
    sead::Vector3f side;
    if ((u32)absAngle(&angle) >= (u32)degToAngle(90.0f)) {
        side.x = -line.z;
        side.y = 0.0f;
        side.z = line.x;
    } else {
        side.x = line.z;
        side.y = 0.0f;
        side.z = -line.x;
    }

    sead::Vector3f oldCross, newCross, sideMove;
    crossProduct(&oldCross, offset, &line);
    sideMove.setMul(side, sideStep * 5.0f);
    offset->setAdd(*offset, sideMove);
    crossProduct(&newCross, offset, &line);
    if (dot(oldCross, newCross) < 0.0f) {       // past the line: back onto it
        sead::Vector3f onLine;
        onLine.setMul(line, dot(*offset, line));
        offset->x = onLine.x;
        offset->z = onLine.z;
    }
}

void PlayerCameraOffset::calc(PlayerCameraInfo* player, sead::Vector3f* at, bool hasNoFocus)
{
    if (mTagSearchNum < 2) {
        TagCameraOffset* tag = sead::DynamicCast<TagCameraOffset>(*sActorMgr->findNextActor(cActorId_TagCameraOffset, sActorMgr->mTable.mActors));
        if (tag == NULL) {
            mTagSearchNum++;
        } else if (tag->mIsActive) {
            mTagOffset = tag->mOffset;
            mRoom = tag->getRoom();
            tag->mIsDead = true;
            mTagSearchNum = 0xFF;
        }
    }

    f32 maxLength = 1.25f;
    if (isMerged(player) || player->mKind != 0) mLooksFar = false;
    bool hadNoFocus = mHadNoFocus;
    mHadNoFocus = false;
    mFollowsAt = false;

    sead::Vector3f areaOffset;
    if (!sCameraMgr->getAreaOffset(&areaOffset, sPlayerMgr->mPlayerPosition)) {
        sead::Vector3f offset;
        offset.setAdd(*getTagOffset(), mAreaOffset);
        if (offset.x == 0.0f && offset.y == 0.0f && offset.z == 0.0f) applyLimit();
    }

    if (isLookingFar(player->mKind) && !mIsJustReleased) {
        s32 angle = sPlayerMgr->getStateAngle();
        if (player->mKind == 5) angle = (*sPlayerMgr->mPlayerAngle + degToAngle(22.5f)) & 0xE0000000;    // one of eight directions
        f32 sin, cos;
        sinCos(&sin, &cos, angle);
        f32 farLength = player->mKind == 5 ? 2.0f : 2.5f;
        mOffset.x = sin * farLength;
        mOffset.z = cos * farLength;
        mLimit = mOffset;
        mRate = sOffsetStartRate;
        mLooksFar = true;
        mIsKind5 = player->mKind == 5;
        mFollowsAt = mPlayerKind != 4 && mPlayerKind != 5;
    } else if (player->mKind == 8 && hasNoFocus) {
        mOffset.x = 0.0f;
        mOffset.z = 0.0f;
        applyLimit();
        mRate = sOffsetStartRate;
        mHadNoFocus = true;
        mFollowsAt = mPlayerKind != 8;
    } else if (mIsJustResumed || (mPlayerKind == 8 ? hadNoFocus : mPlayerKind != 0 && !isLookingFar(mPlayerKind) && player->mKind == 0)) {
        // Goes on from where the camera looks.
        mOffset.setSub(*at, *player->mPosition);
        if (mOffset.y < -0.5f) {
            mOffset.y = -0.5f;
        } else if (mOffset.y > 0.5f) {
            mOffset.y = 0.5f;
        }
        sead::Vector3f offset;
        offset.setAdd(*getTagOffset(), mAreaOffset);
        mOffset.setSub(mOffset, offset);
        if (!isMerged(player)) maxLength = getMaxLength(angleOf(mOffset));
        limitLength(&mOffset, maxLength);
        mFollowsAt = true;
    } else {
        if (isMoving(player)) {
            sead::Vector3f target;
            if (isMerged(player)) {
                makeVector(&target, player->mAngle, player->mSpeed * maxLength);
                target.y = 0.0f;
            } else {
                f32 sin, cos;
                sinCos(&sin, &cos, player->mAngle);
                target.x = sin * 2.0f;
                target.y = 0.0f;
                target.z = cos * 2.5f;
                maxLength = lengthOf(target);
                target.setMul(target, player->mSpeed);
            }
            sead::Vector3f carryOffset = { player->mCarryMove.x * 35.0f, 0.0f, player->mCarryMove.z * 25.0f };
            target.setAdd(target, carryOffset);
            if (!mLooksFar) {
                f32 limit = (player->mSpeed <= 1.0f ? 1.0f : player->mSpeed) * maxLength;
                if (limit * limit < target.x * target.x + target.z * target.z) scaleToLength(&target, limit);
            }

            if (isMerged(player)) {
                chaseMerged(&mOffset, target, mRate);
            } else {
                chaseRate(&mOffset, target, mRate, 0.01f, 0.5f);
            }
            mRate += ((isMerged(player) ? sWallOffsetRate : sOffsetRate) - mRate) * sOffsetRateChange;

            if (!isMerged(player)) maxLength = getMaxLength(angleOf(mOffset));
            if (mLooksFar && mOffset.x * mOffset.x + mOffset.z * mOffset.z <= maxLength * maxLength) mLooksFar = false;
        } else {
            mRate = sOffsetStartRate;
            if (mLooksFar) {
                // The farther the offset still is, the slower the start.
                f32 farLength = mIsKind5 ? 2.0f : 2.5f;
                if (farLength < maxLength) farLength = maxLength;
                f32 offsetLength = __builtin_sqrtf(mOffset.x * mOffset.x + mOffset.z * mOffset.z);
                if (!isMerged(player)) maxLength = getMaxLength(angleOf(mOffset));
                f32 rate = 0.0f;
                if (offsetLength > maxLength) {
                    if (offsetLength >= farLength) {
                        rate = 1.0f;
                    } else if (farLength - maxLength != 0.0f) {
                        rate = (offsetLength - maxLength) / (farLength - maxLength);
                    }
                }
                mRate = sOffsetStartRate + (0.01f - sOffsetStartRate) * rate;
            }
        }
        applyLimit();
    }

    mPlayerKind = player->mKind;
    mIsJustResumed = false;
    mIsJustReleased = false;
    chase(&mAreaOffset, areaOffset, getAreaOffsetSpeed());

    if (mTagFrames < 45) {
        mTagFrames++;
        sead::Vector3f tagOffset;
        tagOffset.setMul(mTagOffset, (cosOf((u32)(mTagFrames * (1.0f / 45) * 0x80000000u)) - 1.0f) * -0.5f);
        mCurrentTagOffset = tagOffset;
    }
}
