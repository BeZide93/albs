#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjMoriblinShield.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"

void ObjMoriblinShield::enterDrop()
{
    mTumbleSpeedX = toInt((sPadMgr->mRandom.getF32() * 2.0f - 1.0f) * 35791392.0f);
    mTumbleSpeedY = toInt((sPadMgr->mRandom.getF32() * 2.0f - 1.0f) * 35791392.0f);
    mTumbleSpeedZ = toInt((sPadMgr->mRandom.getF32() * 2.0f - 1.0f) * 35791392.0f);
    mTumbleZ = 0;
    mAngle = 0;
    mTumbleX = 0;
}
