#include "Actor/Object/AreaNoCalcWallNrm.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/ReactionNames.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_00694324;
extern f32 data_00694328;
extern u8 data_006F7B48[];

void AreaNoCalcWallNrm::init()
{
    if ((u16)mArgs[0] != 1) return;
    void* wallList = operator new(0xC);
    if (wallList) {
        field<s32>(wallList, 0x0) = 0;
        field<s32>(wallList, 0x4) = 0;
        field<s32>(wallList, 0x8) = 0;
    }
    mWallList = (AreaWallList*)wallList;
    void* walls = operator new[](0x3800, NULL, 4);
    if (walls) {
        field<s32>(wallList, 0x8) = (s32)walls;
        field<s32>(wallList, 0x4) = 128;
        field<s32>(wallList, 0x0) = 0;
    }
    collectWalls();
}

void AreaNoCalcWallNrm::onPlayerInside()
{
    sPlayerMgr->setAreaWalls(mWallList);
}

void AreaNoCalcWallNrm::collectWalls()
{
    KclPolygonDelegate delegate;
    mWallList->mNum = 0;
    f32 centerY = (mBox.mMin.y + mBox.mMax.y) * 0.5f;
    f32 centerZ = (mBox.mMin.z + mBox.mMax.z) * 0.5f;
    mCenter.x = (mBox.mMin.x + mBox.mMax.x) * 0.5f;
    mCenter.y = centerY;
    mCenter.z = centerZ;
    f32 radiusX = (mBox.mMax.x - mBox.mMin.x) * 0.5f;
    f32 radiusZ = (mBox.mMax.z - mBox.mMin.z) * 0.5f;
    if (!(radiusX > radiusZ)) radiusX = radiusZ;
    mRadius = radiusX;
    s32 v = data_00694324;
    f32 x5 = data_00694328;
    delegate.mOwner = this;
    delegate.mFunction[0] = v;
    (f32&)delegate.mFunction[1] = x5;
    field<s32>(&delegate, 0x0) = (s32)data_006F7B48;
    f32 radius = mRadius;
    sCollisionMgr->visitPolygons(&mCenter, &delegate, 8, radius, radius, 0xF, false);
}

