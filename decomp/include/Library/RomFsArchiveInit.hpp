#pragma once

#include "Types.hpp"

namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace os { class CriticalSection; } }

extern u8 data_006EFCEC[];
extern nn::fnd::UnitHeap* sArchiveHeap;
extern nn::os::CriticalSection sArchiveHeapLock;
