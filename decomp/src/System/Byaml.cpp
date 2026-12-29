#include "System/Byaml.hpp"

#include "Actor/ByamlHeader.hpp"
#include "Actor/ByamlNode.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "Resource/ByamlType.hpp"
#include "Scene/ByamlData.hpp"
#include "Types.hpp"

bool ByamlHashIter::getDataByKey(ByamlData* out, s32 key)
{
    s32 middle;
    ByamlNode* node = mNode;
    if (node) {
        s32 high = (u32)field<s32>(node, 0x0) >> 8;
        if (high > 0) {
            s32 low = 0;
            for (;;) {
                middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
                s32 difference = key - (field<s32>(node, middle * 8 + 0x4) & 0xFFFFFF);
                if (difference > 0) {
                    low = middle + 1;
                } else {
                    if (difference >= 0) break;
                    high = middle;
                    if (difference == 0) break;
                }
                if (high <= low) return false;
            }
            ByamlNode* entry = &node[middle * 2 + 1];
            if (&node[middle * 2 + 1]) {
                out->mType = (ByamlType)((u32)field<s32>(entry, 0x0) >> 0x18);
                out->mValue = field<s32>(entry, 0x4);
                return true;
            }
        }
    }
    return false;
}

bool ByamlHashIter::getDataByIndex(ByamlData* out, s32 index)
{
    ByamlNode* node = mNode;
    if (!node || (s32)((u32)field<s32>(node, 0x0) >> 8) <= 0) return false;
    out->mType = (ByamlType)((u32)field<s32>(node, index * 8 + 0x4) >> 0x18);
    out->mValue = field<s32>(node, index * 8 + 0x8);
    return true;
}

bool ByamlArrayIter::getDataByIndex(ByamlData* out, s32 index)
{
    if (index >= 0) {
        ByamlNode* node = mNode;
        if (index < (s32)((u32)field<s32>(node, 0x0) >> 8)) {
            out->mType = (ByamlType)field<u8>(node, index + 0x4);
            ByamlNode* node2 = mNode;
            out->mValue = field<s32>(node2, ((s32)((u32)field<s32>(node2, 0x0) >> 8) + 3 & ~3) + index * 4 + 0x4);
            return true;
        }
    }
    return false;
}

s32 ByamlStringTableIter::findStringIndex(const char* string)
{
    s32 middle;
    s64 q1;
    s32 low = 0;
    const char* searched = string;
    ByamlNode* table = mTable;
    s32 high = (u32)field<s32>(table, 0x0) >> 8;
    if (high > 0) {
        for (;;) {
            middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
            q1 = ((s64 (*)(void*, void*))&func_0010FBAC)((void*)searched, (u8*)mTable + field<s32>(table, middle * 4 + 0x4));
            s32 difference = (s32)q1;
            string = (const char*)(s32)(q1 >> 32);
            if (difference > 0) {
                low = middle + 1;
            } else {
                if (difference >= 0) break;
                high = middle;
                if (difference == 0) break;
            }
            if (high <= low) return -1;
        }
        return middle;
    }
    return -1;
}

const char* ByamlStringTableIter::getString(s32 index)
{
    ByamlNode* table = mTable;
    return (const char*)((u8*)table + field<s32>(table, index * 4 + 0x4));
}

bool ByamlIter::tryGetIntByKey(s32* result, const char* key)
{
    ByamlData data;
    bool isFound = getByamlDataByKey(&data, key);
    if (isFound) {
        if (data.mType == cByamlType_Int) {
            *result = data.mValue;
            isFound = true;
        } else {
            isFound = false;
        }
    }
    return isFound;
}

bool ByamlIter::tryGetBoolByKey(bool* value, const char* key)
{
    ByamlData data;
    bool isFound = getByamlDataByKey(&data, key);
    if (isFound) {
        if (data.mType != cByamlType_Bool) {
            isFound = false;
        } else {
            s32 isTrue = data.mValue;
            if (isTrue != 0) isTrue = 1;
            *value = isTrue;
            isFound = true;
        }
    }
    return isFound;
}

bool ByamlIter::tryGetIterByKey(ByamlIter* result, const char* key)
{
    ByamlData data;
    s32 root;
    s32 node;
    if (getByamlDataByKey(&data, key)) {
        ByamlType type = data.mType;
        if (type == cByamlType_Array || type == cByamlType_Hash) {
            root = (s32)mRoot;
            node = data.mValue + root;
            goto L12;
        }
        if (type == cByamlType_Null) {
            root = (s32)mRoot;
            node = 0;
            goto L12;
        }
    }
    root = 0;
    node = root;
L12:;
    result->mRoot = (ByamlHeader*)root;
    result->mNode = (ByamlNode*)node;
    if (root != 0) root = 1;
    return root;
}

