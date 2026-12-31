#include "Input/PadStatus.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/CtrController.hpp"
#include "Input/CtrDevice.hpp"
#include "Library/Applet.hpp"
#include "Library/AppletInquiry.hpp"
#include "Library/Input/GyroscopeLowStatus.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

void func_003D48E4();
extern u8 data_007258EB;
extern u8 data_0079D0A0[];
extern u8 data_0079D0A8[];

s32 func_003CD750()
{
    return data_007258EB;
}

nn::hid::TouchPanel* nn::hid::getTouchPanel()
{
    return (nn::hid::TouchPanel*)data_0079D0A0;
}

bool nn::hid::PadReader::readLatest(nn::hid::PadStatus* out)
{
    s32 readNum;
    s32 index;
    s32 tick[3];
    tick[0] = -1;
    tick[1] = -1;
    index = -1;
    if (func_003D5638() == 0) {
        mStickClamper.limitRanges();
        mPad->mRing->read(out, 1, &readNum, (s32*)tick, &index);
        if (readNum > 0) {
            mStickClamper.clamp(&out->mStickX, &out->mStickY, out->mStickX, out->mStickY);
            if (mIsFirstRead) {
                mLatestHold = out->mHold;
                mIsFirstRead = false;
            }
            s32 hold = out->mHold & ~0x2000;
            out->mHold = hold;
            u32 latestHold = mLatestHold;
            out->mTrigger = (hold ^ latestHold) & ~latestHold;
            out->mRelease = mLatestHold & ~hold;
            if (nn::applet::isInitialized() && !nn::applet::isActive()) out->clear();
            mLatestHold = out->mHold;
            return true;
        }
    }
    return false;
}

bool nn::hid::GyroscopeReader::readLatest(nn::hid::GyroscopeStatus* out)
{
    s32 newStatuses[480]; // 32 of 0x3C bytes
    s32 newNum[4];
    f32 x;
    if (mBufferedNum == 0) {
        read(&mBuffered[0], &mBufferedNum, 32);
    } else {
        field<s32>(newNum, 0x0) = 0;
        __aeabi_vec_ctor_nocookie_nodtor(((nn::hid::GyroscopeStatus*)newStatuses), (void*)&func_003D48E4, 0x3C, 32);
        read(((nn::hid::GyroscopeStatus*)newStatuses), (s32*)newNum, 32);
        s32 addedNum = field<s32>(newNum, 0x0);
        s32 bufferedNum = mBufferedNum;
        if (32 - addedNum <= bufferedNum) bufferedNum = 32 - addedNum;
        mBufferedNum = bufferedNum;
        memcpy(&mBuffered[addedNum], (void*)mBuffered, bufferedNum * 0xF << 2);
        memcpy((void*)mBuffered, ((nn::hid::GyroscopeStatus*)newStatuses), field<s32>(newNum, 0x0) * 0xF << 2);
        mBufferedNum += field<s32>(newNum, 0x0);
    }
    s32 hasStatus = mTick[1] ^ (-1) | mTick[0] ^ (-1);
    if (hasStatus != 0) {
        copy<8>(out, &mStatus);
        f32 y = mStatus.mDirection.mZ.y;
        f32 z = mStatus.mDirection.mX.z;
        f32 x13 = mStatus.mDirection.mY.x;
        f32 y2 = mStatus.mDirection.mY.y;
        f32 z2 = mStatus.mDirection.mY.z;
        f32 x14 = mStatus.mDirection.mZ.x;
        out->mDirection.mZ.z = mStatus.mDirection.mZ.z;
        out->mDirection.mZ.y = y;
        out->mDirection.mX.z = z;
        out->mDirection.mY.x = x13;
        out->mDirection.mY.y = y2;
        out->mDirection.mY.z = z2;
        out->mDirection.mZ.x = x14;
        hasStatus = 1;
    }
    return hasStatus;
}

void nn::hid::GyroscopeReader::updateDirection()
{
    f32 x = mDirectionStep * mStatus.mSpeed.x;
    f32 x2 = mStatus.mDirection.mZ.x;
    f32 x3 = unk84C * x;
    f32 x4 = mStatus.mDirection.mZ.y;
    f32 x5 = mStatus.mDirection.mY.x;
    f32 x6 = mStatus.mDirection.mY.y;
    f32 x7 = mStatus.mDirection.mY.z;
    f32 x8 = mStatus.mDirection.mZ.z;
    f32 x9 = mStatus.mDirection.mX.x;
    f32 x10 = mStatus.mDirection.mX.y;
    f32 x11 = mStatus.mDirection.mX.z;
    f32 x12 = unk850 * ((1.0f + x3 * x3 * 0.0001f) * x);
    mStatus.mDirection.mY.x = mStatus.mDirection.mY.x + x12 * x2;
    mStatus.mDirection.mY.y = mStatus.mDirection.mY.y + x12 * x4;
    mStatus.mDirection.mY.z = mStatus.mDirection.mY.z + x12 * x8;
    mStatus.mDirection.mZ.x = mStatus.mDirection.mZ.x - x12 * x5;
    mStatus.mDirection.mZ.y = mStatus.mDirection.mZ.y - x12 * x6;
    mStatus.mDirection.mZ.z = mStatus.mDirection.mZ.z - x12 * x7;
    f32 x13 = mDirectionStep * mStatus.mSpeed.y;
    f32 x14 = unk84C * x13;
    f32 x15 = unk850 * ((1.0f + x14 * x14 * 0.0001f) * x13);
    mStatus.mDirection.mZ.x = mStatus.mDirection.mZ.x + x15 * x9;
    mStatus.mDirection.mZ.y = mStatus.mDirection.mZ.y + x15 * x10;
    mStatus.mDirection.mZ.z = mStatus.mDirection.mZ.z + x15 * x11;
    mStatus.mDirection.mX.x = mStatus.mDirection.mX.x - x15 * x2;
    mStatus.mDirection.mX.y = mStatus.mDirection.mX.y - x15 * x4;
    mStatus.mDirection.mX.z = mStatus.mDirection.mX.z - x15 * x8;
    f32 x16 = mDirectionStep * mStatus.mSpeed.z;
    f32 x17 = unk84C * x16;
    f32 x18 = unk850 * ((1.0f + x17 * x17 * 0.0001f) * x16);
    mStatus.mDirection.mX.x = mStatus.mDirection.mX.x + x18 * x5;
    mStatus.mDirection.mX.y = mStatus.mDirection.mX.y + x18 * x6;
    mStatus.mDirection.mX.z = mStatus.mDirection.mX.z + x18 * x7;
    mStatus.mDirection.mY.x = mStatus.mDirection.mY.x - x18 * x9;
    mStatus.mDirection.mY.y = mStatus.mDirection.mY.y - x18 * x10;
    mStatus.mDirection.mY.z = mStatus.mDirection.mY.z - x18 * x11;
    nn::hid::normalizeDirection(&mStatus.mDirection, 2.999f);
}

