#pragma once

#include "Types.hpp"

namespace nn { namespace cfg { s32 initializeUser(); } } // 00104368
namespace nn { namespace cfg { void finalizeService(s32 kind, const char* a1, s32 a2); } } // 00104418
namespace nn { namespace cfg { s32 initializeService(u8* kind); } } // 001044B0

extern s32 data_006B4778;
extern bool sIsCfgUserOpen;
extern s32 sCfgUserCount;
