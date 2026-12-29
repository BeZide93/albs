#include "Actor/Enemy/BlockedDirections.hpp"

#include "Actor/ByamlHeader.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

bool BlockedDirections::isBlocked4(s32 direction, s32* blockedNum)
{
    return isBlocked((s8)(direction << 1), blockedNum);
}

bool BlockedDirections::isBlocked(s32 direction, s32* blockedNum)
{
    s32 wrapped;
    s32 i = 0;
    s32 neighbor = direction - 1;
    do {
        s32 v2 = neighbor / 8;
        if (v2 > 0) {
            wrapped = neighbor - (v2 << 3);
        } else {
            if (v2 >= 0) {
                s32 v4 = neighbor;
                if (neighbor >= 0) {
                    wrapped = v4;
                    goto L13;
                }
            }
            wrapped = (v2 + 1) * 8 + neighbor;
        }
    L13:;
        neighbor++;
        BlockedDirection* blockedDirection = &mDirections[safeIndex((s8)wrapped, 8)];
        if (blockedDirection->mIsBlocked) i++;
    } while (direction + 1 > neighbor);
    if (blockedNum) *blockedNum = i;
    return i == 0 ? 0 : 1;
}

s32 BlockedDirections::chooseDirection4(s32 direction, sead::Random* random)
{
    s32 freeDirections[2];
    s32 blockedNums[4];
    s32 emptyDirection[4];
    for (s32 i = 0; i < 4; i++) {
        isBlocked((s8)(i << 1), &blockedNums[i]);
    }
    s32 left = direction - 1;
    s32 v4 = left / 4;
    if (v4 > 0) {
        left = left - (v4 << 2);
    } else if (v4 != 0 || left < 0) {
        left = (v4 + 1) * 4 + left;
    }
    s32 leftDirection = (s8)left;
    s32 right = direction + 1;
    s32 v7 = right / 4;
    s32 v8 = v7;
    s32 v9 = 0;
    if (v8 > v9) {
        right = right - (v7 << 2);
    } else if (v8 == v9) {
        v8 = right;
        v9 = 0;
    }
    s32 leftBlockedNum = blockedNums[leftDirection];
    if (v8 < v9) right = (v7 + 1) * 4 + right;
    s32 j = 0;
    if (leftBlockedNum == 0 || blockedNums[(s8)right] == 0) blockedNums[((u32)direction < 4 ? direction + 2 & 3 : -1)] = 1;
    s32 v10 = j;
    s32 blockedNums3 = blockedNums[1];
    if (blockedNums[0] == 0) {
        j = 1;
        field<u8>(freeDirections, 0x0) = v10;
    }
    if (blockedNums3 == 0) field<u8>(freeDirections, j) = 1;
    s32 blockedNums4 = blockedNums[2];
    if (blockedNums3 == 0) j++;
    if (blockedNums4 == 0) {
        field<u8>(freeDirections, j) = 2;
        j++;
    }
    if (blockedNums[3] == 0) {
        field<u8>(freeDirections, j) = 3;
        j++;
    }
    if (j != 0) {
        u32 v11 = random->getU32(j);
        return field<s8>(freeDirections, v11);
    }
    f32 speed = mSpeed;
    field<u8>(emptyDirection, 0x0) = v10;
    field<f32>(emptyDirection, 0x4) = 0.0f;
    field<f32>(emptyDirection, 0x8) = 0.0f;
    field<f32>(emptyDirection, 0xC) = 0.0f;
    s32 k = 0;
    do {
        BlockedDirection* blockedDirection = &mDirections[k];
        blockedDirection->mIsBlocked = field<u8>(emptyDirection, 0x0);
        k++;
        blockedDirection->mPosition.x = field<f32>(emptyDirection, 0x4);
        blockedDirection->mPosition.y = field<f32>(emptyDirection, 0x8);
        blockedDirection->mPosition.z = field<f32>(emptyDirection, 0xC);
    } while (k < 8);
    mPositionNum = v10;
    mSpeed = speed;
    mFirstPosition = v10;
    return direction;
}