// The longer an axis has been steady, the more its values are averaged and taken for drift.
void nn::hid::GyroscopeReader::updateAxis(f32* outSpeed, s32* outSteadyNum, f32* drift, f32 scale, s32 value, s32* history)
{
    s32 sum = value;
    history[mHistoryIndex] = sum;
    *outSteadyNum = 1;
    f32 scaledRadius = mZeroDriftRadius / scale;
    s32 radius = toInt(scaledRadius < 0.0f ? scaledRadius - 0.5f : scaledRadius + 0.5f);
    s32 v3 = sum;
    if (radius == 0) radius = 1;
    s32 min = sum - radius;
    s32 max = sum + radius;
    *outSpeed = (f32)v3;
    s32 historyIndex = mHistoryIndex;
    s32 i = (u8)(historyIndex - 1);
    s32 last = (u8)(historyIndex - mZeroDriftCount);
    do {
        s32 history2 = history[i];
        if (history2 < min || max < history2) break;
        sum += history2;
        i = (u8)(i - 1);
        (*outSteadyNum)++;
    } while (i != last);
    s32 outSteadyNum2 = *outSteadyNum;
    f32 steadiness = (f32)(outSteadyNum2 - 1) / (f32)(mZeroDriftCount - 1);
    f32 x3 = steadiness * steadiness * (steadiness * steadiness);
    f32 outSpeed2 = *outSpeed;
    f32 x4 = x3 * x3 * (x3 * x3);
    f32 smoothedSpeed = outSpeed2 + ((f32)sum / (f32)outSteadyNum2 - outSpeed2) * (x4 * x4);
    *outSpeed = smoothedSpeed;
    if (mIsZeroDriftEnabled) {
        f32 drift2 = *drift;
        *drift = drift2 + (smoothedSpeed - drift2) * (mZeroDriftPower * (x4 * x4));
    }
    f32 speed = (*outSpeed - *drift) * scale;
    *outSpeed = speed;
    if (mIsZeroPlayEnabled) {
        f32 zeroPlayRadius = mZeroPlayRadius;
        if (!(speed >= -zeroPlayRadius) || !(speed <= zeroPlayRadius)) {
            mZeroPlayEffect = 0.0f;
            return;
        }
        if (0.0f > speed) speed = -speed;
        f32 zeroPlayEffect = mZeroPlayEffect;
        f32 x7 = 1.0f - speed / zeroPlayRadius;
        if (zeroPlayEffect < x7) x7 = zeroPlayEffect;
        mZeroPlayEffect = x7;
        *outSpeed = 0.0f;
    }
}

// Pulls the direction towards where the accelerometer says that down is; gives how much was changed.
f32 nn::hid::GyroscopeReader::reviseDirectionByAcceleration(nn::hid::Direction* direction, sead::Vector3f* acceleration)
{
    f32 y4;
    f32 x39;
    f32 x38;
    f32 y2;
    f32 z2;
    f32 x37;
    f32 z4;
    f32 y3;
    f32 z3;
    f32 x5;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    f32 x = acceleration->x;
    f32 y = acceleration->y;
    f32 z = acceleration->z;
    f32 length = __builtin_sqrtf(x * x + y * y + z * z);
    f32 revision = 0.0f;
    if (length == revision) return revision;
    f32 directionReviseRange = mDirectionReviseRange;
    if (length >= 1.0f) {
        f32 x4 = directionReviseRange + 1.0f;
        if (x4 <= length) return revision;
        x5 = -1.0f / directionReviseRange * (length - x4);
    } else {
        f32 x6 = 1.0f - directionReviseRange;
        if (x6 >= length) return revision;
        x5 = 1.0f / directionReviseRange * (length - x6);
    }
    f32 x7 = 1.0f / length;
    f32 power = mDirectionRevisePower * (x5 * x5);
    f32 worldX = x * x7 * direction->mX.x + y * x7 * direction->mY.x + z * x7 * direction->mZ.x;
    f32 worldY = x * x7 * direction->mX.y + y * x7 * direction->mY.y + z * x7 * direction->mZ.y;
    f32 worldZ = x * x7 * direction->mX.z + y * x7 * direction->mY.z + z * x7 * direction->mZ.z;
    f32 x12 = worldX - worldX * power;
    f32 x13 = worldZ - worldZ * power;
    f32 x14 = worldY + (-1.0f - worldY) * power;
    f32 x15 = x12 * x12 + x14 * x14 + x13 * x13;
    if (x15 != revision) {
        f32 x16 = 1.0f / __builtin_sqrtf(x15);
        targetX = x12 * x16;
        targetY = x14 * x16;
        targetZ = x13 * x16;
    } else {
        targetX = sGyroscopeZeroVector.x;
        targetY = sGyroscopeZeroVector.y;
        targetZ = sGyroscopeZeroVector.z;
    }
    if (targetX != sGyroscopeZeroVector.x || targetY != sGyroscopeZeroVector.y || targetZ != sGyroscopeZeroVector.z) {
        f32 x20 = worldY * targetZ;
        f32 x21 = worldZ * targetY;
        f32 x22 = worldZ * targetX;
        f32 x23 = worldY * targetX;
        f32 x24 = worldX * targetZ;
        f32 x25 = (x20 - x21) * (x20 - x21);
        f32 x26 = worldX * targetY;
        if (__builtin_sqrtf(x25 + (x22 - x24) * (x22 - x24) + (x26 - x23) * (x26 - x23)) != revision) {
            f32 x27 = 1.0f / __builtin_sqrtf(x25 + (x22 - x24) * (x22 - x24) + (x26 - x23) * (x26 - x23));
            f32 x28 = (x20 - x21) * x27;
            f32 x29 = (x22 - x24) * x27;
            f32 x30 = (x26 - x23) * x27;
            f32 x31 = worldZ * x28 - worldX * x30;
            f32 x32 = targetY * x30 - targetZ * x29;
            f32 x33 = worldY * x30 - worldZ * x29;
            f32 x34 = worldX * x29 - worldY * x28;
            f32 x35 = targetZ * x28 - targetX * x30;
            f32 x36 = targetX * x29 - targetY * x28;
            y2 = x29 * x28 + x35 * x33 + x26;
            z2 = x30 * x28 + x36 * x33 + x24;
            x37 = x29 * x28 + x32 * x31 + x23;
            x38 = x30 * x28 + x32 * x34 + x22;
            x39 = x28 * x28 + x32 * x33 + targetX * worldX;
            y3 = x29 * x29 + x35 * x31 + targetY * worldY;
            z3 = x30 * x30 + x36 * x34 + targetZ * worldZ;
            z4 = x30 * x29 + x36 * x31 + x20;
            y4 = x30 * x29 + x35 * x34 + x21;
        } else {
            y4 = sGyroscopeIdentityDirection.mZ.y;
            x39 = sGyroscopeIdentityDirection.mX.x;
            x38 = sGyroscopeIdentityDirection.mZ.x;
            y2 = sGyroscopeIdentityDirection.mX.y;
            z2 = sGyroscopeIdentityDirection.mX.z;
            x37 = sGyroscopeIdentityDirection.mY.x;
            y3 = sGyroscopeIdentityDirection.mY.y;
            z4 = sGyroscopeIdentityDirection.mY.z;
            z3 = sGyroscopeIdentityDirection.mZ.z;
        }
        f32 x40 = direction->mX.x;
        f32 x41 = direction->mY.x;
        f32 x42 = direction->mZ.x;
        f32 y5 = direction->mX.y;
        f32 y6 = direction->mY.y;
        f32 y7 = direction->mZ.y;
        f32 z5 = direction->mX.z;
        f32 z6 = direction->mY.z;
        f32 z7 = direction->mZ.z;
        direction->mX.x = x40 * x39 + y5 * x37 + z5 * x38;
        direction->mX.y = x40 * y2 + y5 * y3 + z5 * y4;
        direction->mX.z = x40 * z2 + y5 * z4 + z5 * z3;
        direction->mY.x = x41 * x39 + y6 * x37 + z6 * x38;
        direction->mY.y = x41 * y2 + y6 * y3 + z6 * y4;
        direction->mY.z = x41 * z2 + y6 * z4 + z6 * z3;
        direction->mZ.x = x42 * x39 + y7 * x37 + z7 * x38;
        direction->mZ.y = x42 * y2 + y7 * y3 + z7 * y4;
        direction->mZ.z = x42 * z2 + y7 * z4 + z7 * z3;
        nn::hid::normalizeDirection(direction, 2.999f);
        revision = __builtin_sqrtf((worldX - targetX) * (worldX - targetX) + (worldY - targetY) * (worldY - targetY) + (worldZ - targetZ) * (worldZ - targetZ));
    }
    return revision;
}