void AreaNoCalcWallNrm::addWall(KclShape* shape, s32 a2, s32 a3)
{
    s32 b11c[65];
    f32 x;
    TransformedKclShape* transformedKclShape = sead::DynamicCast<TransformedKclShape>(shape);
    TransformedKclShape* transformedKclShape2 = transformedKclShape ? transformedKclShape : transformedKclShape;
    field<s32>(b11c, 0x9C) = 0;
    field<s32>(b11c, 0xA0) = 0;
    field<s32>(b11c, 0xA4) = 0;
    field<f32>(b11c, 0xB4) = 1.0f;
    field<u16>(b11c, 0x100) = 0x1F;
    ((CollisionTriangle*)((s32)b11c + 0x9C))->set(shape->mData, shape->mPrism, transformedKclShape2 ? &transformedKclShape2->mModel : NULL, &shape->mPosition);
    field<u16>(b11c, 0x100) = (0x1F & ~shape->mAttributeOverride) != 0 ? field<s32>(shape, 0x64) : field<s32>(b11c, 0x100);
    f32 radius = mRadius;
    ((sead::Vector3f*)b11c)->setSub(mCenter, *(sead::Vector3f*)((s32)b11c + 0xB8));
    f32 offsetX = field<f32>(b11c, 0x0);
    f32 offsetY = field<f32>(b11c, 0x4);
    f32 offsetZ = field<f32>(b11c, 0x8);
    AreaWall* num = (AreaWall*)(s32)0xFF7FFFFF;
    if (!(offsetX * field<f32>(b11c, 0xD0) + offsetY * field<f32>(b11c, 0xD4) + offsetZ * field<f32>(b11c, 0xD8) > radius) && !(offsetX * field<f32>(b11c, 0xDC) + offsetY * field<f32>(b11c, 0xE0) + offsetZ * field<f32>(b11c, 0xE4) > radius) && !(offsetX * field<f32>(b11c, 0xE8) + offsetY * field<f32>(b11c, 0xEC) + offsetZ * field<f32>(b11c, 0xF0) > field<f32>(b11c, 0xFC) + radius)) {
        f32 normalX = field<f32>(b11c, 0xC4);
        f32 normalY = field<f32>(b11c, 0xC8);
        f32 normalZ = field<f32>(b11c, 0xCC);
        f32 distance = -(offsetX * normalX + offsetY * normalY + offsetZ * normalZ);
        if (!(distance < -radius) && !(distance > radius) && (u32)bits(distance) != (u32)(s32)num) {
            f32 normalUp = normalX * sead::Vector3f::ey.x + normalY * flt((s32)data_007A9240) + normalZ * flt((s32)data_007A9244);
            num = (AreaWall*)bits(normalUp);
            if (0x3F34FDF4 > (s32)num) {
                num = (AreaWall*)bits(normalUp);
                if ((u32)(s32)num < (u32)(s32)(s32)0xBE99999A) {
                    AreaWallList* wallList = mWallList;
                    num = (AreaWall*)wallList->mNum;
                    if ((s32)num < wallList->mNumMax) {
                        memcpy((void*)((s32)b11c + 0x2C), (void*)((s32)b11c + 0x9C), 0x68);
                        field<s32>(b11c, 0x94) = shape->mOwnerId;
                        CollisionBody* checkedBody = getCheckedBody();
                        field<s32>(b11c, 0x98) = checkedBody->mLayer;
                        num = (AreaWall*)wallList->mNum;
                        if ((s32)num < wallList->mNumMax) {
                            AreaWall* walls = wallList->mWalls;
                            wallList->mNum = (s32)((u8*)num + 0x1);
                            num = &walls[(s32)num];
                            num->mTriangle.mKclTriangle.mData = (KclData*)field<s32>(b11c, 0x2C);
                            num->mTriangle.mKclTriangle.mPrism = (KclPrism*)field<s32>(b11c, 0x30);
                            num->mTriangle.mKclTriangle.mPrismIndex = field<s32>(b11c, 0x34);
                            num->mTriangle.mKclTriangle.mPosition.x = field<f32>(b11c, 0x38);
                            num->mTriangle.mKclTriangle.mPosition.y = field<f32>(b11c, 0x3C);
                            num->mTriangle.mKclTriangle.mPosition.z = field<f32>(b11c, 0x40);
                            num->mTriangle.mKclTriangle.mThickness = field<f32>(b11c, 0x44);
                            num->mTriangle.mPosition.x = field<f32>(b11c, 0x48);
                            num->mTriangle.mPosition.y = field<f32>(b11c, 0x4C);
                            num->mTriangle.mPosition.z = field<f32>(b11c, 0x50);
                            num->mTriangle.mNormal.x = field<f32>(b11c, 0x54);
                            num->mTriangle.mNormal.y = field<f32>(b11c, 0x58);
                            num->mTriangle.mNormal.z = field<f32>(b11c, 0x5C);
                            num->mTriangle.mEdgeNormalA.x = field<f32>(b11c, 0x60);
                            num->mTriangle.mEdgeNormalA.y = field<f32>(b11c, 0x64);
                            num->mTriangle.mEdgeNormalA.z = field<f32>(b11c, 0x68);
                            num->mTriangle.mEdgeNormalB.x = field<f32>(b11c, 0x6C);
                            num->mTriangle.mEdgeNormalB.y = field<f32>(b11c, 0x70);
                            num->mTriangle.mEdgeNormalB.z = field<f32>(b11c, 0x74);
                            num->mTriangle.mEdgeNormalC.x = field<f32>(b11c, 0x78);
                            num->mTriangle.mEdgeNormalC.y = field<f32>(b11c, 0x7C);
                            num->mTriangle.mEdgeNormalC.z = field<f32>(b11c, 0x80);
                            num->mTriangle.mThickness = field<f32>(b11c, 0x84);
                            num->mTriangle.mThicknessSq = field<f32>(b11c, 0x88);
                            num->mTriangle.mHeight = field<f32>(b11c, 0x8C);
                            num->mTriangle.mAttribute = field<u16>(b11c, 0x90);
                            num->mOwnerId = field<s32>(b11c, 0x94);
                            num->mLayer = field<s32>(b11c, 0x98);
                        }
                    }
                }
            }
        }
    }
}

AreaNoCalcWallNrm::~AreaNoCalcWallNrm()
{

}

void PlayerMgr::setAreaWalls(AreaWallList* walls)
{
    PlayerMover* mover = mPlayer->mMover;
    mover->mKeepsSideNormals = true;
    mover->mAreaWalls = walls;
}
