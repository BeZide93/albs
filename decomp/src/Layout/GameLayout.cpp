#include "Layout/ResControl.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/BinaryBlockHeader.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutMgrParts.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/Material.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/PartsBuildDataSet.hpp"
#include "Layout/PartsPane.hpp"
#include "Layout/TextBox.hpp"
#include "Library/Layout/ResPartsPaneBasicInfo.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutLayout.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/LinkListErase.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/ResPicture.hpp"
#include "Library/Util/IAllocator.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Menu/Epilogue.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006C6380[];
extern u8 data_006EFF9C[];

void nw::lyt::GroupContainer::appendGroup(nw::lyt::Group* group)
{
    ((nw::ut::internal::LinkListImpl*)this)->insert(&mGroups.mNode, &group->mLink);
}

void nw::ut::internal::LinkListImpl::insert(nw::ut::internal::LinkListNode* at, nw::ut::internal::LinkListNode* node)
{
    nw::ut::internal::LinkListNode* prev = at->mPrev;
    node->mNext = at;
    node->mPrev = prev;
    at->mPrev = node;
    prev->mNext = node;
    mCount = (s32)mCount + 1;
}

GameTextBox* GameTextBox::construct(nw::lyt::ResTextBox* block, nw::lyt::ResTextBox* overrideBlock, nw::lyt::BuildArgSet* args)
{
    f32 x;
    new (this) nw::lyt::TextBox(block, overrideBlock, args, sAreTextCommandsDynamic);
    field<s32>(this, 0x0) = (s32)data_006C6380;
    (f32&)unk104 = 0.0f;
    unk108 = 0.0f;
    mOriginalFontSize.x = 0.0f;
    mOriginalFontSize.y = 0.0f;
    new (&mGameTagProcessor) GameTagProcessor(this, NULL);
    unk144 = 0.0f;
    mAutoScale = false;
    s32 v2 = mTagProcessor != &mGameTagProcessor ? 1 : 0;
    mTextFlags = mTextFlags | v2 << 2;
    if (v2 != 0) mTagProcessor = &mGameTagProcessor;
    mOriginalFontSize = mFontSize;
    if (!sAreTextCommandsDynamic && mUserData[0] != 0x21 && (block->mTextBoxFlags & 2) == 0) {
        nw::lyt::TextBox::makeTextCommands(&sLayoutMgr->unk77C);
        if (mDispStringBuffer->mCommandWords != 0) {
            nw::lyt::freeMemory((void*)field<s32>(this, 0x100));
            void* p = nw::lyt::allocateMemory(mDispStringBuffer->mCommandWords << 2, 16);
            field<s32>(this, 0x100) = (s32)p;
            mDispStringBuffer->mCommandBuffer = p;
            nw::font::DispStringBuffer* dispStringBuffer = mDispStringBuffer;
            dispStringBuffer->mCommandWordsMax = dispStringBuffer->mCommandWords;
            mDispStringBuffer->mAreCommandsMade = false;
        }
    }
    return this;
}

void nw::lyt::ControlSource::init(nw::lyt::ResControl* block)
{
    mName = &block->mName[0];
    u16 paneNum = block->mPaneNum;
    mPaneNum = paneNum;
    mAnimNum = block->mAnimNum;
    mPaneNames = (s32)((u8*)block + block->mPaneNameOffset);
    mAnimNames = (s32)((u8*)block + block->mPaneNameOffset + paneNum * 24);
}

void nw::lyt::CalculateContext::set(nw::lyt::DrawInfo* drawInfo)
{
    unk0 = (s32)drawInfo->mDrawer;
    mViewMtx = &drawInfo->mViewMtx;
    copy<2>(&unk8, &drawInfo->mLocationAdjustScale);
    unk10 = 1.0f;
    unk14 = field<u8>(drawInfo, 0xC4) & 1;
    unk15 = (u32)(field<u8>(drawInfo, 0xC4) & 2) >> 1;
    unk16 = (u32)(field<u8>(drawInfo, 0xC4) & 4) >> 2;
    unk17 = 0;
}