void nn::hid::GyroscopeReader::read(nn::hid::GyroscopeStatus* out, s32* outReadNum, s32 num)
{
    sead::Vector3f acceleration;
    sead::Vector3f vector;
    s32 steadyNumX;
    nn::hid::GyroscopeLowStatus lowStatuses;
    s32 steadyNumY;
    s32 readNum;
    nn::hid::AccelerometerStatus accelerometerStatus;
    f32 x32;
    f32 y4;
    sead::Vector3f* vector3f;
    s32 v3;
    f64 x;
    f32 y;
    f32 z;
    s32 requestedNum = 32;
    readNum = 0;
    if (mIsFirstRead) {
        s32 v2 = ::svc<0x28, 0x0>(v3);
        s32 v4 = (s32&)sGyroscopeStartTick;
        s32 v5 = v3 - data_00722A6C - (((u32)v2 >= (u32)v4) ^ 1);
        s32 v6 = (s32)(((s64)((u64)(u32)(v2 - v4) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
        s32 v7 = (s32)((s64)((u64)(u32)v5 * (u32)(s32)(s32)0xBAD34AEE));
        s32 v8 = v5 * 0 + ((v5 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v5 * (u32)(s32)(s32)0xBAD34AEE)) >> 32));
        s32 v9 = (s32)(join(v7, v8) + (s64)((u64)(u32)3 * (u32)(v2 - v4)));
        s32 v10 = (s32)((join(v7, v8) + (s64)((u64)(u32)3 * (u32)(v2 - v4))) >> 32) + ((s32)((s64)((u64)(u32)v5 * (u32)3)) + ((u32)(v6) < (u32)v6)) + ((u32)(v9 + v6) < (u32)v6);
        s32 v11 = (s32)((s64)((u64)(u32)v10 * (u32)(s32)(s32)0xD7B634DB));
        s32 v12 = (v9 + v6) * 0 + (0 * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)(v9 + v6) * (u32)(s32)(s32)0xD7B634DB)) >> 32));
        s32 v13 = v10 * 0 + ((v10 >> 0x1F) * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)v10 * (u32)(s32)(s32)0xD7B634DB)) >> 32)) + ((u32)(v11 + v12) < (u32)v12);
        s32 v14 = (s32)((s64)((u64)(u32)v10 * (u32)0x431BDE82));
        s32 v15 = (v9 + v6) * 0 + (0 * 0x431BDE82 + (s32)(((s64)((u64)(u32)(v9 + v6) * (u32)0x431BDE82)) >> 32)) + ((u32)(v11 + v12 + (s32)((s64)((u64)(u32)(v9 + v6) * (u32)0x431BDE82))) < (u32)(s32)((s64)((u64)(u32)(v9 + v6) * (u32)0x431BDE82)));
        s32 v16 = v10 * 0 + ((v10 >> 0x1F) * 0x431BDE82 + (s32)(((s64)((u64)(u32)v10 * (u32)0x431BDE82)) >> 32)) + ((v15 >> 0x1F) + (v13 >> 0x1F) + ((u32)(v15 + v13) < (u32)v13)) + ((u32)(v14 + (v15 + v13)) < (u32)(v15 + v13));
        s32 v17 = (u32)(v14 + (v15 + v13)) >> 0x12 | v16 << 0xE;
        s32 v18 = (v16 >> 0x12) + ((u32)(v17 + ((u32)v10 >> 0x1F)) < (u32)((u32)v10 >> 0x1F));
        s32 v19 = (s32)(join(v17 + ((u32)v10 >> 0x1F), v18) / join(0x64, 0)) + 1;
        if (v18 < 0 || v19 <= 0) {
            *outReadNum = 0;
            return;
        }
        if (v19 < 32) requestedNum = v19;
        mIsFirstRead = false;
    }
    ((nn::hid::GyroscopeLowLifoRing*)field<s32>(field<s32>(this, 0x14C0), 0x8))->read(&lowStatuses, requestedNum, &readNum, &mTick[0], &mIndex);
    s32 readNum2 = readNum;
    if (readNum2 > 0) {
        s32 i = readNum2 - 1;
        mZeroPlayEffect = 1.0f;
        mZeroDriftEffect = 1.0f;
        do {
            mPreviousSpeed = mStatus.mSpeed;
            nn::hid::GyroscopeLowStatus* gyroscopeLowStatus = &(&lowStatuses)[i];
            mHistoryIndex = (u8)(mHistoryIndex + 1);
            x = ((f64)gyroscopeLowStatus->mX - (f64)mZeroOffset.x) * mRawScale[0] * (f64)mAxisFactor[0];
            updateAxis(&mStatus.mSpeed.x, &steadyNumX, &mDrift[0], mSpeedScale.x, (s32)(x < 0.0 ? x - 0.5 : x + 0.5), &mHistoryX[0]);
            f64 x6 = ((f64)gyroscopeLowStatus->mY - (f64)mZeroOffset.y) * mRawScale[1] * (f64)mAxisFactor[1];
            updateAxis(&mStatus.mSpeed.y, &steadyNumY, &mDrift[1], mSpeedScale.y, (s32)(x6 < 0.0 ? x6 - 0.5 : x6 + 0.5), &mHistoryY[0]);
            f64 x11 = ((f64)gyroscopeLowStatus->mZ - (f64)mZeroOffset.z) * mRawScale[2] * (f64)mAxisFactor[2];
            vector.x = flt((s32)mHistoryZ);
            updateAxis(&mStatus.mSpeed.z, (s32*)&vector.z, &mDrift[2], mSpeedScale.z, (s32)(x11 < 0.0 ? x11 - 0.5 : x11 + 0.5), (s32*)bits(vector.x));
            if (mIsRotationEnabled && (bits(mRotation.m[0][0]) != 0x3F800000 || mRotation.m[0][1] != 0.0f || mRotation.m[0][2] != 0.0f || mRotation.m[0][3] != 0.0f || mRotation.m[1][0] != 0.0f || bits(mRotation.m[1][1]) != 0x3F800000 || mRotation.m[1][2] != 0.0f || mRotation.m[1][3] != 0.0f || mRotation.m[2][0] != 0.0f || mRotation.m[2][1] != 0.0f || bits(mRotation.m[2][2]) != 0x3F800000 || mRotation.m[2][3] != 0.0f)) nn::math::VEC3Transform(&mStatus.mSpeed, &mRotation, &mStatus.mSpeed);
            mSpeedChange.x = mStatus.mSpeed.x - mPreviousSpeed.x;
            mSpeedChange.y = mStatus.mSpeed.y - mPreviousSpeed.y;
            mSpeedChange.z = mStatus.mSpeed.z - mPreviousSpeed.z;
            s32 steadyNumX2 = steadyNumX;
            s32 steadyNumY2 = steadyNumY;
            if (steadyNumX2 >= steadyNumY2) {
                if (bits(vector.z) > steadyNumY2) vector.z = flt(steadyNumY2);
            } else if (bits(vector.z) > steadyNumX2) {
                vector.z = flt(steadyNumX2);
            }
            f32 zeroDriftEffect = mZeroDriftEffect;
            f32 x20 = (f32)(bits(vector.z) - 1) / (f32)(mZeroDriftCount - 1);
            if (zeroDriftEffect < x20) x20 = zeroDriftEffect;
            mZeroDriftEffect = x20;
            f32 angleStep = mAngleStep;
            mStatus.mAngle.x = mStatus.mAngle.x + angleStep * mStatus.mSpeed.x;
            mStatus.mAngle.y = mStatus.mAngle.y + angleStep * mStatus.mSpeed.y;
            mStatus.mAngle.z = mStatus.mAngle.z + angleStep * mStatus.mSpeed.z;
            updateDirection();
            if (i < num) {
                nn::hid::GyroscopeStatus* gyroscopeStatus = &out[i];
                f32 x25 = mStatus.mDirection.mX.x;
                y = mStatus.mDirection.mX.y;
                copy<6>(gyroscopeStatus, &mStatus);
                gyroscopeStatus->mDirection.mX.x = x25;
                gyroscopeStatus->mDirection.mX.y = y;
                copy<7>(&gyroscopeStatus->mDirection.mX.z, &mStatus.mDirection.mX.z);
            }
            i--;
        } while ((u32)(i + 1) >= 1);
        s32 copiedNum = readNum;
        if (copiedNum > num) copiedNum = num;
        *outReadNum = copiedNum;
        if (!mIsDirectionRevised || !mAccelerometerReader->readLatest(&accelerometerStatus)) {
            mDirectionReviseEffect = 0.0f;
            return;
        }
        mAccelerometerReader->convertToAcceleration(&vector, 1, &accelerometerStatus);
        f32 y2 = vector.y;
        z = vector.z;
        acceleration.x = vector.x;
        acceleration.y = y2;
        acceleration.z = z;
        mDirectionReviseEffect = reviseDirectionByAcceleration(&mStatus.mDirection, &acceleration);
        if (num <= 0) return;
        copy<8>(out, &mStatus);
        f32 z2 = mStatus.mDirection.mX.z;
        f32 x31 = mStatus.mDirection.mY.x;
        f32 y3 = mStatus.mDirection.mY.y;
        f32 z3 = mStatus.mDirection.mY.z;
        x32 = mStatus.mDirection.mZ.x;
        y4 = mStatus.mDirection.mZ.y;
        out->mDirection.mZ.z = mStatus.mDirection.mZ.z;
        out->mDirection.mX.z = z2;
        out->mDirection.mY.x = x31;
        out->mDirection.mY.y = y3;
        out->mDirection.mY.z = z3;
        vector3f = &out->mDirection.mZ;
    } else {
        *outReadNum = 0;
        if (num <= 0) return;
        copy<8>(out, &mStatus);
        f32 z4 = mStatus.mDirection.mY.z;
        f32 x33 = mStatus.mDirection.mZ.x;
        f32 y5 = mStatus.mDirection.mZ.y;
        x32 = mStatus.mDirection.mY.x;
        y4 = mStatus.mDirection.mY.y;
        f32 z5 = mStatus.mDirection.mZ.z;
        out->mDirection.mX.z = mStatus.mDirection.mX.z;
        vector3f = &out->mDirection.mY;
        out->mDirection.mY.z = z4;
        out->mDirection.mZ.x = x33;
        out->mDirection.mZ.y = y5;
        out->mDirection.mZ.z = z5;
    }
    vector3f->x = x32;
    vector3f->y = y4;
}

