#include "Library/LayoutLayoutParts.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/Bounding.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/PartsBuildDataSet.hpp"
#include "Layout/ResControl.hpp"
#include "Layout/TextBox.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/Layout/ResWindow.hpp"
#include "Library/LayoutLayout.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutParts.hpp"
#include "Library/LayoutPicture.hpp"
#include "Library/LayoutWindow.hpp"
#include "Library/LinkListErase.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/ResPicture.hpp"
#include "Library/Util/IAllocator.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F0044[];

// The kind is the block's name in the file: pan1, pic1, txt1, wnd1, bnd1 or prt1.
nw::lyt::Pane* nw::lyt::Layout::buildPane(s32 kind, nw::lyt::ResBlock* block, nw::lyt::ResBlock* overrideBlock, nw::lyt::BuildArgSet* args)
{
    void* p;
    nw::os::IAllocator* sLayoutAllocator2 = sLayoutAllocator;
    if (kind == 0x316E6170) {
        p = sLayoutAllocator2->alloc(0xA4, 4);
        if (p) {
            new (p) nw::lyt::Pane((nw::lyt::ResPane*)block, args);
            return (nw::lyt::Pane*)p;
        }
    } else {
        if (kind >= 0x316E6170) {
            if (kind + (s32)(s32)0xCE8B9E90 == 0x1100) {
                p = sLayoutAllocator2->alloc(0xB0, 4);
                if (!p) return (nw::lyt::Pane*)p;
                new (p) nw::lyt::Parts((nw::lyt::ResPane*)block, (nw::lyt::ResPane*)overrideBlock, args);
                return (nw::lyt::Pane*)p;
            }
            if (kind + (s32)(s32)0xCE8B8990 == 0x204) {
                p = sLayoutAllocator2->alloc(0x104, 4);
                if (!p) return (nw::lyt::Pane*)p;
                new (p) nw::lyt::TextBox((nw::lyt::ResTextBox*)block, (nw::lyt::ResTextBox*)overrideBlock, args, false);
                return (nw::lyt::Pane*)p;
            }
        } else {
            if (kind + (s32)(s32)0xCE9C9690 == 0) {
                p = sLayoutAllocator2->alloc(0xC0, 4);
                if (!p) return (nw::lyt::Pane*)p;
                new (p) nw::lyt::Picture((nw::lyt::ResPicture*)block, (nw::lyt::ResPicture*)overrideBlock, args);
                return (nw::lyt::Pane*)p;
            }
            if (kind + (s32)(s32)0xCE9B9290 == 0xF2) {
                p = sLayoutAllocator2->alloc(0xA4, 4);
                if (!p) return (nw::lyt::Pane*)p;
                new (p) nw::lyt::Bounding((nw::lyt::ResPane*)block, (nw::lyt::ResPane*)overrideBlock, args);
                return (nw::lyt::Pane*)p;
            }
            if (kind + (s32)(s32)0xCE9B919E == 0x15) {
                p = sLayoutAllocator2->alloc(0xD8, 4);
                if (!p) return (nw::lyt::Pane*)p;
                new (p) nw::lyt::Window((nw::lyt::ResWindow*)block, (nw::lyt::ResWindow*)overrideBlock, args);
                return (nw::lyt::Pane*)p;
            }
        }
        p = NULL;
    }
    return (nw::lyt::Pane*)p;
}

GameLayout* nw::lyt::Layout::buildPartsLayout(const char* name, nw::lyt::PartsBuildDataSet* partsData, nw::lyt::BuildArgSet* args)
{
    s32 path[18];
    void* layout;
    nw::ut::snprintf((const char*)path, 0x48, 0x47, "%s.bflyt", name);
    nw::lyt::ResourceAccessor* resourceAccessor = mResourceAccessor;
    void* resource_ = resourceAccessor->getResource(0x626C7974, (const char*)path, NULL);
    nw::os::IAllocator* allocator = sLayoutAllocator;
    void* memory = allocator->alloc(0x34, 4);
    if (!memory) {
        layout = NULL;
    } else {
        field<s32>(memory, 0x0) = (s32)data_006F0044;
        field<s32>(memory, 0x4) = 0;
        field<s32>(memory, 0x8) = (s32)((u8*)memory + 0x8);
        field<s32>(memory, 0x10) = 0;
        field<s32>(memory, 0xC) = (s32)((u8*)memory + 0x8);
        field<s32>(memory, 0x14) = 0;
        field<f32>(memory, 0x18) = 0.0f;
        field<f32>(memory, 0x1C) = 0.0f;
        field<s32>(memory, 0x20) = 0;
        field<s32>(memory, 0x24) = 0;
        field<s32>(memory, 0x28) = 0;
        field<s32>(memory, 0x2C) = (s32)((u8*)memory + 0x2C);
        layout = memory;
        field<s32>(memory, 0x30) = (s32)((u8*)memory + 0x2C);
    }
    vcall<void>(layout, 0x38, (s32)resource_, (s32)mResourceAccessor, (s32)args, (s32)partsData);
    return (GameLayout*)layout;
}

void nw::lyt::Layout::animate()
{
    nw::ut::internal::LinkListNode* next = mAnimTransforms.mNode.mNext;
    while (next != &mAnimTransforms.mNode) {
        vcall<void>(((u8*)next + -0x4), 0x14);
        next = next->mNext;
    }
    nw::ut::internal::LinkListNode* next2 = mPartsLayouts.mNode.mNext;
    while (next2 != &mPartsLayouts.mNode) {
        s32 partsLayout = field<s32>(next2, 0x8);
        vcall<void>(partsLayout, 0x24);
        next2 = next2->mNext;
    }
}

nw::lyt::Layout::Layout()
{
    mAnimTransforms.mCount = 0;
    mAnimTransforms.mNode.mNext = &mAnimTransforms.mNode;
    mRootPane = NULL;
    mAnimTransforms.mNode.mPrev = &mAnimTransforms.mNode;
    mGroupContainer = NULL;
    mSize.x = 0.0f;
    mSize.y = 0.0f;
    mName = NULL;
    mResourceAccessor = NULL;
    mPartsLayouts.mCount = 0;
    mPartsLayouts.mNode.mNext = &mPartsLayouts.mNode;
    mPartsLayouts.mNode.mPrev = &mPartsLayouts.mNode;
}
