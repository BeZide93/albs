#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class CrossBoxParam;
class CrossMessageParam;
struct S_003D213C;
struct S_003D213C_;
class ShadowLinkPacket;
namespace nn { namespace cec { class Message; } }
namespace nn { namespace cec { class MessageId; } }
namespace nn { namespace fnd { class DateTime; } }
namespace nn { namespace fnd { class IAllocator; } }

// What a StreetPass message is made from.
// 0x1c bytes, as far as is known
class CrossMessageParam
{
public:
    s32 mUniqueId; // 0
    void* mBody; // 4
    s32 mBodySize; // 8
    void* mIcon; // C
    s32 mIconSize; // 10
    const char16* mTitle; // 14
    s32 mTitleSize; // 18
};

// What a new StreetPass box is made from.
// 0x1c bytes, as far as is known
class CrossBoxParam
{
public:
    s32 mUniqueId; // 0
    s32 mPrivateId; // 4
    const char* mHmacKey; // 8
    void* mIcon; // C
    s32 mIconSize; // 10
    const char16* mTitle; // 14
    s32 mTitleSize; // 18
};

// 0x4 bytes, as far as is known
struct S_003D213C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D213C
{
    s32 unk0; // 0
};

namespace nn { namespace cec { void initialize(nn::fnd::IAllocator* allocator); } } // 003CE8AC
namespace nn { namespace cec { void getMessageId(nn::cec::MessageId* out, nn::cec::Message* message, nn::cec::MessageId* out2); } } // 003D2288
namespace nn { namespace cec { nn::cec::MessageId* copyMessageId(nn::cec::MessageId* out, nn::cec::MessageId* in); } } // 003D22CC
s32 checkShadowLinkPacket(ShadowLinkPacket* packet, bool checksNames); // 00560A68
namespace nn { namespace fs { bool isNotFound(s32 result); } } // 00676AFC
namespace nn { namespace fs { bool isMediaNotFound(s32 result); } } // 00676B30

extern sead::SafeString sCrossMessageFileName;
extern nn::fnd::DateTime sDateTime2189;
extern s32 data_00714984;
