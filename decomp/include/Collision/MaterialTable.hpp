#pragma once

#include "Collision/Material.hpp"
#include "Types.hpp"

class MaterialInfo;

MaterialInfo* getMaterialInfo(s32 material); // 004B06FC
const char* getMaterialName(Material material); // 004B070C

extern MaterialInfo sMaterialInfos[25];
