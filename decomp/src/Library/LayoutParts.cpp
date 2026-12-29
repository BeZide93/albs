#include "Layout/MaterialMemory.hpp"
#include "Layout/MatrixContext.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutParts.hpp"
#include "Library/PaneVisitor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nw::lyt::Parts::accept(nw::lyt::PaneVisitor* visitor)
{
    return visitor->visitParts(this);
}

nw::lyt::Pane* nw::lyt::Parts::findPaneByNameRecursive(const char* name)
{
    nw::lyt::Parts* self = this;
    const char* paneName = &self->mName[0];
    s32 i = 0;
    for (;;) {
        s32 character = (s8)paneName[i];
        if (character == (s8)name[i]) {
            if (character != 0) {
                i++;
                if (i < 0x18) continue;
                break;
            }
        } else {
            self = NULL;
        }
        return self;
    }
    return self;
}

nw::lyt::Material* nw::lyt::Parts::findMaterialByNameRecursive(const char* name)
{
    nw::lyt::Material* material6;
    s32 materialNum = getMaterialNum();
    s32 i = 0;
    if (materialNum != 0) {
        for (;;) {
            material6 = getMaterial(i);
            if (material6) {
                for (s32 j = 0; j < 0x1C; j++) {
                    s32 name2 = (s8)material6->mName[j];
                    if (name2 != (s8)name[j]) goto L1E;
                    if (name2 == 0) break;
                }
                return material6;
            }
        L1E:;
            i++;
            if ((u32)i >= (u32)materialNum) return NULL;
        }
        return material6;
    }
    return NULL;
}

nw::lyt::Parts::Parts(nw::lyt::ResPane* block, nw::lyt::ResPane* overrideBlock, nw::lyt::BuildArgSet* args)
    : nw::lyt::Pane(block, args)
{
    mPartsLink.mNext = NULL;
    mPartsLink.mPrev = NULL;
    mLayout = NULL;
}