nn::hid::GyroscopeStatus::GyroscopeStatus()
{

}

nn::hid::Accelerometer* nn::hid::getAccelerometer()
{
    return (nn::hid::Accelerometer*)data_0079D0A8;
}

bool nn::hid::TouchPanelReader::readLatest(nn::hid::TouchPanelStatus* out)
{
    s32 readNum;
    s32 index;
    s32 tick[2];
    field<s32>(tick, 0x0) = -1;
    field<s32>(tick, 0x4) = -1;
    index = -1;
    mTouchPanel->mRing->read(out, 1, &readNum, (s64*)tick, &index);
    bool isAppletInitialized = nn::applet::isInitialized();
    if (isAppletInitialized && !nn::applet::isActive()) {
        out->mX = 0;
        out->mY = 0;
        out->mIsTouched = false;
    }
    return readNum > 0 ? 1 : 0;
}

void nn::hid::AnalogStickClamper::limitRanges()
{
    if (mMinOfCircle < 0x28) mMinOfCircle = 0x28;
    if (mMinOfCross < 0x24) mMinOfCross = 0x24;
    if (mMaxOfCircle > 0x91) mMaxOfCircle = 0x91;
    if (mMaxOfCross > 0x91) mMaxOfCross = 0x91;
    if (mMaxOfMinimum > 0x91) mMaxOfMinimum = 0x91;
}

void nn::hid::AnalogStickClamper::clamp(s16* outX, s16* outY, s32 x, s32 y)
{
    u8 clampMode = mClampMode;
    if (clampMode == 0) {
        nn::hid::clampStickCircle(outX, outY, x, y, mMinOfCircle, mMaxOfCircle);
        return;
    }
    if (clampMode == 1) {
        nn::hid::clampStickCross(outX, outY, x, y, mMinOfCross, mMaxOfCross);
        return;
    }
    if (clampMode == 2) nn::hid::clampStickMinimum(outX, outY, x, y, mMinOfMinimum, mMaxOfMinimum);
}

void nn::hid::AnalogStickClamper::initialize()
{
    mMinOfCircle = 0x28;
    mMinOfCross = 0x24;
    mMinOfMinimum = 0x28;
    mMaxOfCircle = 0x91;
    mMaxOfCross = 0x91;
    mMaxOfMinimum = 0x91;
    mClampMode = 0;
    mThreshold = 0x8D;
    mLengthSpeed = 0.0f;
    mRawLength = 0.0f;
    mRawLengthSpeed = 0.0f;
    mScale = 1.5f;
    mLength = 141.0f;
}

