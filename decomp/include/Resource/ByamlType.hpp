#pragma once

#include "Types.hpp"

enum ByamlType : u8
{
    cByamlType_String = 160,
    cByamlType_Array = 192,
    cByamlType_Hash = 193,
    cByamlType_StringTable = 194,
    cByamlType_Bool = 208,
    cByamlType_Int = 209,
    cByamlType_Float = 210,
    cByamlType_Null = 255,
};
