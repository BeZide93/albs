#pragma once

#include "Library/LayoutResourceAccessor.hpp"
#include "Resource/DirectResourceFactory.hpp"
#include "Types.hpp"

class LayoutResourceFactory;
struct S_006892D0;
struct S_006892D0_28;
namespace sead { class Heap; }
namespace sead { class Resource; }

// 0x80 bytes, as far as is known
struct S_006892D0_28
{
    u8 unk0; // 0
    u8 unk1[0x7e];
    u8 unk7F; // 7F
};

// 0x96e4 bytes, as far as is known
struct S_006892D0
{
    s32 unk0; // 0
    u8 unk4[0x20];
    s32 unk24; // 24
    S_006892D0_28* unk28; // 28
    s32 unk2C; // 2C
    S_006892D0_28 unk30; // 30
    u8 unkB0; // B0
    u8 unkB1; // B1
    u8 unkB2[0x2];
    nw::lyt::ArcResourceAccessor unkB4; // B4
    s32 unk130; // 130
    s32 unk134; // 134
    s32 unk138; // 138
    s32 unk13C; // 13C
    s32 unk140; // 140
    s32 unk144; // 144
    u8 unk148[0x9598];
    s32 unk96E0; // 96E0
};

// Makes the resources for layout archives.
// 0x4c bytes, as far as is known
class LayoutResourceFactory : public sead::DirectResourceFactory
{
public:
    ~LayoutResourceFactory(); // 006893E8
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 006892D0 v1C

};