s32 BlockedDirections::chooseDirection(s32 direction, sead::Random* random)
{
    s32 blockedNums[16];
    s32 freeDirections[4];
    s32 wrapped;
    s32 v = (s32)blockedNums;
    for (s32 i = 0; i < 8; i++) {
        s32 neighborsEnd = (s8)i + 1;
        s32 neighbor = (s8)i - 1;
        s32 v4 = v + (i << 2);
        s32 j = 0;
        while (neighbor < neighborsEnd) {
            s32 v5 = neighbor / 8;
            if (v5 > 0) {
                wrapped = neighbor - (v5 << 3);
            } else {
                if (v5 >= 0) {
                    s32 v7 = neighbor;
                    if (neighbor >= 0) {
                        wrapped = v7;
                        goto L19;
                    }
                }
                wrapped = (v5 + 1) * 8 + neighbor;
            }
        L19:;
            neighbor++;
            BlockedDirection* blockedDirection = &mDirections[safeIndex((s8)wrapped, 8)];
            if (blockedDirection->mIsBlocked) j++;
        }
        if (v4 != 0) field<s32>(v4, 0x0) = j;
        if ((i & 1) == 0) field<s32>(v, i * 4) = 1;
    }
    s32 blockedAhead = field<s32>(v, direction * 4);
    s32 chosen = (u32)direction < 8 ? direction + 4 & 7 : -1;
    if (blockedAhead != 1 || field<s32>(v, chosen * 4) != 0) {
        s32 k = 0;
        if (field<s32>(blockedNums, 0x0) == 0) {
            k = 1;
            field<u8>(freeDirections, 0x0) = 0;
        }
        s32 v10 = field<s32>(blockedNums, 0x4);
        s32 v11 = 1;
        s32 m = 3;
        do {
            s32 v12 = field<s32>(v, 0x8);
            v += 8;
            if (v10 == 0) {
                field<u8>(freeDirections, k) = v11;
                k++;
            }
            v10 = field<s32>(v, 0x4);
            if (v12 == 0) {
                field<u8>(freeDirections, k) = v11 + 1;
                k++;
            }
            m--;
            v11 += 2;
        } while (m != 0);
        if (field<s32>(blockedNums, 0x1C) == 0) {
            field<u8>(freeDirections, k) = 7;
            k++;
        }
        if (k == 0) {
            chosen = direction;
        } else {
            u32 v13 = random->getU32(k);
            chosen = field<s8>(freeDirections, v13);
        }
    }
    return chosen;
}

void BlockedDirections::forgetFarDirections(sead::Vector3f* position, f32 radius)
{
    f32 maxDistanceSq;
    s32 i = 0;
    s32 v = i;
    do {
        BlockedDirection* blockedDirection = &mDirections[safeIndex(i, 8)];
        if (blockedDirection->mIsBlocked) {
            sead::Vector3f* blockedPosition = &mDirections[safeIndex(i, 8)].mPosition;
            f32 distanceX = blockedPosition->x - position->x;
            f32 diameter = radius * 2.0f;
            f32 distanceZ = blockedPosition->z - position->z;
            if (diameter == 0.0f) {
                maxDistanceSq = 0.0f;
            } else {
                maxDistanceSq = expTable(logTable(diameter) * 2.0f);
            }
            if (maxDistanceSq < distanceX * distanceX + distanceZ * distanceZ) {
                BlockedDirection* blockedDirection2 = &mDirections[safeIndex(i, 8)];
                blockedDirection2->mIsBlocked = v;
                blockedDirection2->mPosition.x = 0.0f;
                blockedDirection2->mPosition.y = 0.0f;
                blockedDirection2->mPosition.z = 0.0f;
            }
        }
        i++;
    } while (i < 8);
}

void BlockedDirections::initialize(f32 radius, f32 speed)
{
    s32 emptyDirection[5];
    mRadius = radius;
    field<u8>(emptyDirection, 0x0) = 0;
    field<f32>(emptyDirection, 0x4) = 0.0f;
    field<f32>(emptyDirection, 0x8) = 0.0f;
    field<f32>(emptyDirection, 0xC) = 0.0f;
    s32 index = 0;
    do {
        BlockedDirection* blockedDirection = &mDirections[index];
        blockedDirection->mIsBlocked = field<u8>(emptyDirection, 0x0);
        index++;
        blockedDirection->mPosition.x = field<f32>(emptyDirection, 0x4);
        blockedDirection->mPosition.y = field<f32>(emptyDirection, 0x8);
        blockedDirection->mPosition.z = field<f32>(emptyDirection, 0xC);
    } while (index < 8);
    mSpeed = speed;
    mPositionNum = 0;
    mFirstPosition = 0;
}

