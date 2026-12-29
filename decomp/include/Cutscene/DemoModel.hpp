#pragma once

#include "Cutscene/DemoActorBase.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// A model of a cutscene with its animators; the script says which animations it plays.
// 0x4c bytes, as far as is known
class DemoModel : public DemoActorBase
{
public:
    DemoModel(); // 004C7B7C
    void update(); // 004C7A54
    void updateMaterialAnim(); // 001FF08C
    void updateBaseAnim(); // 001FF174

    sead::Vector3f mPosition; // 34
    s32 mActorIndex; // 40
    s32 mActorNode; // 44
    bool mIsAttached; // 48
    bool mIsMoved; // 49
    u8 unk4A[0x2];
};
