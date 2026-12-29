#pragma once

#include "Sound/TaskParameter.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_00727604_8;
namespace sead { class ControllerMgrParameter; }

// 0x4 bytes, as far as is known
struct S_C_00727604_8
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
class sead::ControllerMgrParameter : public sead::TaskParameter
{
public:
    SEAD_RTTI_OVERRIDE(sead::ControllerMgrParameter, sead::TaskParameter);
    s32 mControllerNumMax; // 4
    void* mSetUpDelegate; // 8
};