void BlockedDirections::getLastMove(sead::Vector3f* out)
{
    sead::Vector3f move;
    sead::Vector3f* lastPosition;
    sead::Vector3f* previousPosition;
    f32 x;
    f32 y;
    f32 z;
    s32 positionNum = mPositionNum;
    if (positionNum <= 1) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    if (positionNum == 0) {
        lastPosition = NULL;
    } else {
        s32 positionNumMax = mPositionNumMax;
        s32 lastSlot = positionNum + mFirstPosition - 1;
        if (positionNumMax <= lastSlot) lastSlot -= positionNumMax;
        lastPosition = &mPositions[lastSlot];
    }
    if ((u32)positionNum <= 1) {
        previousPosition = NULL;
    } else {
        s32 positionNumMax2 = mPositionNumMax;
        s32 previousSlot = positionNum + mFirstPosition - 2;
        if (positionNumMax2 <= previousSlot) previousSlot -= positionNumMax2;
        previousPosition = &mPositions[previousSlot];
    }
    move.setSub(*lastPosition, *previousPosition);
    y = move.y;
    z = move.z;
    out->x = move.x;
    out->y = y;
    out->z = z;
}

bool BlockedDirections::update(sead::Vector3f* position, sead::Vector3f* velocity)
{
    sead::Vector3f move;
    BlockedDirection* blockedDirection2;
    BlockedDirection* blockedDirection;
    f32 x;
    sead::Vector3f* lastPosition;
    s32 slot;
    sead::Vector3f* newPosition;
    BlockedDirections* blockedDirections = this;
    if (velocity->x != 0.0f || velocity->z != 0.0f) {
        if (blockedDirections->mPositionNum != 0) {
            blockedDirections->forgetFarDirections(position, blockedDirections->mRadius);
            s32 positionNum = blockedDirections->mPositionNum;
            if (positionNum <= 0) {
                lastPosition = blockedDirections->mPositions;
            } else {
                s32 positionNumMax2 = blockedDirections->mPositionNumMax;
                s32 lastSlot = positionNum + blockedDirections->mFirstPosition - 1;
                if (positionNumMax2 <= lastSlot) lastSlot -= positionNumMax2;
                lastPosition = &blockedDirections->mPositions[lastSlot];
            }
            f32 movedX = lastPosition->x - position->x;
            f32 movedZ = lastPosition->z - position->z;
            move = *velocity;
            s32 positionNum2 = blockedDirections->mPositionNum;
            s32 positionNumMax3 = blockedDirections->mPositionNumMax;
            if (positionNum2 < positionNumMax3) {
                blockedDirections->mPositionNum = positionNum2 + 1;
                slot = positionNum2 + blockedDirections->mFirstPosition;
                if (slot < positionNumMax3) goto L5C;
            } else {
                if (positionNum2 > 0) {
                    positionNum2--;
                    s32 newFirst = blockedDirections->mFirstPosition + 1;
                    blockedDirections->mFirstPosition = newFirst;
                    if (newFirst >= positionNumMax3) blockedDirections->mFirstPosition = 0;
                    blockedDirections->mPositionNum = positionNum2;
                }
                if (positionNum2 >= positionNumMax3) goto L65;
                blockedDirections->mPositionNum = positionNum2 + 1;
                slot = positionNum2 + blockedDirections->mFirstPosition;
                if (slot < positionNumMax3) goto L5C;
            }
            slot -= positionNumMax3;
        L5C:;
            newPosition = &blockedDirections->mPositions[slot];
            newPosition->x = position->x;
            newPosition->y = position->y;
            newPosition->z = position->z;
        L65:;
            f32 speed = blockedDirections->mSpeed;
            if (!(movedX * movedX + movedZ * movedZ > speed * speed * 0.25f)) {
                s32 blockedIndex = (u32)(degToAngle(22.5f) + angleOf(move)) >> 0x1D;
                if ((u32)blockedIndex < 8) {
                    blockedDirection = &blockedDirections->mDirections[blockedIndex];
                    blockedDirections = (BlockedDirections*)&blockedDirections->mDirections[blockedIndex];
                } else {
                    blockedDirection = &blockedDirections->mDirections[0];
                }
                blockedDirection->mIsBlocked = true;
                blockedDirections->mDirections[0].mPosition.x = position->x;
                blockedDirections->mDirections[0].mPosition.y = position->y;
                blockedDirections->mDirections[0].mPosition.z = position->z;
                return true;
            }
            s32 freeIndex = (u32)(degToAngle(22.5f) + angleOf(move)) >> 0x1D;
            if ((u32)freeIndex < 8) {
                blockedDirection2 = &blockedDirections->mDirections[freeIndex];
                blockedDirections = (BlockedDirections*)&blockedDirections->mDirections[freeIndex];
            } else {
                blockedDirection2 = &blockedDirections->mDirections[0];
            }
            blockedDirection2->mIsBlocked = false;
            blockedDirections->mDirections[0].mPosition.x = position->x;
            blockedDirections->mDirections[0].mPosition.y = position->y;
            blockedDirections->mDirections[0].mPosition.z = position->z;
            return false;
        }
        s32 positionNumMax = blockedDirections->mPositionNumMax;
        if (positionNumMax > 0) {
            blockedDirections->mPositionNum = 1;
            s32 firstPosition = blockedDirections->mFirstPosition;
            sead::Vector3f* positions = blockedDirections->mPositions;
            if (positionNumMax <= firstPosition) firstPosition -= positionNumMax;
            sead::Vector3f* startPosition = &positions[firstPosition];
            startPosition->x = position->x;
            startPosition->y = position->y;
            startPosition->z = position->z;
        }
    }
    return false;
}

