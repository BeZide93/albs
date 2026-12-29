#pragma once

#include "Sound/TaskParameter.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_006F6E1C_8;
namespace sead { class AudioPlayer; }
namespace sead { class AudioRenderer; }
namespace sead { class AudioResourceLoader; }
namespace sead { class AudioSystemArg; }

// 0x24 bytes
class sead::AudioSystemArg : public sead::TaskParameter
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioSystemArg, sead::TaskParameter);
    AudioSystemArg(); // 00109758
    void addModule(void* module); // 00109730

    sead::AudioRenderer* mRenderer; // 4
    S_C_006F6E1C_8* unk8; // 8
    sead::AudioPlayer* mPlayer; // C
    sead::AudioResourceLoader* mResourceLoader; // 10
    sead::ListImpl mModules; // 14
    s32 mModulesOffset; // 20
};
