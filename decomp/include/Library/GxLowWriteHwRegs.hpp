#pragma once

#include "Types.hpp"

namespace nn { namespace gxlow { s32 cmdWriteHwRegs(s32* session, s32 address, void* data, s32 size); } } // 003E3D2C
namespace nn { namespace gxlow { s32 cmdFlushDataCache(s32* session, s32 process, void* address, s32 size); } } // 003E3D74
