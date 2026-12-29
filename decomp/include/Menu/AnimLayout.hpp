#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class AnimLayoutTrack;
class GameLayout;
class LayoutTextSearcher;
struct S_0045DCB0_144;
struct S_0045DCB0_144_0;
struct S_0045DCB0_148;
struct S_0045DCB0_148_0;
struct S_0045DCB0_14C;
struct S_0045DCB0_14C_0;
struct S_0045DCB0_1C;
struct S_005823E0;
struct S_0066D8D0;
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class Pane; } }

// A layout with the animations that play on it.
// 0x74 bytes, as far as is known
class AnimLayout
{
public:
    AnimLayout(); // 00168434
    bool apply(); // 001670E0
    void advance(); // 001682A8
    void stopAll(); // 001683EC
    void load(const sead::SafeString& name, LayoutTextSearcher* textSearcher); // 001673D0
    AnimLayoutTrack* play(s32 index, f32 frame, f32 rate); // 001672F8
    void stop(s32 index); // 00168260
    void markChanged(); // 001681E4
    void setPaneVisible(nw::lyt::Pane* pane, s32 isVisible); // 00167E04
    nw::lyt::Pane* findPane(const sead::SafeString& name); // 005229AC
    nw::lyt::Pane* createPart(AnimLayout* parent, const sead::SafeString& name); // 00168100
    void createTracks(s32 num); // 0016773C
    void addTrack(s32 index, const sead::SafeString& name, nw::lyt::Group* group); // 00166C20
    void localizePicture(nw::lyt::Pane* picture); // 001677CC

    GameLayout* mLayout; // 0
    AnimLayout* mParent; // 4
    s32 mTrackNum; // 8
    AnimLayoutTrack* mTracks; // C
    u8 unk10[0x4];
    sead::ListImpl mShareGroups; // 14
    s32 mShareGroupsOffset; // 20
    sead::FixedSafeString<64> mName; // 24
    u8 mFlags; // 70
    u8 unk71[0x3];
};

// 0x64 bytes, as far as is known
struct S_0045DCB0_144_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x64 bytes, as far as is known
struct S_0045DCB0_148_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x64 bytes, as far as is known
struct S_0045DCB0_14C_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x8 bytes, as far as is known
struct S_005823E0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_0066D8D0
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x71 bytes, as far as is known
struct S_0045DCB0_1C
{
    u8 unk0[0x70];
    u8 unk70; // 70
};

// 0x4 bytes, as far as is known
struct S_0045DCB0_144
{
    S_0045DCB0_144_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0045DCB0_148
{
    S_0045DCB0_148_0* unk0; // 0
};

// 0x48 bytes, as far as is known
struct S_0045DCB0_14C
{
    S_0045DCB0_14C_0* unk0; // 0
    u8 unk4[0x40];
    u8 unk44; // 44
    u8 unk45[0x3];
};

extern sead::SafeString sFileSelectTName;
extern sead::SafeString sFileNumberPaneName;
extern sead::SafeString sSavePlacePaneName;
extern sead::SafeString sRupeePaneName;
extern sead::SafeString sRupeeLabel;
extern sead::SafeString sAttentionTextPaneName;
extern sead::SafeString sHardModeAttentionPaneName;
extern sead::SafeString sNextAttentionIconPaneName;
extern sead::SafeString sNextAttentionTextPaneName;
extern sead::SafeString sFileNumberLabel;
extern sead::SafeString sFileNumberHardLabel;
