#pragma once

#include "Types.hpp"

namespace nn { namespace gxlow { void showLcd(); } } // 00104918
namespace nn { namespace gxlow { void finalizeAll(s32 a0); } } // 00104940
namespace nn { namespace gxlow { void finalize(); } } // 00104944

extern bool sIsGspInitialized;
extern s32 sGxSession;
