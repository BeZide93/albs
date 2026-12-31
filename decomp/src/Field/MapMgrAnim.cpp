#include "Field/MapMgrAnim.hpp"

#include "Actor/AnimDataMaterials.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapAnim.hpp"
#include "Gfx/H3dAnimType.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MapAnim* MapMgr::addAnim(AnimData* anim)
{
    MapAnim* newAnim;
    if (anim->mAnimation->mType != cH3dAnimType_Material) return NULL;
    s32 i = 0;
    s32 animNum = mAnimNum;
    if (animNum > 0) {
        MapAnim* anims = mAnims;
        for (;;) {
            MapAnim* mapAnim = (u32)animNum > (u32)i ? &anims[i] : anims;
            if (mapAnim->mAnim == anim) break;
            i++;
            if (animNum <= i) goto L1E;
        }
        if ((u32)animNum > (u32)i) anims = &anims[i];
        if (anims) return anims;
    }
L1E:;
    s32 animNumMax = mAnimNumMax;
    if (animNum >= animNumMax) {
        newAnim = NULL;
    } else {
        newAnim = &mAnims[animNum];
        mAnimNum = animNum + 1;
    }
    newAnim->mAnim = anim;
    H3dAnimation* animation = anim->mAnimation;
    newAnim->mEndFrame = animation->mFrameNum;
    s32 isLoop = animation->mFlags & 1;
    if (isLoop != 0) isLoop = 1;
    newAnim->mIsLoop = isLoop;
    newAnim->mPrevFrame = 0.0f;
    newAnim->mFrame = 0.0f;
    newAnim->mSpeed = 1.0f;
    newAnim->mLoopNum = 0;
    return newAnim;
}

void MapMgr::loadCourseFlags()
{
    Course course = sStageMgr->mLocation.mCourse;
    ((CourseInfo*)((u8*)this + (s16)course * (s16)0x5B * 4 + 0x44))->loadFlags(course);
}

void MapMgr::saveCourseFlags()
{
    Course course = sStageMgr->mLocation.mCourse;
    ((CourseInfo*)((u8*)this + (s16)course * (s16)0x5B * 4 + 0x44))->saveFlags(course);
}

// The field is 8 by 8 screens of 32 by 32.
s32 getFieldScreen(f32 x, f32 z)
{
    f32 x2 = (x - -128.0f) * 0.03125f;
    s32 column = toInt(x2);
    f32 x3 = (f32)column;
    f32 x4 = x2;
    if (x3 != x4) {
        x3 = 0.0f;
        x4 = x2;
    }
    if (!(x3 <= x4)) column--;
    f32 rowPos = (z - -128.0f) * 0.03125f;
    s32 row = toInt(rowPos);
    if ((f32)row != rowPos && !(0.0f <= rowPos)) row--;
    return (u8)(column + (row << 3));
}
