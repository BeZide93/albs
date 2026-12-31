#include "Actor/ActorParam.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

// The last stages are kept in memory: this one becomes the newest and the oldest is forgotten, or this one's floor is forgotten at once.
void MapMgr::updateRecentStages(s32 stage, bool isForgotten)
{
    s32 recentStageNumMax12;
    s32 newIndex;
    s32 recentStageNumMax2;
    s32 index;
    s32* recentStages;
    s32 recentStageNum3;
    s32* recentStages3;
    s32 clampedStage = stage;
    if (!isForgotten) {
        if (clampedStage < 0) {
            clampedStage = 0;
        } else if (clampedStage > 0xA) {
            clampedStage = 0xA;
        }
        s32 recentStageNum = mRecentStageNum;
        s32 newStage = clampedStage;
        if (recentStageNum != 0) {
            s32 firstRecentStage2 = mFirstRecentStage;
            s32 offset = recentStageNum - 1;
            for (;;) {
                recentStageNumMax2 = mRecentStageNumMax;
                index = firstRecentStage2 + offset;
                if (recentStageNumMax2 <= index) index -= recentStageNumMax2;
                if (mRecentStages[index] == clampedStage) break;
                offset--;
                if (&mRecentStages != &mRecentStages || offset != -1) continue;
                if (mRecentStageNum > 1) {
                    s32 firstRecentStage3 = mFirstRecentStage;
                    s32 recentStageNumMax3 = mRecentStageNumMax;
                    if (recentStageNumMax3 <= firstRecentStage3) firstRecentStage3 -= recentStageNumMax3;
                    forgetStage(mRecentStages[firstRecentStage3]);
                    if (mRecentStageNum > 0) {
                        s32 v6 = mFirstRecentStage + 1;
                        s32 v7 = mRecentStageNumMax;
                        mFirstRecentStage = v6;
                        if (v6 >= v7) mFirstRecentStage = 0;
                        mRecentStageNum--;
                    }
                }
            LB5:;
                s32 recentStageNum7 = mRecentStageNum;
                s32 recentStageNumMax11 = mRecentStageNumMax;
                if (recentStageNum7 < recentStageNumMax11) {
                    mRecentStageNum = recentStageNum7 + 1;
                    recentStageNumMax12 = mRecentStageNumMax;
                    newIndex = recentStageNum7 + mFirstRecentStage;
                    if (newIndex < recentStageNumMax12) goto LD5;
                } else {
                    if (recentStageNum7 > 0) {
                        s32 v17 = mFirstRecentStage + 1;
                        mFirstRecentStage = v17;
                        if (v17 >= recentStageNumMax11) mFirstRecentStage = 0;
                        recentStageNum7 = mRecentStageNum - 1;
                        mRecentStageNum = recentStageNum7;
                    }
                    if (recentStageNum7 >= recentStageNumMax11) return;
                    mRecentStageNum = recentStageNum7 + 1;
                    recentStageNumMax12 = mRecentStageNumMax;
                    newIndex = recentStageNum7 + mFirstRecentStage;
                    if (newIndex < recentStageNumMax12) goto LD5;
                }
                newIndex -= recentStageNumMax12;
            LD5:;
                mRecentStages[newIndex] = newStage;
                return;
            }
            s32 recentStageNum2 = mRecentStageNum;
            if (recentStageNum2 == 1) goto LB5;
            if (recentStageNum2 <= 0) {
                recentStages = mRecentStages;
            } else {
                s32 firstRecentStage4 = mFirstRecentStage;
                s32 recentStageNumMax4 = mRecentStageNumMax;
                if (recentStageNumMax4 <= firstRecentStage4) firstRecentStage4 -= recentStageNumMax4;
                recentStages = &mRecentStages[firstRecentStage4];
            }
            s32 firstStage = *recentStages;
            if (recentStageNum2 <= 0) {
                recentStageNum3 = mRecentStageNum;
            } else {
                s32 v8 = mFirstRecentStage + 1;
                s32 v9 = mRecentStageNumMax;
                mFirstRecentStage = v8;
                if (v8 >= v9) mFirstRecentStage = 0;
                recentStageNum3 = mRecentStageNum - 1;
                mRecentStageNum = recentStageNum3;
            }
            if (recentStageNum3 <= 0) {
                recentStages3 = mRecentStages;
            } else {
                s32 firstRecentStage5 = mFirstRecentStage;
                s32 recentStageNumMax5 = mRecentStageNumMax;
                if (recentStageNumMax5 <= firstRecentStage5) firstRecentStage5 -= recentStageNumMax5;
                recentStages3 = &mRecentStages[firstRecentStage5];
            }
            s32 secondStage = *recentStages3;
            if (recentStageNum3 > 0) {
                s32 v10 = mFirstRecentStage + 1;
                s32 v11 = mRecentStageNumMax;
                mFirstRecentStage = v10;
                if (v10 >= v11) mFirstRecentStage = 0;
                mRecentStageNum--;
            }
            s32 recentStageNum4 = mRecentStageNum;
            s32 recentStageNumMax6 = mRecentStageNumMax;
            if (firstStage != newStage) {
                if (recentStageNumMax6 > recentStageNum4) {
                    mRecentStageNum = recentStageNum4 + 1;
                    s32 recentStageNumMax7 = mRecentStageNumMax;
                    s32 v12 = recentStageNum4 + mFirstRecentStage;
                    if (recentStageNumMax7 <= v12) v12 -= recentStageNumMax7;
                    mRecentStages[v12] = firstStage;
                }
                s32 recentStageNum5 = mRecentStageNum;
                if (recentStageNum5 >= mRecentStageNumMax) goto LB5;
                mRecentStageNum = recentStageNum5 + 1;
                s32 recentStageNumMax8 = mRecentStageNumMax;
                s32 v13 = recentStageNum5 + mFirstRecentStage;
                if (v13 >= recentStageNumMax8) v13 -= recentStageNumMax8;
                mRecentStages[v13] = secondStage;
                goto LB5;
            }
            if (recentStageNum4 < recentStageNumMax6) {
                mRecentStageNum = recentStageNum4 + 1;
                s32 recentStageNumMax9 = mRecentStageNumMax;
                s32 v14 = recentStageNum4 + mFirstRecentStage;
                if (v14 >= recentStageNumMax9) v14 -= recentStageNumMax9;
                mRecentStages[v14] = secondStage;
            }
            s32 recentStageNum6 = mRecentStageNum;
            if (recentStageNum6 >= mRecentStageNumMax) goto LB5;
            mRecentStageNum = recentStageNum6 + 1;
            s32 recentStageNumMax10 = mRecentStageNumMax;
            s32 v15 = recentStageNum6 + mFirstRecentStage;
            if (v15 >= recentStageNumMax10) v15 -= recentStageNumMax10;
            mRecentStages[v15] = firstStage;
            goto LB5;
        }
        if (mRecentStageNumMax > 0) {
            mRecentStageNum = 1;
            s32 firstRecentStage = mFirstRecentStage;
            s32 recentStageNumMax = mRecentStageNumMax;
            if (recentStageNumMax <= firstRecentStage) firstRecentStage -= recentStageNumMax;
            mRecentStages[firstRecentStage] = newStage;
        }
    } else if (clampedStage != 0) {
        forgetStage(getStageOfFloor(clampedStage));
    }
}
