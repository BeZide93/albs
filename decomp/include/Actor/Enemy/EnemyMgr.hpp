#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class EnemyShadowLink;
namespace sead { class Heap; }

// What all enemies share: the tilt of the camera, and the attack items that hit every enemy nearby.
// 0x24 bytes, as far as is known
class EnemyMgr : public sead::IDisposer
{
public:
    ~EnemyMgr(); // 004CD4CC
    void reset(); // 004CCFF0
    void update(); // 004CD45C
    static void createInstance(sead::Heap* heap); // 004CD000
    void useDalian(EnemyShadowLink* user); // 004CD094
    void usePotion(EnemyShadowLink* user, s32 power); // 004CD1D8

    u8 unk10[0x10];
    f32 mCameraTilt; // 20
};
