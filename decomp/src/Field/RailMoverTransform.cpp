#include "Field/RailMoverTransform.hpp"

#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Field/MapRooms.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool RailMover::isAtRest()
{
    s8 state = mStateMachine.mState;
    if (state != 4 && ((state != 7 && state != 8) || (u32)mTimer < (u32)mFrames)) return false;
    return true;
}

// The rotation is in degrees.
void RailMover::calcTransform(sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* position)
{
    f32 y;
    f32 x;
    sead::Vector3f* mode = (sead::Vector3f*)mMode;
    if ((u32)(s32)mode == (u32)0x14) {
        if (scale) {
            scale->x = sead::Vector3f::ones.x;
            scale->y = flt((s32)data_007A9258);
            mode = data_007A925C;
            scale->z = flt((s32)mode);
        }
        if (rotation) {
            mode = rotation;
            mode->setMulAdd(mRate, mRotationStep, mRotation);
        }
        if (position) {
            RailPoint* firstPoint = mFirstPoint;
            position->x = firstPoint->mPosition.x;
            position->y = firstPoint->mPosition.y;
            mode = (sead::Vector3f*)bits(firstPoint->mPosition.z);
            position->z = flt((s32)mode);
        }
    } else {
        RailPoint* segmentEnd = mSegmentEnd;
        if (!segmentEnd) {
            mode = &mSegmentStart->mScale;
            if (mode) {
                if (scale) {
                    scale->x = mode->x;
                    scale->y = mode->y;
                    mode = (sead::Vector3f*)bits(mode->z);
                    scale->z = flt((s32)mode);
                }
                if (rotation) {
                    RailPoint* segmentStart = mSegmentStart;
                    rotation->x = segmentStart->mRotation.x;
                    rotation->y = segmentStart->mRotation.y;
                    mode = (sead::Vector3f*)bits(segmentStart->mRotation.z);
                    rotation->z = flt((s32)mode);
                }
                if (position) {
                    RailPoint* segmentStart2 = mSegmentStart;
                    position->x = segmentStart2->mPosition.x;
                    position->y = segmentStart2->mPosition.y;
                    position->z = segmentStart2->mPosition.z;
                }
            }
        } else {
            if (scale) {
                RailPoint* segmentStart3 = mSegmentStart;
                f32 rate = mRate;
                f32 startScaleX = segmentStart3->mScale.x;
                scale->x = startScaleX + (segmentEnd->mScale.x - startScaleX) * rate;
                y = segmentStart3->mScale.y;
                scale->y = y + (segmentEnd->mScale.y - y) * rate;
                f32 startScaleZ = segmentStart3->mScale.z;
                scale->z = startScaleZ + (segmentEnd->mScale.z - startScaleZ) * rate;
            }
            if (rotation) {
                RailPoint* segmentEnd2 = mSegmentEnd;
                sead::Vector3f* startRotation = &mSegmentStart->mRotation;
                f32 endAngleX = segmentEnd2->mRotation.x;
                f32 startAngleX = startRotation->x;
                f32 startAngleY = startRotation->y;
                f32 startAngleZ = startRotation->z;
                f32 endAngleY = segmentEnd2->mRotation.y;
                f32 endAngleZ = segmentEnd2->mRotation.z;
                if (!mIsReverse) {
                    f32 startY = startAngleY;
                    f32 endY = endAngleY;
                    if (startAngleX > endAngleX) endAngleX += 360.0f;
                    f32 startZ = startAngleZ;
                    f32 endZ = endAngleZ;
                    if (startY > endY) endAngleY += 360.0f;
                    if (startZ > endZ) endAngleZ += 360.0f;
                } else {
                    f32 startY2 = startAngleY;
                    f32 endY2 = endAngleY;
                    if (startAngleX < endAngleX) startAngleX += 360.0f;
                    f32 startZ2 = startAngleZ;
                    f32 endZ2 = endAngleZ;
                    if (startY2 < endY2) startAngleY += 360.0f;
                    if (startZ2 < endZ2) startAngleZ += 360.0f;
                }
                f32 rate2 = mRate;
                rotation->x = startAngleX + (endAngleX - startAngleX) * rate2;
                rotation->y = startAngleY + (endAngleY - startAngleY) * rate2;
                rotation->z = startAngleZ + (endAngleZ - startAngleZ) * rate2;
            }
            mode = (sead::Vector3f*)mMode;
            if ((u32)(s32)mode > (u32)5) {
                if (position) calcRailCurve(position, mSegmentStart, mSegmentEnd, mIsReverse, mRate);
            } else if (position) {
                RailPoint* segmentStart4 = mSegmentStart;
                RailPoint* segmentEnd3 = mSegmentEnd;
                f32 rate3 = mRate;
                f32 startPositionX = segmentStart4->mPosition.x;
                position->x = startPositionX + (segmentEnd3->mPosition.x - startPositionX) * rate3;
                f32 startPositionY = segmentStart4->mPosition.y;
                position->y = startPositionY + (segmentEnd3->mPosition.y - startPositionY) * rate3;
                f32 startPositionZ = segmentStart4->mPosition.z;
                position->z = startPositionZ + (segmentEnd3->mPosition.z - startPositionZ) * rate3;
            }
        }
    }
}

