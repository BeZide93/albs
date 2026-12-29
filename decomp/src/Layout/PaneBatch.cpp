#include "Layout/PaneBatch.hpp"

#include "Layout/PartsPane.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// False when the pane is hidden in that member.
bool PaneBatch::shiftToMember(sead::Matrix34f* matrix, s32 member, s32 paneIndex)
{
    s32 isVisible;
    nw::lyt::Pane* member2 = mMembers.at(member);
    s32 visible = (u32)field<s32>(member2, 0xB4) > (u32)paneIndex ? paneIndex + field<s32>(member2, 0xBC) : field<s32>(member2, 0xBC);
    if (field<u8>(visible, 0x0) == 0) {
        isVisible = 0;
    } else {
        sead::Vector3f* offsets = mOffsets;
        f32 translateX = matrix->m[0][3];
        if ((u32)mOffsetNum > (u32)member) offsets = &offsets[member];
        matrix->m[0][3] = translateX + offsets->x;
        matrix->m[1][3] += offsets->y;
        isVisible = 1;
        matrix->m[2][3] += offsets->z;
    }
    return isVisible;
}

void PaneBatch::updateOffsets()
{
    sead::Vector3f leaderPosition;
    sead::Vector3f* offset;
    f32 x;
    PartsPane* leader = mLeader;
    mOffsetNum = 0;
    if (leader && mMembers.mPtrNum != 0) {
        leaderPosition.x = leader->mGlobalMtx.m[0][3];
        leaderPosition.y = leader->mGlobalMtx.m[1][3];
        leaderPosition.z = leader->mGlobalMtx.m[2][3];
        for (s32 i = 0; mMembers.mPtrNum > i; i++) {
            s32 offsetNum = mOffsetNum;
            if (mOffsetNumMax <= offsetNum) {
                offset = NULL;
            } else {
                offset = &mOffsets[offsetNum];
                mOffsetNum = offsetNum + 1;
            }
            nw::lyt::Pane* member = mMembers.at(i);
            offset->x = member->mGlobalMtx.m[0][3];
            offset->y = member->mGlobalMtx.m[1][3];
            offset->z = member->mGlobalMtx.m[2][3];
            offset->setSub(*offset, leaderPosition);
        }
    }
}
