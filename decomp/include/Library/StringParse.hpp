#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorBase;
struct S_006875B0;
struct S_00687854;

// 0x4 bytes, as far as is known
struct S_006875B0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00687854
{
    s32 unk0; // 0
};

bool parseS32(s32* out, const sead::SafeString& text, s32 base); // 006875AC
bool parseS32Impl(s32* out, const sead::SafeString& text, s32 base); // 006875B0
bool parseU32(u32* out, const sead::SafeString& text, s32 base); // 00687850
bool parseU32Impl(u32* out, const sead::SafeString& text, s32 base); // 00687854
bool parseF32(f32* out, const sead::SafeString& text); // 00687AF0
bool parseF32Impl(f32* out, const sead::SafeString& text); // 00687AF4
Actor* castToActor(ActorBase* actor); // 00687DB0
