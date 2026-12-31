#include "Gfx/H3dAnimElement.hpp"

#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void H3dAnimElement::evaluateTransform(H3dTransform* out, f32 frame)
{
    f32 scaleX;
    f32 x;
    f32 scaleY;
    f32 scaleZ;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 translationX;
    f32 translationY;
    f32 translationZ;
    u32 flags = mFlags;
    if ((s32)(flags & 0x10000) == 0) {
        if ((s32)(flags & 64) != 0) {
            scaleX = flt((s32)mCurves[0]);
        } else {
            scaleX = mCurves[0]->evaluate(frame);
        }
        out->mScale.x = scaleX;
    }
    u32 flags2 = mFlags;
    if ((s32)(flags2 & 0x20000) == 0) {
        if ((s32)(flags2 & 128) != 0) {
            scaleY = flt((s32)mCurves[1]);
        } else {
            scaleY = mCurves[1]->evaluate(frame);
        }
        out->mScale.y = scaleY;
    }
    u32 flags3 = mFlags;
    if ((s32)(flags3 & 0x40000) == 0) {
        if ((s32)(flags3 & 0x100) != 0) {
            scaleZ = flt((s32)mCurves[2]);
        } else {
            scaleZ = mCurves[2]->evaluate(frame);
        }
        out->mScale.z = scaleZ;
    }
    u32 flags4 = mFlags;
    if ((s32)(flags4 & 0x80000) == 0) {
        if ((s32)(flags4 & 0x200) != 0) {
            rotationX = flt((s32)mCurves[3]);
        } else {
            rotationX = mCurves[3]->evaluate(frame);
        }
        out->mRotation.x = rotationX;
    }
    u32 flags5 = mFlags;
    if ((s32)(flags5 & 0x100000) == 0) {
        if ((s32)(flags5 & 0x400) != 0) {
            rotationY = flt((s32)mCurves[4]);
        } else {
            rotationY = mCurves[4]->evaluate(frame);
        }
        out->mRotation.y = rotationY;
    }
    u32 flags6 = mFlags;
    if ((s32)(flags6 & 0x200000) == 0) {
        if ((s32)(flags6 & 0x800) != 0) {
            rotationZ = flt((s32)mCurves[5]);
        } else {
            rotationZ = mCurves[5]->evaluate(frame);
        }
        out->mRotation.z = rotationZ;
    }
    u32 flags7 = mFlags;
    if ((s32)(flags7 & 0x400000) == 0) {
        if ((s32)(flags7 & 0x2000) != 0) {
            translationX = flt((s32)mCurves[6]);
        } else {
            translationX = mCurves[6]->evaluate(frame);
        }
        out->mTranslation.x = translationX;
    }
    u32 flags8 = mFlags;
    if ((s32)(flags8 & 0x800000) == 0) {
        if ((s32)(flags8 & 0x4000) != 0) {
            translationY = flt((s32)mCurves[7]);
        } else {
            translationY = mCurves[7]->evaluate(frame);
        }
        out->mTranslation.y = translationY;
    }
    u32 flags9 = mFlags;
    if ((s32)(flags9 & 0x1000000) == 0) {
        if ((s32)(flags9 & 0x8000) != 0) {
            translationZ = flt((s32)mCurves[8]);
        } else {
            translationZ = mCurves[8]->evaluate(frame);
        }
        out->mTranslation.z = translationZ;
    }
}