bool nn::hid::AccelerometerReader::readLatest(nn::hid::AccelerometerStatus* out)
{
    s32 readNum;
    s32 index;
    s32 tick[3];
    s32 isRead;
    tick[0] = -1;
    tick[1] = -1;
    index = -1;
    mAccelerometer->mRing->read(out, 1, &readNum, (s32*)tick, &index);
    if (readNum <= 0) {
        isRead = 0;
    } else {
        s32 filteredX = nn::hid::filterAccelerometerAxis(out->mX, mLatest.mX, mPlay, mSensitivity);
        out->mX = filteredX;
        mLatest.mX = filteredX;
        s32 filteredY = nn::hid::filterAccelerometerAxis(out->mY, mLatest.mY, mPlay, mSensitivity);
        out->mY = filteredY;
        mLatest.mY = filteredY;
        s32 filteredZ = nn::hid::filterAccelerometerAxis(out->mZ, mLatest.mZ, mPlay, mSensitivity);
        out->mZ = filteredZ;
        mLatest.mZ = filteredZ;
        transform(out);
        isRead = 1;
    }
    return isRead;
}

// The accelerometer counts 512 for the pull of the Earth.
void nn::hid::AccelerometerReader::convertToAcceleration(sead::Vector3f* out, s32 num, nn::hid::AccelerometerStatus* statuses)
{
    if (num <= 0) return;
    s16* inputY = &statuses->mY;
    s16* inputZ = &statuses->mZ;
    f32* outputY = &out->y;
    f32* outputZ = &out->z;
    do {
        s16 x = statuses->mX;
        statuses = (nn::hid::AccelerometerStatus*)((u8*)statuses + 0x6);
        num--;
        out->x = (f32)x * 0.001953125f;
        s16 p5 = *inputY;
        inputY = &inputY[3];
        out = (sead::Vector3f*)((u8*)out + 0xC);
        *outputY = (f32)p5 * 0.001953125f;
        s16 p22 = *inputZ;
        inputZ = &inputZ[3];
        outputY = &outputY[3];
        *outputZ = (f32)p22 * 0.001953125f;
        outputZ = &outputZ[3];
    } while (num != 0);
}

void nn::hid::AccelerometerReader::resetRotation()
{
    f32 m;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    copy<8>(&mRotation, (void*)&sIdentityMtx34);
    m = sIdentityMtx34.m[2][0];
    f32 m2 = sIdentityMtx34.m[2][1];
    f32 m3 = sIdentityMtx34.m[2][2];
    mRotation.m[2][3] = sIdentityMtx34.m[2][3];
    mRotation.m[2][0] = m;
    mRotation.m[2][1] = m2;
    mRotation.m[2][2] = m3;
}

void nn::hid::AccelerometerReader::read(nn::hid::AccelerometerStatus* out, s32* outReadNum, s32 num)
{
    sead::Vector3f vector;
    f32 x;
    nn::hid::Accelerometer* accelerometer = mAccelerometer;
    vector.x = flt((s32)mTick);
    vector.y = flt((s32)&mIndex);
    accelerometer->mRing->read(out, num, outReadNum, (s32*)bits(vector.x), (s32*)bits(vector.y));
    s32 i = *outReadNum - 1;
    if (i >= 0) {
        do {
            nn::hid::AccelerometerStatus* accelerometerStatus = &out[i];
            s32 filteredX = nn::hid::filterAccelerometerAxis(accelerometerStatus->mX, mLatest.mX, mPlay, mSensitivity);
            accelerometerStatus->mX = filteredX;
            mLatest.mX = filteredX;
            s32 filteredY = nn::hid::filterAccelerometerAxis(accelerometerStatus->mY, mLatest.mY, mPlay, mSensitivity);
            accelerometerStatus->mY = filteredY;
            mLatest.mY = filteredY;
            s32 filteredZ = nn::hid::filterAccelerometerAxis(accelerometerStatus->mZ, mLatest.mZ, mPlay, mSensitivity);
            accelerometerStatus->mZ = filteredZ;
            mLatest.mZ = filteredZ;
            if (mIsOffsetEnabled) {
                accelerometerStatus->mX = (u16)accelerometerStatus->mX - (u16)mOffset.mX;
                accelerometerStatus->mY = (u16)accelerometerStatus->mY - (u16)mOffset.mY;
                accelerometerStatus->mZ = (u16)accelerometerStatus->mZ - (u16)mOffset.mZ;
            }
            if (mIsRotationEnabled && (bits(mRotation.m[0][0]) != 0x3F800000 || mRotation.m[0][1] != 0.0f || mRotation.m[0][2] != 0.0f || mRotation.m[0][3] != 0.0f || mRotation.m[1][0] != 0.0f || bits(mRotation.m[1][1]) != 0x3F800000 || mRotation.m[1][2] != 0.0f || mRotation.m[1][3] != 0.0f || mRotation.m[2][0] != 0.0f || mRotation.m[2][1] != 0.0f || bits(mRotation.m[2][2]) != 0x3F800000 || mRotation.m[2][3] != 0.0f)) {
                x = (f32)accelerometerStatus->mZ;
                f32 x2 = (f32)accelerometerStatus->mY;
                vector.x = (f32)accelerometerStatus->mX;
                vector.y = x2;
                vector.z = x;
                nn::math::VEC3Transform(&vector, &mRotation, &vector);
                accelerometerStatus->mX = toInt(vector.x);
                accelerometerStatus->mY = toInt(vector.y);
                accelerometerStatus->mZ = toInt(vector.z);
            }
            i--;
        } while (i >= 0);
    }
}

void nn::hid::AccelerometerReader::transform(nn::hid::AccelerometerStatus* status)
{
    sead::Vector3f vector;
    if (mIsOffsetEnabled) {
        status->mX = (u16)status->mX - (u16)mOffset.mX;
        status->mY = (u16)status->mY - (u16)mOffset.mY;
        status->mZ = (u16)status->mZ - (u16)mOffset.mZ;
    }
    if (mIsRotationEnabled && (bits(mRotation.m[0][0]) != 0x3F800000 || mRotation.m[0][1] != 0.0f || mRotation.m[0][2] != 0.0f || mRotation.m[0][3] != 0.0f || mRotation.m[1][0] != 0.0f || bits(mRotation.m[1][1]) != 0x3F800000 || mRotation.m[1][2] != 0.0f || mRotation.m[1][3] != 0.0f || mRotation.m[2][0] != 0.0f || mRotation.m[2][1] != 0.0f || bits(mRotation.m[2][2]) != 0x3F800000 || mRotation.m[2][3] != 0.0f)) {
        f32 x = (f32)status->mZ;
        f32 x2 = (f32)status->mY;
        vector.x = (f32)status->mX;
        vector.y = x2;
        vector.z = x;
        nn::math::VEC3Transform(&vector, &mRotation, &vector);
        status->mX = toInt(vector.x);
        status->mY = toInt(vector.y);
        status->mZ = toInt(vector.z);
    }
}

nn::hid::AccelerometerReader::AccelerometerReader(nn::hid::Accelerometer* accelerometer)
{
    nn::hid::AccelerometerStatus status;
    s32 readNum;
    mAccelerometer = accelerometer;
    mPlay = 0;
    mSensitivity = 128;
    mIsOffsetEnabled = false;
    mIsRotationEnabled = false;
    mIndex = -1;
    mTick[0] = -1;
    mTick[1] = -1;
    nn::hid::cmdEnableAccelerometer();
    mLatest.mX = 0;
    mLatest.mY = 0;
    mLatest.mZ = 0;
    mOffset.mX = 0;
    mOffset.mY = 0;
    mOffset.mZ = 0;
    resetRotation();
    mIsOffsetEnabled = false;
    mIsRotationEnabled = false;
    read(&status, &readNum, 1);
}

