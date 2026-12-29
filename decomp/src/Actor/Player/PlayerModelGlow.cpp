#include "Actor/ActorModel.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerModel::resetTilt()
{
    mModel->mTiltBackRate = 1.0f;
    mTiltRate = 1.0f;
    unk104 = 1.0f;
}

void PlayerModel::setGlowEnabled(bool isEnabled)
{
    s32 i = 0;
    s32 num = mModel->mMaterialStates->mNum;
    s32 v = num;
    s32 v2 = 0;
    if (v > v2) {
        do {
            s32 index17 = i * 0x11;
            s32 v4 = index17 * 5;
            H3dMaterialState* states = mModel->mMaterialStates->mStates;
            s32 state = (s32)((u8*)states + v4 * 4);
            if ((s32)((u8*)states + v4 * 4) != 0) {
                u16 flags2 = field<u16>(state, 0x0);
                field<u16>(state, 0x0) = !isEnabled ? flags2 & ~0x400 : flags2 | 0x400;
            }
            i++;
            v = i;
            v2 = num;
        } while (v < v2);
    }
    ActorModel* model = mModel;
    if ((isEnabled ^ 1) != 0) model->mFlags |= 0x4000;
    u32 flags = model->mFlags;
    model->mFlags = (isEnabled ^ 1 ^ 1) != 0 ? (s32)(flags | 0x10000) : (s32)(flags & ~0x10000);
}