bool ByamlIter::tryGetFloatByKey(f32* value, const char* key)
{
    ByamlData data;
    bool isFound = getByamlDataByKey(&data, key);
    if (isFound) {
        if (data.mType == cByamlType_Float) {
            *value = flt(data.mValue);
            isFound = true;
        } else {
            isFound = false;
        }
    }
    return isFound;
}

bool ByamlIter::tryGetIntByIndex(s32* result, s32 index)
{
    ByamlData data;
    bool isFound = getByamlDataByIndex(&data, index);
    if (isFound) {
        if (data.mType == cByamlType_Int) {
            *result = data.mValue;
            isFound = true;
        } else {
            isFound = false;
        }
    }
    return isFound;
}

bool ByamlIter::getByamlDataByKey(ByamlData* out, const char* key)
{
    ByamlHashIter hash;
    ByamlStringTableIter keyTable;
    ByamlNode* node = mNode;
    if (node && node->mType == cByamlType_Hash) {
        ByamlHeader* root = mRoot;
        keyTable.mTable = (ByamlNode*)((u8*)root + root->mKeyTableOffset);
        s32 keyIndex = keyTable.findStringIndex(key);
        if (keyIndex >= 0) {
            hash.mNode = mNode;
            return hash.getDataByKey(out, keyIndex);
        }
    }
    return false;
}

bool ByamlIter::tryGetBoolByIndex(bool* value, s32 index)
{
    ByamlData data;
    bool isFound = getByamlDataByIndex(&data, index);
    if (isFound) {
        if (data.mType != cByamlType_Bool) {
            isFound = false;
        } else {
            s32 isTrue = data.mValue;
            if (isTrue != 0) isTrue = 1;
            *value = isTrue;
            isFound = true;
        }
    }
    return isFound;
}

bool ByamlIter::tryGetIterByIndex(ByamlIter* result, s32 index)
{
    ByamlData data;
    s32 root;
    s32 node;
    if (getByamlDataByIndex(&data, index)) {
        ByamlType type = data.mType;
        if (type == cByamlType_Array || type == cByamlType_Hash) {
            root = (s32)mRoot;
            node = data.mValue + root;
            goto L12;
        }
        if (type == cByamlType_Null) {
            root = (s32)mRoot;
            node = 0;
            goto L12;
        }
    }
    root = 0;
    node = root;
L12:;
    result->mRoot = (ByamlHeader*)root;
    result->mNode = (ByamlNode*)node;
    if (root != 0) root = 1;
    return root;
}

bool ByamlIter::tryGetStringByKey(const char**result, const char* key)
{
    ByamlData data;
    ByamlStringTableIter stringTable;
    bool isFound = getByamlDataByKey(&data, key);
    if (isFound) {
        ByamlType type = data.mType;
        if (type != cByamlType_Null && type == cByamlType_String) {
            ByamlHeader* root = mRoot;
            stringTable.mTable = (ByamlNode*)((u8*)root + root->mStringTableOffset);
            *result = stringTable.getString(data.mValue);
            return true;
        }
        isFound = false;
    }
    return isFound;
}

bool ByamlIter::tryGetFloatByIndex(f32* value, s32 index)
{
    ByamlData data;
    bool isFound = getByamlDataByIndex(&data, index);
    if (isFound) {
        if (data.mType == cByamlType_Float) {
            *value = flt(data.mValue);
            isFound = true;
        } else {
            isFound = false;
        }
    }
    return isFound;
}

bool ByamlIter::getByamlDataByIndex(ByamlData* out, s32 index)
{
    ByamlHashIter hash;
    ByamlArrayIter array;
    ByamlNode* node = mNode;
    if (node) {
        ByamlType type = node->mType;
        if (type == cByamlType_Array) {
            array.mNode = node;
            return array.getDataByIndex(out, index);
        }
        if (type == cByamlType_Hash) {
            hash.mNode = node;
            return hash.getDataByIndex(out, index);
        }
    }
    return false;
}

bool ByamlIter::tryGetStringByIndex(const char**value, s32 index)
{
    ByamlData data;
    ByamlStringTableIter stringTable;
    bool isFound = getByamlDataByIndex(&data, index);
    if (isFound) {
        if (data.mType != cByamlType_String) {
            isFound = false;
        } else {
            ByamlHeader* root = mRoot;
            stringTable.mTable = (ByamlNode*)((u8*)root + root->mStringTableOffset);
            *value = stringTable.getString(data.mValue);
            isFound = true;
        }
    }
    return isFound;
}

s32 ByamlIter::getSize()
{
    s32 size;
    ByamlNode* node = mNode;
    if (node) {
        ByamlType type = node->mType;
        if (type == cByamlType_Array || type == cByamlType_Hash) {
            size = (u32)field<s32>(node, 0x0) >> 8;
            return size;
        }
    }
    size = 0;
    return size;
}

s32 nn::fs::FileInputStream::getSize()
{
    s32 size[3];
    s32 result = mFileBase.tryGetSize((s32*)size);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x5612D4);
    return field<s32>(size, 0x0);
}
