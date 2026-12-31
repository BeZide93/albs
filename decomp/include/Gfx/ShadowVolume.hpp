#pragma once

#include "Collision/TransformedKclShape.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ActorModel;
class CommandWriter;
class ModelData;
class ShaderEntry;
class ShadowMgr;
namespace sead { class OffsetListHead; }

// Volume of a shadow, in one of the lists of ShadowMgr while it is visible.
// 0xac bytes
class ShadowVolume : public sead::IDisposer
{
public:
    ShadowVolume(u8 kind); // 002C3980
    ~ShadowVolume(); // 002C3B08
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void draw(CommandWriter* writer, ShaderEntry* shader, ModelData* model); // 002C3870 v10
    void setVisible(bool isVisible); // 002C34A4
    void setListKind(s8 kind); // 002C352C
    void setModel(ActorModel* model); // 00387FEC
    bool updateIsInView(); // 002C35A4

    sead::ListNode mNode; // 10
    u8 mKind; // 18
    u8 unk19[0x3];
    sead::BoundBox3f mBounds; // 1C
    sead::Matrix34f mWorldMatrix; // 34
    sead::Matrix33f mRotation; // 64
    sead::Vector3f mPosition; // 88
    sead::Vector3f mScale; // 94
    bool mIsScaleChanged; // A0
    bool mIsVisible; // A1
    s8 mListKind; // A2
    bool mIsInView; // A3
    u16 mInViewFrames; // A4
    bool mIsBoundsChanged; // A6
    bool mHasBounds; // A7
    ActorModel* mModel; // A8
};

extern ShadowMgr* sShadowMgr;
inline ShadowVolume::~ShadowVolume()
{
    if (mNode.mNext || mNode.mPrev) {
        s8 listKind = mListKind;
        sead::OffsetListHead* list = &sShadowMgr->mVolumeLists[0];
        if ((u32)listKind < 2) list = &list[listKind];
        ((sead::ListNode*)((u8*)this + list->mOffset))->erase();
        list->mCount--;
    }
}
