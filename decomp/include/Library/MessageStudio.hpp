#pragma once

#include "Types.hpp"

class LMS_Message;
class LMS_Project;

void LMS_CloseMessage(LMS_Message* message); // 0011E674
s32 LMS_GetAttributeNum(LMS_Project* project); // 0011E694
s32 LMS_GetAttributeOffset(LMS_Project* project, s32 index); // 0011E6B0
s32 LMS_GetAttributeType(LMS_Project* project, s32 index); // 0011E6EC
s32 LMS_GetStyleBaseColorIndex(LMS_Project* project, s32 index); // 0011E728
