#include "Field/MapFieldExtra.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Field/MapField.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MapField::resetMaterialAlphas()
{
    ActorModel* model = mModel;
    if (model) {
        s32 num = model->mMaterialStates->mNum;
        for (s32 i = 0; num > i; i++) {
            mModel->setMaterialAlpha(i, 5, 0xFF);
            mModel->setMaterialFlag400(1, i);
        }
    }
}

// Starts the first animation that has another name than this one.
void MapField::playMapAnim(const sead::SafeString& name)
{
    void* animator;
    s32 isOther;
    s32 i = 0;
    if (mAnimators.mPtrNum > 0) {
        for (;;) {
            if ((u32)mAnimators.mPtrNum > (u32)i) {
                animator = mAnimators.mPtrs[i];
                if (animator) {
                    if (name.isEqual(((Animator*)animator)->getAnimName(0))) {
                        isOther = 1;
                    } else {
                        isOther = 0;
                    }
                    if (isOther != 0) break;
                }
            }
            i++;
            if (mAnimators.mPtrNum <= i) return;
        }
        s32 tracks = field<s32>(animator, 0x14);
        if (field<f32>(tracks, 0x8) != 0.0f) {
            field<f32>(tracks, 0x8) = 0.0f;
            field<u8>(tracks, 0x26) = 1;
        }
        field<f32>(field<s32>(animator, 0x14), 0x10) = 1.0f;
    }
}