nw::lyt::Group* nw::lyt::Group::construct(nw::lyt::ResBlock* block, nw::lyt::Pane* rootPane)
{
    u8 v3;
    unk0 = (s32)data_006EFF9C;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mPanes.mNode.mNext = &mPanes.mNode;
    mPanes.mCount = 0;
    mPanes.mNode.mPrev = &mPanes.mNode;
    const char* p = &mName[0];
    s32 v = (s32)((u8*)block + 0x8);
    s32 v2 = 0;
    field<u8>(this, 0x31) = 0;
    do {
        v2++;
        *((char*)p) = field<u8>(v, 0x0);
        p = &p[1];
        v3 = field<u8>(v, 0x1);
        v++;
    } while (v3 != 0 && 0x18 > (u32)v2);
    *((char*)p) = 0;
    for (s32 i = 0; block->unk20 > i; i++) {
        nw::lyt::Pane* pane = rootPane->findPaneByName((const char*)((u8*)block + i * 24 + 0x24), true);
        if (pane) {
            void* p2 = nw::lyt::allocateMemory(0xC, 4);
            if (p2) {
                field<s32>(p2, 0x0) = 0;
                field<s32>(p2, 0x4) = 0;
                field<s32>(p2, 0x8) = (s32)pane;
                mPanes.insert(&mPanes.mNode, (nw::ut::internal::LinkListNode*)p2);
            }
        }
    }
    return this;
}

void nw::lyt::Layout::calculate(nw::lyt::DrawInfo* drawInfo, bool isForced)
{
    nw::lyt::CalculateContext calculateContext;
    if (mRootPane) {
        calculateContext.set(drawInfo);
        nw::lyt::Pane* rootPane = mRootPane;
        rootPane->calculateMatrix((nw::lyt::MatrixContext*)&calculateContext, isForced);
    }
}

// Finds a layout file by its name, without the extension.
nw::ut::BinaryFileHeader* GameLayout::getLayoutResource(const char* name)
{
    s32 fileName[18];
    nw::ut::snprintf((const char*)fileName, 0x48, 0x47, "%s.bflyt", name);
    nw::lyt::ResourceAccessor* resourceAccessor = mResourceAccessor;
    return (nw::ut::BinaryFileHeader*)resourceAccessor->getResource(0x626C7974, (const char*)fileName, NULL);
}

