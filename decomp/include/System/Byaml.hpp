#pragma once

#include "Library/FileIo.hpp"
#include "Types.hpp"

class ByamlArrayIter;
class ByamlData;
class ByamlHashIter;
class ByamlHeader;
class ByamlIter;
class ByamlNode;
class ByamlStringTableIter;
struct S_00560CC8_0;
struct S_00560DF0_0;
struct S_00560E5C_0;
struct S_00560E74;
struct S_00560F64;
struct S_00560FA0;
struct S_00561114;
struct S_00561184;
struct S_0056122C;
struct S_0056122C_;
struct S_0056122C_0;
struct S_0056128C;
namespace nn { namespace fs { class FileInputStream; } }

// 0x8 bytes, as far as is known
class ByamlIter
{
public:
    ByamlIter(); // 003C7A70
    ByamlIter(void* data); // 003C7A20
    s32 getSize(); // 0056128C
    bool tryGetIterByKey(ByamlIter* result, const char* key); // 00560EF8
    bool tryGetIterByIndex(ByamlIter* result, s32 index); // 005610A8
    bool tryGetIntByKey(s32* result, const char* key); // 00560E74
    bool tryGetIntByIndex(s32* result, s32 index); // 00560FA0
    bool tryGetStringByKey(const char**result, const char* key); // 00561114
    bool tryGetStringByIndex(const char**value, s32 index); // 0056122C
    bool tryGetFloatByIndex(f32* value, s32 index); // 00561184
    bool tryGetBoolByKey(bool* value, const char* key); // 00560EB0
    bool tryGetFloatByKey(f32* value, const char* key); // 00560F64
    bool tryGetBoolByIndex(bool* value, s32 index); // 00561060
    bool getByamlDataByKey(ByamlData* out, const char* key); // 00560FDC
    bool getByamlDataByIndex(ByamlData* out, s32 index); // 005611C0

    ByamlHeader* mRoot; // 0
    ByamlNode* mNode; // 4
};

// 0x18 bytes, as far as is known
class nn::fs::FileInputStream
{
public:
    s32 read(void* buffer, s32 size, s32 a3); // 003C7CFC
    s32 getSize(); // 005612B8

    u8 unk0[0x4];
    nn::fs::FileBase mFileBase; // 4
};

// The entries are sorted by the number of their key in the table of keys.
// 0x4 bytes, as far as is known
class ByamlHashIter
{
public:
    bool getDataByKey(ByamlData* out, s32 key); // 00560CC8
    bool getDataByIndex(ByamlData* out, s32 index); // 00560D54

    ByamlNode* mNode; // 0
};

// A node with a list of values: first the types, then the values.
// 0x4 bytes, as far as is known
class ByamlArrayIter
{
public:
    bool getDataByIndex(ByamlData* out, s32 index); // 00560D98

    ByamlNode* mNode; // 0
};

// A table of strings of a byaml file, in alphabetical order.
// 0x4 bytes, as far as is known
class ByamlStringTableIter
{
public:
    s32 findStringIndex(const char* string); // 00560DF0
    const char* getString(s32 index); // 00560E5C

    ByamlNode* mTable; // 0
};

// 0x4 bytes, as far as is known
struct S_00560E74
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00560F64
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00560FA0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00561114
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00561184
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0056122C
{
    S_0056122C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0056122C_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0056128C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00560CC8_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00560DF0_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00560E5C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0056122C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
