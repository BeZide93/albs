#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/BinaryBlockHeader.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/ResControl.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/IAllocator.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

nw::lyt::AnimTransformBasic* GameLayout::createAnimTransform()
{
    void* p2;
    nw::os::IAllocator* sLayoutAllocator2 = sLayoutAllocator;
    void* p = sLayoutAllocator2->alloc(0x24, 4);
    if (!p) {
        p2 = p;
    } else {
        new (p) nw::lyt::AnimTransformBasic();
        p2 = p;
        if (p2) mAnimTransforms.insert(&mAnimTransforms.mNode, (nw::ut::internal::LinkListNode*)((u8*)p2 + 0x4));
    }
    return (nw::lyt::AnimTransformBasic*)p2;
}

void GameLayout::build(void* resource, nw::lyt::ResourceAccessor* accessor, nw::lyt::ControlCreator* controlCreator, LayoutTextSearcher* textSearcher)
{
    s32 args[14];
    field<f32>(args, 0x0) = 1.0f;
    field<f32>(args, 0x4) = 1.0f;
    field<f32>(args, 0x8) = 0.0f;
    field<f32>(args, 0xC) = 0.0f;
    field<s32>(args, 0x10) = (s32)controlCreator;
    field<s32>(args, 0x14) = (s32)textSearcher;
    field<s32>(args, 0x18) = 0;
    buildImpl((nw::ut::BinaryFileHeader*)resource, accessor, (nw::lyt::BuildArgSet*)args, NULL);
}