// Makes the axes one long and stand at right angles to each other, until it is close enough.
void nn::hid::normalizeDirection(nn::hid::Direction* direction, f32 threshold)
{
    f32 x21;
    f32 x23;
    f32 x20;
    do {
        f32 x = direction->mX.x;
        f32 y = direction->mX.y;
        f32 z = direction->mX.z;
        f32 x2 = 1.0f / __builtin_sqrtf(x * x + y * y + z * z);
        direction->mX.x = x * x2;
        direction->mX.y = y * x2;
        direction->mX.z = z * x2;
        f32 x3 = direction->mY.x;
        f32 y2 = direction->mY.y;
        f32 z2 = direction->mY.z;
        f32 x4 = 1.0f / __builtin_sqrtf(x3 * x3 + y2 * y2 + z2 * z2);
        direction->mY.x = x3 * x4;
        direction->mY.y = y2 * x4;
        direction->mY.z = z2 * x4;
        f32 x5 = direction->mZ.x;
        f32 y3 = direction->mZ.y;
        f32 z3 = direction->mZ.z;
        f32 x6 = 1.0f / __builtin_sqrtf(x5 * x5 + y3 * y3 + z3 * z3);
        direction->mZ.x = x5 * x6;
        direction->mZ.y = y3 * x6;
        direction->mZ.z = z3 * x6;
        f32 y4 = direction->mZ.y;
        f32 z4 = direction->mY.z;
        f32 x7 = direction->mZ.x;
        f32 z5 = direction->mZ.z;
        f32 y5 = direction->mY.y;
        f32 x8 = direction->mY.x;
        f32 y6 = direction->mX.y;
        f32 x9 = direction->mX.x;
        f32 x10 = z4 * x7 - x8 * z5;
        f32 x11 = y4 * direction->mX.z - z5 * y6;
        f32 z6 = direction->mX.z;
        f32 x12 = y5 * z5 - z4 * y4;
        f32 x13 = x8 * y4 - y5 * x7;
        f32 y7 = direction->mY.y;
        f32 x14 = z5 * x9 - x7 * z6;
        f32 x15 = direction->mY.x;
        f32 x16 = x7 * y6 - y4 * x9;
        f32 x17 = y6 * z4 - z6 * y7;
        f32 x18 = z6 * direction->mY.x - x9 * z4;
        f32 x19 = x9 * y7 - direction->mX.y * x15;
        x20 = __builtin_sqrtf(x12 * x12 + x10 * x10 + x13 * x13);
        x21 = __builtin_sqrtf(x11 * x11 + x14 * x14 + x16 * x16);
        f32 x22 = 1.0f / x20;
        x23 = __builtin_sqrtf(x17 * x17 + x18 * x18 + x19 * x19);
        direction->mX.x = (x9 + x22 * x12) * 0.5f;
        direction->mX.y = (direction->mX.y + x22 * x10) * 0.5f;
        f32 x24 = 1.0f / x21;
        direction->mX.z = (direction->mX.z + x22 * x13) * 0.5f;
        direction->mY.x = (x15 + x24 * x11) * 0.5f;
        direction->mY.y = (direction->mY.y + x24 * x14) * 0.5f;
        f32 x25 = 1.0f / x23;
        direction->mY.z = (z4 + x24 * x16) * 0.5f;
        direction->mZ.x = (direction->mZ.x + x25 * x17) * 0.5f;
        direction->mZ.y = (y4 + x25 * x18) * 0.5f;
        direction->mZ.z = (direction->mZ.z + x25 * x19) * 0.5f;
    } while (x20 + x21 + x23 < threshold);
}

nn::hid::Pad* nn::hid::getPad()
{
    return (nn::hid::Pad*)&sHidDevices;
}

// A value follows only where it leaves the play around the previous one.
s32 nn::hid::filterAccelerometerAxis(s32 value, s32 previous, s32 play, s32 sensitivity)
{
    s32 filtered = previous;
    s32 difference = value - filtered;
    if (difference >= -play) {
        if (difference > play) return (s16)(filtered + ((difference - play) * sensitivity >> 7));
    } else {
        filtered = (s16)(filtered + ((difference + play) * sensitivity >> 7));
    }
    return filtered;
}