void SpringAngle::update(s32* target, f32 rate, f32 damping)
{
    s32 angle = mAngle;
    s32 velocity = toInt((f32)(*target - angle) * rate) + mVelocity;
    mVelocity = velocity;
    mAngle = velocity + angle;
    mVelocity = toInt((f32)mVelocity * damping);
}

bool isValidByaml(ByamlHeader* header)
{
    bool isValid;
    if (header->mMagic - 0x4200 == 0x59 && header->mVersion == 1) {
        u32 keyTableOffset = header->mKeyTableOffset;
        u32 keyTableEnd = keyTableOffset;
        if ((s32)keyTableOffset != 0) {
            isValid = isValidByamlStringTable((u32*)((u8*)header + keyTableOffset));
            if (!isValid) return isValid;
            keyTableEnd = field<s32>(header, keyTableOffset + ((u32)field<s32>(header, keyTableOffset) >> 8) * 4 + 0x4);
        }
        u32 stringTableOffset = header->mStringTableOffset;
        u32 stringTableEnd = stringTableOffset;
        if ((s32)stringTableOffset != 0) {
            isValid = isValidByamlStringTable((u32*)((u8*)header + stringTableOffset));
            if (!isValid) return isValid;
            stringTableEnd = field<s32>(header, stringTableOffset + ((u32)field<s32>(header, stringTableOffset) >> 8) * 4 + 0x4);
        }
        u32 rootOffset = header->mRootOffset;
        if ((s32)rootOffset == 0) {
            if ((s32)keyTableOffset != 0 || (s32)stringTableOffset != 0) goto L31;
        } else if (((s32)keyTableOffset != 0 && (((s32)stringTableOffset != 0 && keyTableEnd > stringTableOffset) || keyTableEnd > rootOffset)) || ((s32)stringTableOffset != 0 && (s32)rootOffset != 0 && stringTableEnd > rootOffset)) {
            goto L31;
        }
        return true;
    }
L31:;
    isValid = false;
    return isValid;
}

// The strings must be in ascending order, each with its end.
bool isValidByamlStringTable(u32* table)
{
    s64 q1;
    u32* entries = (u32*)(u8)*table;
    if ((u32)(s32)entries == (u32)0xC2) {
        entries = (u32*)*table;
        s32 stringNum = (s32)entries >> 8;
        if (stringNum > 0) {
            s32 v2 = stringNum & 1;
            s32 v3 = v2 + 1;
            entries = &table[1];
            for (s32 i = 1; i < v3; i++) {
                if (field<u8>(table, entries[i] - 0x1) != 0) return false;
            }
            s32 v4 = v3;
            if (v3 < stringNum + 1) {
                do {
                    if (field<u8>(table, entries[v4] - 0x1) != 0 || field<u8>(table, entries[v4 + 1] - 0x1) != 0) return false;
                    v4 += 2;
                } while (v4 < stringNum + 1);
            }
            if (stringNum <= 0) {
                v2 = 0;
            } else {
                for (s32 j = 0; j < v2; j++) {
                    if (entries[j] >= entries[j + 1]) return false;
                }
            }
            while (v2 < stringNum) {
                u32* offsets = &entries[v2];
                u32 offset = offsets[1];
                if (entries[v2] >= offset || offset >= offsets[2]) return false;
                v2 += 2;
            }
            entries = (u32*)*entries;
            if ((u32)(s32)entries == (u32)((stringNum << 2) + 8)) {
                for (s32 k = 0; stringNum - 1 > k; k++) {
                    q1 = ((s64 (*)(void*, void*))&func_0010FBAC)((u8*)table + table[k + 1], (u8*)table + table[k + 2]);
                    s32 order = (s32)q1;
                    entries = (u32*)(s32)(q1 >> 32);
                    if (order > 0) return false;
                }
                return true;
            }
        }
    }
    return false;
}
