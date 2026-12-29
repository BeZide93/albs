#pragma once

#include "Types.hpp"

enum ShadowLinkRegisterState : u8
{
    cShadowLinkRegisterState_Done = 0,
    cShadowLinkRegisterState_Ready = 1,
    cShadowLinkRegisterState_Sending = 2,
    cShadowLinkRegisterState_Failed = 3,
    cShadowLinkRegisterState_Save = 4,
    cShadowLinkRegisterState_Saving = 5,
};