// Goes through the blocks of the file: every pane becomes a child of the current one, and a property of the parts data takes the place of a pane's own block.
bool nw::lyt::Layout::buildImpl(nw::ut::BinaryFileHeader* resource, nw::lyt::ResourceAccessor* resourceAccessor, nw::lyt::BuildArgSet* args, nw::lyt::PartsBuildDataSet* partsData)
{
    nw::lyt::BuildArgSet buildArgs;
    nw::lyt::ControlSource pane;
    s32 resSet[14];
    nw::lyt::Pane* groupDepth;
    s32 v11;
    nw::lyt::ResControl* resControl2;
    u16 v12;
    s32 v14;
    s32 basicInfo;
    s32 userDataOffset;
    f32 y;
    nw::lyt::Pane* pane2;
    nw::lyt::Pane* parentPane;
    f32 x;
    mResourceAccessor = resourceAccessor;
    nw::ut::isValidBinaryFile(resource, 0x54594C46, 0x3000000, 1);
    field<s32>(resSet, 0x0) = 0;
    field<s32>(resSet, 0x4) = 0;
    field<s32>(resSet, 0x8) = 0;
    field<s32>(resSet, 0xC) = (s32)resourceAccessor;
    field<s32>(resSet, 0x10) = (s32)this;
    if (!partsData) {
        buildArgs.mPartsScale.x = 1.0f;
        buildArgs.mPartsScale.y = 1.0f;
        buildArgs.mOverrideResSet = NULL;
    } else {
        y = partsData->mScale.y;
        buildArgs.mPartsScale.x = partsData->mScale.x;
        buildArgs.mPartsScale.y = y;
        buildArgs.mOverrideResSet = partsData->mResSet;
    }
    nw::lyt::ControlCreator* controlCreator = args->mControlCreator;
    buildArgs.mGroupDepth = 0;
    const char* p = NULL;
    field<s32>(resSet, 0x18) = 0;
    buildArgs.mControlCreator = controlCreator;
    LayoutTextSearcher* kind = args->mTextSearcher;
    field<u16>(&buildArgs, 0x24) = 0;
    buildArgs.mTextSearcher = kind;
    s32 i = 0;
    buildArgs.mLayout = (GameLayout*)this;
    buildArgs.mResSet = (nw::lyt::BuildResSet*)resSet;
    buildArgs.mParentPane = NULL;
    buildArgs.mPartsSize.x = 0.0f;
    buildArgs.mPartsSize.y = 0.0f;
    nw::lyt::ResControl* resControl = (nw::lyt::ResControl*)((u8*)resource + resource->mHeaderSize);
    if (resource->mBlockCount > 0) {
        do {
            s32 container = resControl->mKind;
            if (container == 0x31707267) {
                if (field<s32>(resSet, 0x18) == 0) {
                    field<s32>(resSet, 0x18) = 1;
                    nw::os::IAllocator* sLayoutAllocator2 = sLayoutAllocator;
                    void* p2 = sLayoutAllocator2->alloc(0xC, 4);
                    if (p2) {
                        field<s32>(p2, 0x4) = (s32)((u8*)p2 + 0x4);
                        field<s32>(p2, 0x0) = 0;
                        field<s32>(p2, 0x8) = (s32)((u8*)p2 + 0x4);
                    }
                    mGroupContainer = (nw::lyt::GroupContainer*)p2;
                } else if (mGroupContainer && buildArgs.mGroupDepth == 1) {
                    nw::lyt::ResBlock* resBlock = (nw::lyt::ResBlock*)resControl;
                    nw::lyt::Pane* rootPane = mRootPane;
                    nw::os::IAllocator* sLayoutAllocator3 = sLayoutAllocator;
                    void* p3 = sLayoutAllocator3->alloc(0x34, 4);
                    if (p3) {
                        ((nw::lyt::Group*)p3)->construct(resBlock, rootPane);
                        if (p3) mGroupContainer->appendGroup((nw::lyt::Group*)p3);
                    }
                }
            } else {
                if (container >= 0x31707267) {
                    if (container + (s32)(s32)0xCE8F8D99 == 0x3FBFC) {
                        if (!buildArgs.mControlCreator) goto L17A;
                        pane.init(resControl);
                        nw::lyt::ControlCreator* controlCreator2 = buildArgs.mControlCreator;
                        controlCreator2->createControl((nw::lyt::Pane**)&pane, this);
                        goto L17A;
                    }
                    if (container + (s32)(s32)0xCE8F8D99 >= 0x3FBFC) {
                        if (container + (s32)(s32)0xCE8B8D9D == 0xD || container + (s32)(s32)0xCE8B8990 == 0x204) goto L8F;
                        if (container + (s32)(s32)0xCE8B878C != 0xF8) goto L17A;
                        mSize.x = field<f32>(resControl, 0xC);
                        mSize.y = field<f32>(resControl, 0x10);
                        mName = &resControl->mName[12];
                        copy<2>(&buildArgs.mPartsSize, (void*)&resControl->mName[4]);
                        goto L17A;
                    }
                    if (container + (s32)(s32)0xCE8C9E90 == 0) {
                        groupDepth = (nw::lyt::Pane*)p;
                        goto L13F;
                    }
                    if (container + (s32)(s32)0xCE8C8E90 != 0xF7) {
                        if (container + (s32)(s32)0xCE8B9E99 != 6) goto L17A;
                        field<s32>(resSet, 0x8) = (s32)resControl;
                        goto L17A;
                    }
                    v11 = buildArgs.mGroupDepth + 1;
                } else {
                    if (container != 0x31657267) {
                        if (container <= 0x31657267) {
                            if (container + (s32)(s32)0xCE9C9690 == 0 || container + (s32)(s32)0xCE9B9290 == 0xF2 || container + (s32)(s32)0xCE9B919E == 0x15) goto L8F;
                            if (container + (s32)(s32)0xCE9A9E9E != 0xE) goto L17A;
                            nw::lyt::Pane* parentPane2 = buildArgs.mParentPane;
                            p = (const char*)parentPane2;
                            groupDepth = parentPane2->mParent;
                            goto L13F;
                        }
                        if (container + (s32)(s32)0xCE93919A == 0) {
                            field<s32>(resSet, 0x4) = (s32)resControl;
                            goto L17A;
                        }
                        if (container + (s32)(s32)0xCE93879A == 0xE) {
                            field<s32>(resSet, 0x0) = (s32)resControl;
                            goto L17A;
                        }
                        if (container + (s32)(s32)0xCE919F8C == 0xFC) goto L8F;
                        goto L17A;
                    }
                    v11 = buildArgs.mGroupDepth - 1;
                }
                buildArgs.mGroupDepth = v11;
                goto L17A;
            L8F:;
                field<u16>(&buildArgs, 0x24) = 0;
                field<u16>(&buildArgs, 0x26) = 0;
                buildArgs.mPaneBasicInfo = NULL;
                buildArgs.mUserData = NULL;
                resControl2 = resControl;
                v12 = resource->mBlockCount;
                pane.mName = NULL;
                buildArgs.mOverrideBlock = NULL;
                if (v12 > i + 1) {
                    s32 property = (s32)((u8*)resControl + resControl->mSize);
                    if (field<s32>(property, 0x0) == 0x31647375) {
                        resControl = (nw::lyt::ResControl*)property;
                        i++;
                        buildArgs.mUserData = (nw::lyt::ResBlock*)property;
                    }
                }
                if (partsData) {
                    if (mRootPane) {
                        s32 j = 0;
                        s32 propertyNum = partsData->mPropertyNum;
                        if (propertyNum == 0) goto LF0;
                        s32 property2 = partsData->mProperties;
                    LB3:;
                        for (;;) {
                            v14 = property2 + j * 0x28;
                            for (s32 k = 0; k < 0x18; k++) {
                                s8 v15 = field<s8>(resControl2, k + 0xC);
                                if (v15 != field<s8>(v14, k)) {
                                    j++;
                                    if ((u32)propertyNum > (u32)j) goto LB3;
                                    goto LED;
                                }
                                if (v15 == 0) break;
                            }
                            basicInfo = j * 5;
                            userDataOffset = property2 + (basicInfo << 3);
                            if (property2 + (basicInfo << 3) == 0) goto LF0;
                        LCA:;
                            s32 v18 = field<s32>(userDataOffset, 0x1C);
                            u8 v19 = field<u8>(userDataOffset, 0x18);
                            buildArgs.mOverrideBlock = v18 != 0 ? (nw::lyt::ResBlock*)(partsData->mPartsBlock + v18) : NULL;
                            field<u16>(&buildArgs, 0x24) = v19;
                            field<u16>(&buildArgs, 0x26) = field<u8>(userDataOffset, 0x19);
                            s32 v20 = field<s32>(userDataOffset, 0x24);
                            if (v20 != 0) v20 += partsData->mPartsBlock;
                            buildArgs.mPaneBasicInfo = (nw::lyt::ResPartsPaneBasicInfo*)v20;
                            s32 partsPane = field<s32>(userDataOffset, 0x20);
                            if (partsPane == 0) goto LED;
                            s32 partsBlock = partsData->mPartsBlock;
                            if (partsPane + partsBlock == 0) goto LF0;
                            buildArgs.mUserData = (nw::lyt::ResBlock*)(partsPane + partsBlock);
                            goto LF0;
                        }
                        basicInfo = j * 5;
                        userDataOffset = property2 + (basicInfo << 3);
                        if (property2 + (basicInfo << 3) == 0) goto LF0;
                        goto LCA;
                    }
                    pane.mName = (const char*)partsData->mPartsPane;
                LED:;
                    if (pane.mName) goto LFD;
                }
            LF0:;
                pane2 = buildPane(container, (nw::lyt::ResBlock*)resControl2, buildArgs.mOverrideBlock, &buildArgs);
                pane.mName = (const char*)pane2;
                if (!pane2) goto L17A;
            LFD:;
                if (!mRootPane) mRootPane = (nw::lyt::Pane*)pane.mName;
                parentPane = buildArgs.mParentPane;
                if (parentPane) parentPane->appendChild((nw::lyt::Pane*)pane.mName);
                if (container == 0x31747270) {
                    nw::lyt::ResBlock* overrideBlock = buildArgs.mOverrideBlock;
                    nw::lyt::Pane* partsPane2 = (nw::lyt::Pane*)pane.mName;
                    nw::lyt::BuildResSet* partsResSet = buildArgs.mOverrideResSet;
                    if (!overrideBlock) {
                        overrideBlock = (nw::lyt::ResBlock*)resControl2;
                        partsResSet = (nw::lyt::BuildResSet*)resSet;
                    }
                    nw::lyt::PartsBuildDataSet parts;
                    parts.mPropertyNum = overrideBlock->unk54;
                    parts.mProperties = (s32)((u8*)overrideBlock + 0x60);
                    parts.mPartsPane = partsPane2;
                    parts.mPartsBlock = (s32)overrideBlock;
                    parts.mResSet = partsResSet;
                    nw::lyt::ResBlock* partsBlock2 = (nw::lyt::ResBlock*)resControl2;
                    parts.mScale.x = partsPane2->mSize.x / partsBlock2->unk4C * overrideBlock->unk58;
                    parts.mScale.y = partsPane2->mSize.y / partsBlock2->unk50 * overrideBlock->unk5C;
                    s32 v25 = overrideBlock->unk54;
                    GameLayout* gameLayout = buildPartsLayout((const char*)((u8*)overrideBlock + v25 * 40 + 0x60), &parts, &buildArgs);
                    if (gameLayout) {
                        field<GameLayout*>(partsPane2, 0xAC) = gameLayout;
                        mPartsLayouts.insert(&mPartsLayouts.mNode, (nw::ut::internal::LinkListNode*)((u8*)partsPane2 + 0xA4));
                    }
                }
                p = pane.mName;
                goto L17A;
            L13F:;
                buildArgs.mParentPane = groupDepth;
            }
        L17A:;
            i++;
            resControl = (nw::lyt::ResControl*)((u8*)resControl + resControl->mSize);
        } while (resource->mBlockCount > i);
    }
    return true;
}

