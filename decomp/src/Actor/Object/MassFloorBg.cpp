#include "Actor/Object/MassFloorBg.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapRoomsBlocks.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F0F90[];

MassFloorBg::MassFloorBg(ActorParam* param)
    : ActorBase(param)
{
    s32 owner;
    f32 x;
    f32 y;
    f32 z;
    CollisionBody* body;
    MapRooms* rooms = sMapMgr->mRooms;
    if (rooms) {
        for (s32 i = 0; i < 0x60; i++) {
            s16 blockId = param->mLinks[i * 3];
            if (blockId < 0) break;
            MassBlock* massBlock = findMassBlock(rooms, blockId);
            if (massBlock) {
                void* shapeMemory = operator new(0x88);
                void* shape = shapeMemory;
                if (shape) {
                    field<s32>(shapeMemory, 0x0) = (s32)data_006F0F64;
                    field<f32>(shapeMemory, 0x4) = 0.0f;
                    field<f32>(shapeMemory, 0x8) = 0.0f;
                    field<f32>(shapeMemory, 0xC) = 0.0f;
                    field<f32>(shapeMemory, 0x10) = 0.0f;
                    field<f32>(shapeMemory, 0x14) = 0.0f;
                    field<f32>(shapeMemory, 0x18) = 0.0f;
                    field<f32>(shapeMemory, 0x1C) = 0.0f;
                    field<f32>(shapeMemory, 0x20) = 0.0f;
                    field<f32>(shapeMemory, 0x24) = 0.0f;
                    shape = shapeMemory;
                    field<u16>(shapeMemory, 0x28) = 0;
                    field<s32>(shapeMemory, 0x2C) = 0;
                    field<u8>(shapeMemory, 0x30) = 0;
                    field<f32>(shapeMemory, 0x34) = 3.40282347e38f;
                    field<f32>(shapeMemory, 0x38) = 3.40282347e38f;
                    field<f32>(shapeMemory, 0x3C) = 3.40282347e38f;
                    field<f32>(shapeMemory, 0x40) = -3.40282347e38f;
                    field<f32>(shapeMemory, 0x44) = -3.40282347e38f;
                    field<f32>(shapeMemory, 0x48) = -3.40282347e38f;
                    field<s32>(shapeMemory, 0x4C) = 0;
                    field<s32>(shapeMemory, 0x50) = 0;
                    field<u16>(shapeMemory, 0x54) = 8;
                    field<s32>(shapeMemory, 0x0) = (s32)data_006F0F90;
                }
                field<f32>(shape, 0x4) = massBlock->mPosition.x;
                field<f32>(shape, 0x8) = massBlock->mPosition.y;
                field<s32>(shape, 0xC) = bits(massBlock->mPosition.z);
                y = massBlock->mScale.y;
                z = massBlock->mScale.z;
                field<f32>(shape, 0x58) = massBlock->mScale.x;
                field<f32>(shape, 0x5C) = y;
                field<f32>(shape, 0x60) = z;
                makeRotationXYZ((sead::Matrix33f*)((u8*)shape + 0x64), massBlock->mAngleX, massBlock->mAngleY, massBlock->mAngleZ);
                field<u16>(shape, 0x28) = 0xA1;
                ((CollisionShape*)shape)->update();
                body = new CollisionBody();
                field<s32>(body, 0x18) = (s32)shape;
                owner = mId;
                (body)->setOwner(&owner);
                field<u16>(body, 0x2C) = (u16)param->mRoom;
                sCollisionMgr->addStaticBody(body, 0);
            }
        }
    }
}

MassFloorBg::~MassFloorBg()
{

}
