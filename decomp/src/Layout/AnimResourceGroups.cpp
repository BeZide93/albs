#include "Layout/AnimResourceGroups.hpp"

#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/Material.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void H3dMesh::findVisibleRuns(VisibleRuns* runs, PartBounds* bounds, PartCuller* culler)
{
    CullingIterator iterator;
    H3dModel* model = mModel;
    s32 meshOffset = (s32)((u8*)this + -(s32)model->mMeshes);
    s32 quotient = (s32)((join(0, meshOffset) + (s64)(s32)(s32)0x92492493 * meshOffset) >> 32);
    H3dMeshCulling* culling = &model->mCullings[(quotient >> 5) + (quotient >> 0x1F) * -1];
    u32 indexBuffer = culling->mRuns->mIndexBuffer;
    iterator.mNode = 0;
    iterator.mRun = 0;
    iterator.mRunNum = 0;
    iterator.mIndexShift = indexBuffer >> 0x1F;
    runs->mNum = 0;
    while (culling->findNext(&iterator, bounds, culler)) {
        u8 run = iterator.mRun;
        H3dIndexRun* meshRuns = culling->mRuns;
        H3dIndexRun* lastRun = &meshRuns[run + iterator.mRunNum - 1];
        u32 firstBuffer = meshRuns[run].mIndexBuffer;
        u32 lastBuffer = lastRun->mIndexBuffer;
        u8 indexShift = iterator.mIndexShift;
        s32 count = lastRun->mCount;
        runs->mRuns[runs->mNum].mIndexBuffer = firstBuffer;
        runs->mRuns[runs->mNum].mCount = count + lsr(lastBuffer - firstBuffer, indexShift);
        runs->mNum++;
    }
}

u16 nw::lyt::AnimResource::getGroupNum()
{
    nw::lyt::ResAnimationTag* tag = mTag;
    if (tag) tag = (nw::lyt::ResAnimationTag*)tag->mGroupNum;
    return (s32)tag;
}

void* nw::lyt::AnimResource::getGroups()
{
    nw::lyt::ResAnimationTag* tag = mTag;
    if (tag) tag = (nw::lyt::ResAnimationTag*)((u8*)tag + tag->mGroupsOffset);
    return tag;
}

u16 nw::lyt::AnimResource::getShareInfoNum()
{
    nw::lyt::ResAnimationShare* share = mShare;
    if (share) share = (nw::lyt::ResAnimationShare*)share->mInfoNum;
    return (s32)share;
}

void* nw::lyt::AnimResource::getShareInfos()
{
    nw::lyt::ResAnimationShare* share = mShare;
    if (share) share = (nw::lyt::ResAnimationShare*)((u8*)share + share->mInfosOffset);
    return share;
}