void RailMover::getPosition(sead::Vector3f* out)
{
    f32 x;
    RailPoint* segmentStart = mSegmentStart;
    RailPoint* segmentEnd = mSegmentEnd;
    if (!segmentEnd) {
        if (segmentStart) {
            out->x = segmentStart->mPosition.x;
            out->y = segmentStart->mPosition.y;
            out->z = segmentStart->mPosition.z;
        }
    } else {
        if (mMode > 5) {
            calcRailCurve(out, segmentStart, segmentEnd, mIsReverse, mRate);
            return;
        }
        f32 startX = segmentStart->mPosition.x;
        f32 rate = mRate;
        out->x = startX + (segmentEnd->mPosition.x - startX) * rate;
        f32 startY = segmentStart->mPosition.y;
        out->y = startY + (segmentEnd->mPosition.y - startY) * rate;
        f32 startZ = segmentStart->mPosition.z;
        out->z = startZ + (segmentEnd->mPosition.z - startZ) * rate;
    }
}

// The room whose center is nearest, of those around the position; tells whether it is another one than now.
bool MapRooms::findRoom(s32* room, sead::Vector3f* position)
{
    s32 nearest = -1;
    s32 i = 0;
    s32 roomNum = mRoomNum;
    f32 minDistance = 3.40282347e38f;
    if (roomNum > 0) {
        f32 positionX = position->x;
        do {
            s32 roomOffset = i * 0x143;
            s32 bounds = (s32)((u8*)this + roomOffset * 4 + 0x1840);
            if (field<f32>(bounds, 0x0) <= positionX && positionX <= field<f32>(bounds, 0xC)) {
                f32 positionY = position->y;
                if (positionY >= field<f32>(bounds, 0x4) && positionY <= field<f32>(bounds, 0x10)) {
                    f32 positionZ = position->z;
                    if (positionZ >= field<f32>(bounds, 0x8) && positionZ <= field<f32>(bounds, 0x14)) {
                        s32 roomData = (s32)((u8*)this + roomOffset * 4 + 0x183C);
                        f32 diffX = (field<f32>(roomData, 0x10) - field<f32>(roomData, 0x4)) * 0.5f - (positionX - field<f32>(roomData, 0x3C4));
                        f32 diffZ = (field<f32>(roomData, 0x18) - field<f32>(roomData, 0xC)) * 0.5f - (positionZ - field<f32>(roomData, 0x3CC));
                        f32 distance = diffX * diffX + diffZ * diffZ;
                        if (minDistance > distance) {
                            minDistance = distance;
                            nearest = i;
                        }
                    }
                }
            }
            i++;
        } while (roomNum > i);
    }
    *room = nearest;
    if (nearest < 0) *room = mCurrentRoom;
    return *room != mCurrentRoom ? 1 : 0;
}

RailPoint* MapMgr::getRailPoint(s32 rail, s32 point)
{
    return mRooms->getRailPoint(rail, point);
}

RailPoint* MapRooms::getRailPoint(s32 rail, s32 point)
{
    s32 result;
    if (rail >= 0 && point >= 0 && (u32)mRails.mPtrNum > (u32)rail) {
        void* railData = mRails.mPtrs[rail];
        if (railData) {
            s32 points = field<s32>(railData, 0x28);
            if (points != 0 && (u32)field<s32>(railData, 0x20) > (u32)point) {
                result = field<s32>(points, point * 4);
                return (RailPoint*)result;
            }
        }
    }
    result = 0;
    return (RailPoint*)result;
}
