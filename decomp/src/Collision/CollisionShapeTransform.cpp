#include "Collision/CollisionShapeTransform.hpp"

#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/DungeonMapIcon.hpp"
#include "Menu/PinSticked.hpp"
#include "Menu/WarpButton.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CollisionShape::setTransform(sead::Vector3f* size, sead::Matrix34f* matrix, sead::Vector3f* position)
{
    sead::Vector3f bottom;
    sead::Vector3f bottomOffset;
    sead::Vector3f top;
    sead::Vector3f bottomOffset2;
    sead::Vector3f topOffset2;
    sead::Vector3f topOffset;
    sead::Vector3f axis;
    sead::Vector3f* target;
    f32 targetZ;
    s32 normalX;
    s32 normalY;
    f32 x;
    f32 topX;
    f32 topY;
    f32 topZ;
    f32 bottomX;
    f32 bottomY;
    f32 bottomZ;
    switch (mType) {
    case cCollisionShapeType_Point:
        target = &mPosition;
        mPosition.x = position->x;
        mPosition.y = position->y;
        targetZ = position->z;
        break;
    case cCollisionShapeType_Plane:
        normalX = bits(matrix->m[0][1]);
        normalY = bits(matrix->m[1][1]);
        field<s32>(this, 0x60) = bits(matrix->m[2][1]);
        field<s32>(this, 0x58) = normalX;
        field<s32>(this, 0x5C) = normalY;
        goto L6F;
    case cCollisionShapeType_Sphere:
        mPosition.x = position->x;
        mPosition.y = position->y;
        mPosition.z = position->z;
        field<f32>(this, 0x58) = size->x * 0.5f;
        goto L6F;
    case cCollisionShapeType_Cylinder:
        mPosition.x = position->x;
        mPosition.y = position->y;
        mPosition.z = position->z;
        copy<3>((u8*)this + 0x58, size);
        goto L6F;
    case cCollisionShapeType_Box:
        mPosition.x = position->x;
        mPosition.y = position->y;
        mPosition.z = position->z;
        copyRotation((sead::Matrix33f*)((u8*)this + 0x64), matrix);
        target = (sead::Vector3f*)((u8*)this + 0x58);
        field<s32>(this, 0x58) = bits(size->x);
        field<s32>(this, 0x5C) = bits(size->y);
        targetZ = size->z;
        break;
    case cCollisionShapeType_Capsule:
        axis.x = matrix->m[0][1];
        axis.y = matrix->m[1][1];
        axis.z = matrix->m[2][1];
        topOffset.setMul(axis, size->y);
        topOffset2 = topOffset;
        top.setAdd(*position, topOffset2);
        topX = top.x;
        topY = top.y;
        topZ = top.z;
        bottomOffset.setMul(axis, size->y);
        bottomOffset2 = bottomOffset;
        bottom.setSub(*position, bottomOffset2);
        bottomX = bottom.x;
        bottomY = bottom.y;
        bottomZ = bottom.z;
        field<f32>(this, 0x58) = topX;
        field<f32>(this, 0x5C) = topY;
        field<f32>(this, 0x60) = topZ;
        field<f32>(this, 0x64) = bottomX;
        field<f32>(this, 0x68) = bottomY;
        field<f32>(this, 0x6C) = bottomZ;
        field<f32>(this, 0x70) = size->x * 0.5f;
        goto L6F;
    case 0: case 2: case 3: case 4: default:
        goto L6F;
    }
    target->z = targetZ;
L6F:;
    update();
}

// From left to right.
s32 compareWarpButtons(WarpButton* button, WarpButton* otherButton)
{
    f32 buttonX = button->mPosition.x;
    f32 otherX = otherButton->mPosition.x;
    return buttonX > otherX ? 1 : (buttonX < otherX ? -1 : 0);
}

s32 comparePins(PinSticked* pin, PinSticked* otherPin)
{
    f32 pinY = pin->mPosition.y;
    f32 otherY = otherPin->mPosition.y;
    if (!(pinY < otherY)) {
        if (!(pinY > otherY)) {
            f32 pinX = pin->mPosition.x;
            f32 otherX = otherPin->mPosition.x;
            if (pinX > otherX) return 1;
            if (!(pinX < otherX)) return 0;
        }
        return -1;
    }
    return 1;
}

s32 compareDungeonMapIcons(DungeonMapIcon* a, DungeonMapIcon* b)
{
    s32 result = a->mKind;
    s32 ownKind = result;
    u8 otherKind = b->mKind;
    if (ownKind == otherKind) result = 0;
    if ((u32)ownKind < otherKind) {
        result = -1;
    } else if ((u32)ownKind > otherKind) {
        result = 1;
    }
    return result;
}