s32 nn::hid::cmdEnableAccelerometer()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x110000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 func_003D5638()
{
    s32 v;
    if (func_003CD750() == 4) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void nn::hid::PadStatus::clear()
{
    mHold = 0;
    mRelease = 0;
    mTrigger = 0;
    mStickX = 0;
    mStickY = 0;
}

nn::hid::PadReader::PadReader(nn::hid::Pad* pad)
{
    mPad = pad;
    mIndex = -1;
    mStickClamper.initialize();
    mIsFirstRead = true;
    mTick[0] = -1;
    mTick[1] = -1;
}

s32 nn::hid::clampStickCross(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max)
{
    s32 clampedX;
    s32 clampedY;
    s32 length;
    if (x >= 0) {
        if (min < x) {
            clampedX = x - min;
            goto LF;
        }
    } else if (-x > min) {
        clampedX = x + min;
        goto LF;
    }
    clampedX = 0;
LF:;
    if (y >= 0) {
        if (min < y) {
            clampedY = y - min;
            goto L1A;
        }
    } else if (-y > min) {
        clampedY = y + min;
        goto L1A;
    }
    clampedY = 0;
L1A:;
    s32 lengthSquared = clampedY * clampedY + clampedX * clampedX;
    if ((max - min) * (max - min) <= lengthSquared) {
        if (lengthSquared << 0xE <= 0) {
            length = 0;
        } else {
            s32 v5 = lengthSquared << 0xE;
            s32 estimate = 1;
            if (lengthSquared << 0xE > 1) {
                do {
                    estimate <<= 1;
                    v5 >>= 1;
                } while (v5 > estimate);
            }
            do {
                length = estimate;
                estimate = (lengthSquared << 0xE) / length + estimate >> 1;
            } while (estimate < length);
        }
        s32 scale = (max - min) * 128;
        clampedX = (s16)(clampedX * scale / length);
        clampedY = (s16)(clampedY * scale / length);
    }
    *outX = clampedX;
    *outY = clampedY;
    return (s16)(max - min);
}

s32 nn::hid::clampStickCircle(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max)
{
    s32 length;
    s32 clampedLength;
    s32 scaledLength;
    s32 lengthSquared = y * y + x * x;
    if (lengthSquared <= min * min) {
        *outY = 0;
        *outX = 0;
        return 0;
    }
    if (lengthSquared << 0xE <= 0) {
        length = 0;
    } else {
        s32 v3 = lengthSquared << 0xE;
        s32 estimate = 1;
        if (lengthSquared << 0xE > 1) {
            do {
                estimate <<= 1;
                v3 >>= 1;
            } while (v3 > estimate);
        }
        do {
            length = estimate;
            estimate = (lengthSquared << 0xE) / estimate + length >> 1;
        } while (estimate < length);
    }
    s32 v5 = length;
    if (max * max <= lengthSquared) {
        clampedLength = max - min;
        scaledLength = clampedLength << 7;
    } else {
        scaledLength = length - (min << 7);
        clampedLength = (length >> 7) - min;
    }
    *outX = x * scaledLength / v5;
    *outY = y * scaledLength / length;
    return (s16)clampedLength;
}

void nn::hid::clampStickMinimum(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max)
{
    f32 lengthSquared = (f32)(y * y + x * x);
    if (lengthSquared != 0.0f) {
        f32 x3 = -36.0f;
        f32 x4 = 36.0f;
        if (y * y >= x * x) {
            if (y >= 0) {
                x3 = x4 * (f32)x / (f32)y;
            } else {
                x4 = x3;
                x3 = x4 * (f32)x / (f32)y;
            }
        } else if (x >= 0) {
            x3 = x4;
            x4 = x3 * (f32)y / (f32)x;
        } else {
            x4 = x3 * (f32)y / (f32)x;
        }
        f32 x5 = x3 * x3 + x4 * x4;
        if (!(x5 < 1600.0f)) x5 = 1600.0f;
        if (!(lengthSquared < x5)) {
            f32 x6 = (f32)max - __builtin_sqrtf(x5);
            f32 x7 = __builtin_sqrtf(lengthSquared) - __builtin_sqrtf(x5);
            f32 x8 = (f32)(max - 0x28);
            if (lengthSquared >= (f32)(max * max)) {
                *outX = toInt((f32)x * x8 / __builtin_sqrtf(lengthSquared));
                *outY = toInt((f32)y * x8 / __builtin_sqrtf(lengthSquared));
                return;
            }
            f32 x9 = x6 * __builtin_sqrtf(lengthSquared);
            *outX = toInt((f32)x * x8 * x7 / x9);
            *outY = toInt((f32)y * x8 * x7 / x9);
            return;
        }
    }
    *outX = 0;
    *outY = 0;
}

// Gives the states that came since the last reading, the newest first, and starts over if the service wrote in the meantime.
void nn::hid::PadLifoRing::read(nn::hid::PadStatus* out, s32 num, s32* outReadNum, s32* tick, s32* index)
{
    s32 latestIndex;
    s32 tickLow;
    s32 tickHigh;
    s32 readNum;
    *outReadNum = 0;
    if (num > 0) {
        if (num > 7) num = 7;
        s32 maxNum = num;
        for (;;) {
            latestIndex = mIndex;
            s32 startIndex = latestIndex;
            tickLow = mTick[0];
            s32 previousTickLow = mPreviousTick[0];
            tickHigh = mTick[1];
            s32 v4 = latestIndex;
            s32 previousTickHigh = mPreviousTick[1];
            if (v4 <= 0) {
                if (v4 != 0) return;
                if ((previousTickHigh ^ tickHigh | previousTickLow ^ tickLow) == 0) {
                    if (tickHigh < 0) return;
                    latestIndex = 7;
                }
            }
            s32 readTickLow = *tick;
            s32 readTickHigh = tick[1];
            if (readTickHigh - tickHigh - (((u32)readTickLow >= (u32)tickLow) ^ 1) < 0) {
                if (previousTickHigh < 0) {
                    readNum = latestIndex + 1;
                } else {
                    readNum = readTickHigh - previousTickHigh - (((u32)readTickLow >= (u32)previousTickLow) ^ 1) < 0 ? maxNum : latestIndex - *index + 8;
                }
            } else {
                readNum = latestIndex - *index;
            }
            s32 i = 0;
            if (readNum > maxNum) readNum = maxNum;
            if (readNum > 0) {
                do {
                    s32 entryIndex = latestIndex - i + 8;
                    nn::hid::PadStatus* padStatus = &out[i];
                    s32* p = &mTick[entryIndex * 4 + (entryIndex + ((u32)(entryIndex >> 0x1F) >> 0x1D) & ~7) * -4];
                    padStatus->mHold = p[10];
                    i++;
                    padStatus->mTrigger = p[11];
                    padStatus->mRelease = p[12];
                    padStatus->mStickX = field<u16>(p, 0x34);
                    padStatus->mStickY = field<u16>(p, 0x36);
                } while (readNum > i);
            }
            s32 tick5 = mTick[0];
            s32 tick6 = mTick[1];
            s32 previousTick2 = mPreviousTick[0];
            s32 previousTick3 = mPreviousTick[1];
            s32 v8 = mIndex;
            if (v8 == startIndex) {
                s32 v9 = tick5 ^ tickLow | tick6 ^ tickHigh;
                if (v9 == 0 && (previousTickHigh ^ previousTick3 | previousTickLow ^ previousTick2) == 0) break;
            }
        }
        *outReadNum = readNum;
        tick[1] = tickHigh;
        *tick = tickLow;
        *index = latestIndex;
    }
}

void func_003E60D4(S_003E60D4* a0)
{
    a0->unk0 = 0;
    a0->unk4 = 0;
    a0->unk8 = 0;
    a0->unkC = 0;
    a0->unkD = 0;
    a0->unk10 = 0;
    a0->unk12 = 0;
    a0->unk14 = 0;
    a0->unk16 = 0;
}

void nn::hid::TouchPanelLifoRing::read(nn::hid::TouchPanelStatus* out, s32 num, s32* outReadNum, s64* tick, s32* index)
{
    *outReadNum = 0;
    if (num <= 0) return;
    if (num > 7) num = 7;

    // The system writes the ring at any time: what was read counts only if the ring is the same afterward.
    const volatile nn::hid::TouchPanelLifoRing* ring = this;
    s32 startIndex;
    s32 latestIndex;
    s32 readNum;
    s64 newTick;
    s64 previousTick;
    do {
        startIndex = ring->mIndex;
        newTick = ring->mTick;
        previousTick = ring->mPreviousTick;
        if (startIndex < 0) return;
        latestIndex = startIndex;
        if (startIndex == 0 && newTick == previousTick) {
            if (newTick < 0) return;
            latestIndex = 7;
        }

        if (*tick >= newTick) {
            readNum = latestIndex - *index;
        } else if (previousTick < 0) {
            readNum = latestIndex + 1;
        } else if (*tick < previousTick) {
            readNum = num;
        } else {
            readNum = latestIndex - *index + 8;
        }
        if (readNum > num) readNum = num;

        for (s32 i = 0; i < readNum; i++) {
            const volatile nn::hid::TouchPanelStatus& status = ring->mStatuses[(latestIndex - i + 8) % 8];
            out[i].mX = status.mX;
            out[i].mY = status.mY;
            out[i].mIsTouched = status.mIsTouched;
        }
    } while (ring->mIndex != startIndex || ring->mTick != newTick || ring->mPreviousTick != previousTick);

    *outReadNum = readNum;
    *tick = newTick;
    *index = latestIndex;
}

void nn::hid::GyroscopeLowLifoRing::read(nn::hid::GyroscopeLowStatus* out, s32 num, s32* outReadNum, s32* tick, s32* index)
{
    s32 latestIndex;
    s32 tickLow;
    s32 tickHigh;
    s32 readNum;
    *outReadNum = 0;
    if (num > 0) {
        if (num > 0x1F) num = 0x1F;
        s32 maxNum = num;
        for (;;) {
            s32 startIndex = mIndex;
            latestIndex = startIndex;
            tickLow = mTick[0];
            tickHigh = mTick[1];
            s32 previousTickLow = mPreviousTick[0];
            s32 previousTickHigh = mPreviousTick[1];
            if (startIndex <= 0) {
                if (startIndex != 0) return;
                if ((tickLow ^ previousTickLow | tickHigh ^ previousTickHigh) == 0) {
                    if (tickHigh < 0) return;
                    latestIndex = 0x1F;
                }
            }
            s32 readTickLow = *tick;
            s32 readTickHigh = tick[1];
            if (readTickHigh - tickHigh - (((u32)readTickLow >= (u32)tickLow) ^ 1) < 0) {
                if (previousTickHigh < 0) {
                    readNum = latestIndex + 1;
                } else {
                    readNum = readTickHigh - previousTickHigh - (((u32)readTickLow >= (u32)previousTickLow) ^ 1) < 0 ? maxNum : latestIndex - *index + 32;
                }
            } else {
                readNum = latestIndex - *index;
            }
            s32 i = 0;
            if (readNum > maxNum) readNum = maxNum;
            if (readNum > 0) {
                do {
                    s32 entryIndex = latestIndex - i + 32;
                    s32 v9 = entryIndex - (entryIndex + ((u32)(entryIndex >> 0x1F) >> 0x1B) & ~0x1F);
                    nn::hid::GyroscopeLowStatus* gyroscopeLowStatus = &out[i];
                    s32 v10 = (s32)((u8*)this + v9 * 6);
                    i++;
                    gyroscopeLowStatus->mX = field<u16>(v10, 0x20);
                    gyroscopeLowStatus->mY = field<u16>(v10, 0x22);
                    gyroscopeLowStatus->mZ = field<u16>(v10, 0x24);
                } while (readNum > i);
            }
            s32 tick4 = mTick[0];
            s32 tick5 = mTick[1];
            s32 previousTick = mPreviousTick[0];
            s32 previousTick2 = mPreviousTick[1];
            s32 v11 = mIndex;
            if (v11 == startIndex) {
                s32 v12 = tick4 ^ tickLow | tick5 ^ tickHigh;
                if (v12 == 0 && (previousTick ^ previousTickLow | previousTick2 ^ previousTickHigh) == 0) break;
            }
        }
        *outReadNum = readNum;
        *tick = tickLow;
        tick[1] = tickHigh;
        *index = latestIndex;
    }
}

void nn::hid::AccelerometerLifoRing::read(nn::hid::AccelerometerStatus* out, s32 num, s32* outReadNum, s32* tick, s32* index)
{
    s32 latestIndex;
    s32 tickLow;
    s32 tickHigh;
    s32 readNum;
    *outReadNum = 0;
    if (num > 0) {
        if (num > 7) num = 7;
        s32 maxNum = num;
        for (;;) {
            s32 startIndex = mIndex;
            latestIndex = startIndex;
            tickLow = mTick[0];
            tickHigh = mTick[1];
            s32 previousTickLow = mPreviousTick[0];
            s32 previousTickHigh = mPreviousTick[1];
            if (startIndex <= 0) {
                if (startIndex != 0) return;
                if ((tickLow ^ previousTickLow | tickHigh ^ previousTickHigh) == 0) {
                    if (tickHigh < 0) return;
                    latestIndex = 7;
                }
            }
            s32 readTickLow = *tick;
            s32 readTickHigh = tick[1];
            if (readTickHigh - tickHigh - (((u32)readTickLow >= (u32)tickLow) ^ 1) < 0) {
                if (previousTickHigh < 0) {
                    readNum = latestIndex + 1;
                } else {
                    readNum = readTickHigh - previousTickHigh - (((u32)readTickLow >= (u32)previousTickLow) ^ 1) < 0 ? maxNum : latestIndex - *index + 8;
                }
            } else {
                readNum = latestIndex - *index;
            }
            s32 i = 0;
            if (readNum > maxNum) readNum = maxNum;
            if (readNum > 0) {
                do {
                    s32 entryIndex = latestIndex - i + 8;
                    s32 v9 = entryIndex - (entryIndex + ((u32)(entryIndex >> 0x1F) >> 0x1D) & ~7);
                    nn::hid::AccelerometerStatus* accelerometerStatus = &out[i];
                    s32 v10 = (s32)((u8*)this + v9 * 6);
                    i++;
                    accelerometerStatus->mX = field<u16>(v10, 0x20);
                    accelerometerStatus->mY = field<u16>(v10, 0x22);
                    accelerometerStatus->mZ = field<u16>(v10, 0x24);
                } while (readNum > i);
            }
            s32 tick4 = mTick[0];
            s32 tick5 = mTick[1];
            s32 previousTick = mPreviousTick[0];
            s32 previousTick2 = mPreviousTick[1];
            s32 v11 = mIndex;
            if (v11 == startIndex) {
                s32 v12 = tick4 ^ tickLow | tick5 ^ tickHigh;
                if (v12 == 0 && (previousTick ^ previousTickLow | previousTick2 ^ previousTickHigh) == 0) break;
            }
        }
        *outReadNum = readNum;
        *tick = tickLow;
        tick[1] = tickHigh;
        *index = latestIndex;
    }
}

void sead::CtrDevice::calc()
{
    s32 newReadFlags;
    bool isPadRead = mPadReader->readLatest(&mPadStatus);
    u32 readFlags = mReadFlags;
    mReadFlags = isPadRead ? (s32)(readFlags | 1) : (s32)(readFlags & ~1);
    bool isTouchPanelRead = mTouchPanelReader->readLatest(&mTouchPanelStatus);
    u32 readFlags2 = mReadFlags;
    mReadFlags = isTouchPanelRead ? (s32)(readFlags2 | 2) : (s32)(readFlags2 & ~2);
    nn::hid::AccelerometerReader* accelerometerReader = mAccelerometerReader;
    if (!accelerometerReader || !accelerometerReader->readLatest(&mAccelerometerStatus)) {
        mReadFlags &= ~4;
    } else {
        mReadFlags |= 4;
        mAccelerometerReader->convertToAcceleration(&mAcceleration, 1, &mAccelerometerStatus);
    }
    nn::hid::GyroscopeReader* gyroscopeReader = mGyroscopeReader;
    if (gyroscopeReader && gyroscopeReader->readLatest(&mGyroscopeStatus)) {
        newReadFlags = mReadFlags | 8;
    } else {
        newReadFlags = mReadFlags & ~8;
    }
    mReadFlags = newReadFlags;
}

sead::CtrDevice::CtrDevice(sead::ControllerMgr* mgr)
    : mId(2), mMgr(mgr), mPadReader(NULL), mTouchPanelReader(NULL), mAccelerometerReader(NULL), mGyroscopeReader(NULL), mReadFlags(0)
{
    nn::hid::initialize();
    mPadReader = new (mPadReaderBuffer) nn::hid::PadReader(nn::hid::getPad());
    mTouchPanelReader = new (mTouchPanelReaderBuffer) nn::hid::TouchPanelReader(nn::hid::getTouchPanel());
    mAccelerometerReader = new (mAccelerometerReaderBuffer) nn::hid::AccelerometerReader(nn::hid::getAccelerometer());
}