// Makes the pane for a block: the game's own classes for pictures and text boxes, the library's for the rest.
nw::lyt::Pane* GameLayout::buildPane(s32 kind, nw::lyt::ResBlock* block, nw::lyt::ResBlock* overrideBlock, nw::lyt::BuildArgSet* args)
{
    void* p;
    if (kind + (s32)(s32)0xCE8B8D90 == 0) {
        p = nw::lyt::allocateMemory(0xC4, 4);
        if (p) {
            new (p) PartsPane((nw::lyt::ResPicture*)block, (s32)overrideBlock, args);
            return (nw::lyt::Pane*)p;
        }
    } else if (kind + (s32)(s32)0xCE8B8990 == 0x204) {
        p = nw::lyt::allocateMemory(0x14C, 4);
        if (p) {
            ((GameTextBox*)p)->construct((nw::lyt::ResTextBox*)block, (nw::lyt::ResTextBox*)overrideBlock, args);
            return (nw::lyt::Pane*)p;
        }
    } else {
        p = (void*)nw::lyt::Layout::buildPane(kind, block, overrideBlock, args);
    }
    return (nw::lyt::Pane*)p;
}

// Makes the layout that a parts pane shows.
GameLayout* GameLayout::buildPartsLayout(const char* name, nw::lyt::PartsBuildDataSet* partsData, nw::lyt::BuildArgSet* args)
{
    nw::ut::BinaryFileHeader* binaryFileHeader = getLayoutResource(name);
    void* p = nw::lyt::allocateMemory(0x34, 4);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0xC) = 0;
        field<s32>(p, 0x10) = 0;
        field<s32>(p, 0x14) = 0;
        field<s32>(p, 0x18) = 0;
        field<s32>(p, 0x1C) = 0;
        field<s32>(p, 0x20) = 0;
        field<s32>(p, 0x24) = 0;
        field<s32>(p, 0x28) = 0;
        field<s32>(p, 0x2C) = 0;
        field<s32>(p, 0x30) = 0;
        new (p) GameLayout();
    }
    ((GameLayout*)p)->buildImpl(binaryFileHeader, mResourceAccessor, args, partsData);
    return (GameLayout*)p;
}

void GameLayout::animate()
{
    nw::ut::internal::LinkListNode* next = mAnimTransforms.mNode.mNext;
    while (next != &mAnimTransforms.mNode) {
        vcall<void>(((u8*)next + -0x4), 0x14);
        next = next->mNext;
    }
}
