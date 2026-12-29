#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void FilterMgr::hideGlassFilter()
{
    GlassFilter* glassFilter = mGlassFilter;
    if (glassFilter->mIsVisible && (u32)glassFilter->mFrameNum <= (u32)glassFilter->mFrame) {
        glassFilter->mTargetColor[3] = 0;
        glassFilter->mFrameNum = 0x1E;
        glassFilter->mRate = 0.033333335f;
        glassFilter->mFrame = 0;
        glassFilter->mIsEnabled = true;
        GlassFilter* currentExtraFilter = mCurrentExtraFilter;
        if (currentExtraFilter) {
            s32 color = field<s32>(currentExtraFilter, 0x14);
            currentExtraFilter->mFrameNum = 0x1E;
            field<s32>(currentExtraFilter, 0x10) = color;
            currentExtraFilter->mRate = 0.033333335f;
            currentExtraFilter->mFrame = 0;
            currentExtraFilter->mIsEnabled = true;
        }
    }
}
