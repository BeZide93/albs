#pragma once

#include "Types.hpp"

namespace nn { namespace gxlow { class Command; } }

namespace nn { namespace gxlow { namespace CTR { void requestMemoryFill(s32 start0, s32 end0, s32 value0, u16 control0, s32 start1, s32 end1, s32 value1, u16 control1); } } } // 003E356C
void flushDataCache(void* address, s32 size); // 003E35DC
namespace nn { namespace gxlow { namespace CTR { void flushDataCache(void* address, s32 size); } } } // 003E35E0
namespace nn { namespace gxlow { void requestCommandList(s32 address, s32 size, bool isGasUpdated, bool isCacheFlushed); } } // 003E3610
namespace nn { namespace gxlow { namespace CTR { void requestCommandList(s32 address, s32 size, bool isGasUpdated, bool isCacheFlushed); } } } // 003E3614
namespace nn { namespace gxlow { namespace CTR { void requestTextureCopy(s32 in, s32 out, s32 size, s32 inWidth, s32 inGap, s32 outWidth, s32 outGap, s32 flags); } } } // 003E36E0

extern u8 data_00722A38;
extern nn::gxlow::Command* sEmptyCommand;
