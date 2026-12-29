#include "Actor/Object/TagCrossLavaGenerator.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void TagCrossLavaGenerator::calc()
{
    s32 param[191];
    f32 x;
    s32 index = 0;
    field<s32>(param, 0x2D0) = index;
    field<s32>(param, 0x2D4) = index;
    field<s32>(param, 0x2C8) = (s32)param + 0x2D8;
    field<s32>(param, 0x2CC) = 2;
    s32 lavaIndex = index;
    do {
        s32 lavaId = mLavaIds[lavaIndex];
        if (lavaId != 0) {
            Actor* lava = sActorMgr->mTable.findById(lavaId);
            if (!lava) {
                mLavaIds[lavaIndex] = index;
            } else {
                s32 positionNum = field<s32>(param, 0x2D4);
                if (field<s32>(param, 0x2CC) > positionNum) {
                    field<s32>(param, 0x2D4) = positionNum + 1;
                    s32 v3 = field<s32>(param, 0x2CC);
                    s32 v4 = positionNum + field<s32>(param, 0x2D0);
                    if (v4 >= v3) v4 -= v3;
                    s32 v5 = field<s32>(param, 0x2C8) + v4 * 0xC;
                    field<s32>(v5, 0x0) = bits(lava->mStartPosition.x);
                    field<s32>(v5, 0x4) = bits(lava->mStartPosition.y);
                    field<s32>(v5, 0x8) = bits(lava->mStartPosition.z);
                }
            }
        }
        lavaIndex++;
    } while (lavaIndex != 2);
    PadMgr* sPadMgr2 = sPadMgr;
    field<s32>(param, 0x20) = index;
    field<s32>(param, 0x24) = index;
    field<s32>(param, 0x1C) = index;
    field<s32>(param, 0x48) = index;
    field<s32>(param, 0x4C) = index;
    field<s32>(param, 0x2C0) = index;
    ((ActorParam*)param)->reset();
    field<s32>(param, 0x0) = (s32)ActorProfile::get(cActorId_MojLavaUp);
    field<u16>(param, 0x50) = sMapMgr->getCurrentRoom();
    field<u16>(param, 0x28) = 1;
    field<u16>(param, 0x2A) = 0x258;
    field<u16>(param, 0x2C) = 1;
    do {
        if (mLavaIds[index] == 0) {
            u32 angle = sPadMgr2->mRandom.getU32();
            makeVector((sead::Vector3f*)((s32)param + 0x2F0), angle, sPadMgr2->mRandom.getF32() * 7.0f);
            field<f32>(param, 0x2F4) = -5.0f;
            s32 v13 = field<s32>(param, 0x2D4);
            s32 otherIndex = 0;
            if (v13 != 0) {
                s32 v15 = field<s32>(param, 0x2D0);
                f32 newX = field<f32>(param, 0x2F0);
                f32 newZ = field<f32>(param, 0x2F8);
                do {
                    s32 v16 = field<s32>(param, 0x2CC);
                    s32 v17 = v15 + otherIndex;
                    if (v16 <= v17) v17 -= v16;
                    s32 v18 = field<s32>(param, 0x2C8) + v17 * 0xC;
                    f32 distanceX = newX - field<f32>(v18, 0x0);
                    f32 distanceZ = newZ - field<f32>(v18, 0x8);
                    if (distanceX * distanceX + distanceZ * distanceZ <= 9.0f) goto LA2;
                    otherIndex++;
                } while ((s32)param + 0x2C8 != (s32)param + 0x2C8 || otherIndex != v13);
                if (0 != 0) goto LA2;
            }
            s32 v19 = field<s32>(param, 0x2F8);
            field<s32>(param, 0x4) = field<s32>(param, 0x2F0);
            field<f32>(param, 0x8) = -5.0f;
            field<s32>(param, 0xC) = v19;
            ActorBase* spawned = sActorMgr->spawn((ActorParam*)param, 0);
            if (spawned) {
                mLavaIds[index] = spawned->mId;
                s32 v21 = field<s32>(param, 0x2D4);
                if (field<s32>(param, 0x2CC) > v21) {
                    field<s32>(param, 0x2D4) = v21 + 1;
                    s32 v22 = field<s32>(param, 0x2CC);
                    s32 v23 = v21 + field<s32>(param, 0x2D0);
                    if (v22 <= v23) v23 -= v22;
                    s32 v24 = field<s32>(param, 0x2C8) + v23 * 0xC;
                    field<s32>(v24, 0x0) = field<s32>(param, 0x2F0);
                    field<s32>(v24, 0x4) = field<s32>(param, 0x2F4);
                    field<s32>(v24, 0x8) = field<s32>(param, 0x2F8);
                }
            }
        }
    LA2:;
        index++;
    } while (index != 2);
}

TagCrossLavaGenerator::~TagCrossLavaGenerator()
{

}
