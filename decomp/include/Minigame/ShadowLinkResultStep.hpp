#pragma once

#include "Types.hpp"

enum ShadowLinkResultStep : u8
{
    cShadowLinkResultStep_None = 0,
    cShadowLinkResultStep_Camera = 1,
    cShadowLinkResultStep_TimeUp = 2,
    cShadowLinkResultStep_Wait = 3,
    cShadowLinkResultStep_Rupees = 4,
    cShadowLinkResultStep_Medals = 5,
    cShadowLinkResultStep_End = 6,
};
