#include "Collision/MaterialTable.hpp"

#include "Actor/Object/MaterialInfo.hpp"
#include "Collision/Material.hpp"
#include "Types.hpp"

extern const char* sMaterialNames[27];

MaterialInfo* getMaterialInfo(s32 material)
{
    return &sMaterialInfos[material];
}

const char* getMaterialName(Material material)
{
    return sMaterialNames[material];
}
