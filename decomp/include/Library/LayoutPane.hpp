#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class MatrixContext; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class ResBlock; } }
namespace nw { namespace lyt { class ResPane; } }
namespace nw { namespace ut { class Rect; } }

// One part of a layout; everything on it is a pane or made from one.
// 0xa4 bytes, as far as is known
class nw::lyt::Pane
{
public:
    Pane(nw::lyt::ResPane* block, nw::lyt::BuildArgSet* args); // 00400254
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 getRuntimeTypeInfo(); // 00568B4C v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual void setColorElement(s32 index, u8 value); // 003FFF2C v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void setVtxColorElement(s32 index, u8 value); // 00400018 v20
    virtual u8 getMaterialNum(); // 00568B34 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 00568A60 v28
    virtual nw::lyt::Pane* findPaneByName(const char* name, bool isRecursive); // 003FFEA8 v2C
    virtual nw::lyt::Material* findMaterialByName(const char* name, bool isRecursive); // 003FFF48 v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual void calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty); // 003FF964 v40
    virtual bool accept(nw::lyt::PaneVisitor* visitor); // 003FFE90 v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual nw::lyt::Pane* findPaneByNameRecursive(const char* name); // 00400074 v4C
    virtual nw::lyt::Material* findMaterialByNameRecursive(const char* name); // 004000F0 v50
    void initialize(); // 004001B4
    void appendChild(nw::lyt::Pane* child); // 003FF898
    void insertChild(nw::lyt::Pane* next, nw::lyt::Pane* child); // 003FF8D0
    void removeChild(nw::lyt::Pane* child); // 003FF904
    void setTranslate(sead::Vector3f* translate); // 003FFE6C
    void setUserData(const char* data); // 003FF924
    bool isHit(sead::Vector2f* position); // 004077E4
    void prependChild(nw::lyt::Pane* child); // 003FFE34
    nw::lyt::Material* getMaterial(); // 00568A68
    F2 getVtxPos(); // 00568B68
    nw::ut::Rect getPaneRect(); // 00568AA4

    nw::ut::internal::LinkListNode mLink; // 4
    nw::lyt::Pane* mParent; // C
    nw::ut::internal::LinkListImpl mChildren; // 10
    sead::Vector3f mTranslate; // 1C
    sead::Vector3f mRotate; // 28
    sead::Vector2f mScale; // 34
    sead::Vector2f mSize; // 3C
    u8 mFlags; // 44
    u8 mAlpha; // 45
    u8 mGlobalAlpha; // 46
    u8 mBasePosition; // 47
    sead::Matrix34f mGlobalMtx; // 48
    sead::Matrix34f* mUserMtx; // 78
    nw::lyt::ResBlock* mExtUserData; // 7C
    char mName[25]; // 80
    char mUserData[9]; // 99
    u8 unkA2[0x2];
};
