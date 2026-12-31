#pragma once

#include "Message/GetWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0xf0 bytes, as far as is known
class GetWindowBronze : public GetWindow
{
public:
    GetWindowBronze(s32 kind) : GetWindow(kind) {}
    SEAD_RTTI_OVERRIDE(GetWindowBronze, GetWindow);
};
