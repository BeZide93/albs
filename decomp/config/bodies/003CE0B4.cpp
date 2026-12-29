void nn::pl::updateGameCoins(nn::pl::GameCoinData* data)
{
    s32 b10a0[2];
    nn::fnd::DateTimeParameters todayTime;
    nn::fnd::DateTime now;
    nn::fnd::DateTime lastTime;
    s32 today[15];
    nn::fnd::DateTime dateTime;
    s32 v56;
    s32 j;
    s32 v53;
    u16 v54;
    s32 v55;
    s32 v24;
    nn::fnd::DateTime::getNow(&now);
    dateTime = now;
    nn::fnd::DateTime::getParameters(&todayTime, &dateTime);
    copy<3>(today, &todayTime);
    field<u8>(today, 0x8) = 0;
    field<u8>(today, 0x9) = 0;
    field<u8>(today, 0x7) = 0;
    field<u16>(today, 0xA) = 0;
    nn::cec::toTime((s64*)b10a0, (nn::cec::DateTime*)today);
    s32 todayLow = field<s32>(b10a0, 0x0);
    s32 todayHigh = field<s32>(b10a0, 0x4);
    lastTime.set(data->mYear, data->mMonth, data->mDay, 0, 0, 0, 0);
    s32 dayLow = field<s32>(&lastTime, 0x0);
    s32 dayHigh = field<s32>(&lastTime, 0x4);
    s32 stepCount = nn::pl::getTotalStepCount();
    s32 v11 = (s32)((join(todayHigh, 0) + join(~dayHigh, 0) + join(((u32)todayLow >= (u32)dayLow), 0)) >> 32);
    s32 v12 = todayHigh - dayHigh - (((u32)todayLow >= (u32)dayLow) ^ 1);
    s32 lastDayLow = dayLow;
    s32 lastDayHigh = dayHigh;
    if (v12 < 0) {
        if ((todayHigh ^ dayHigh | todayLow ^ dayLow) == 0) goto L39;
    } else {
        s32 totalStepNum = data->mTotalStepNum;
        if ((u32)totalStepNum <= (u32)stepCount) {
            u16 v15 = data->mCoinNum;
            if (v15 < 0x12C) {
                if ((todayLow ^ dayLow | todayHigh ^ dayHigh) == 0) {
                    u16 v16 = data->mTodayCoinNum;
                    if (v16 >= 0xA) {
                        if ((todayHigh ^ dayHigh | todayLow ^ dayLow) != 0) goto L38_1;
                        goto L39;
                    }
                }
                if ((u32)(stepCount - totalStepNum) < 0x64) return;
                for (;;) {
                    if (todayHigh - dayHigh - (((u32)todayLow >= (u32)dayLow) ^ 1) < 0) goto LE2;
                    nn::pl::getStepHistory((u16*)((s32)today + 0xC), 0x18, dayLow, dayHigh);
                    s32 v19 = field<u16>(today, 0xC);
                    u16 v20 = field<u16>(today, 0xE);
                    s32 v21 = (s32)today + 0xC;
                    s32 v22 = 0;
                    s32 i = 0xB;
                    do {
                        u16 v23 = field<u16>(v21, 0x4);
                        v21 += 4;
                        v19 += v20;
                        v20 = field<u16>(v21, 0x2);
                        i--;
                        v24 = i + 1;
                        v22 += v23;
                    } while (v24 != 1);
                    s32 todayCoinNum = 0;
                    s32 daySteps = field<u16>(today, 0x3A) + (v19 + v22);
                    s32 countedSteps = todayCoinNum;
                    if ((lastDayLow ^ dayLow | dayHigh ^ lastDayHigh) == 0) {
                        todayCoinNum = data->mTodayCoinNum;
                        countedSteps = (u16)data->mTodayStepNum;
                    }
                    s32 v27 = -(((u32)daySteps >= (u32)countedSteps) ^ 1);
                    s32 newSteps = -v27 - ((0 >= (u32)(daySteps - countedSteps)) ^ 1) >= 0 ? 0 : daySteps - countedSteps;
                    s32 v29 = (u32)(s32)(((s64)((u64)(u32)0x51EB851F * (u32)newSteps)) >> 32) >> 5;
                    s32 restSteps = newSteps + (v29 * (-0x19) << 2);
                    s32 newCoinNum = (u16)v29;
                    if ((u32)(todayCoinNum + (u16)v29) >= 0xA) {
                        s32 v32 = 0xA - todayCoinNum;
                        if (v32 <= 0) v32 = 0;
                        restSteps = 0;
                        newCoinNum = (u16)v32;
                    }
                    u16 coinNum = data->mCoinNum;
                    s32 v33 = coinNum + newCoinNum;
                    s32 v34 = 0x12C;
                    if ((u32)v33 >= (u32)v34) {
                        s32 v35 = 0x12C - coinNum;
                        v33 = v35;
                        v34 = 0;
                        if (v33 <= v34) v35 = 0;
                        restSteps = 0;
                        newCoinNum = (u16)v35;
                    }
                    if ((dayLow ^ todayLow | dayHigh ^ todayHigh) == 0) {
                        s32 v36 = -(((u32)stepCount >= (u32)restSteps) ^ 1);
                        s32 v38 = -v36 - ((0 >= (u32)(stepCount - restSteps)) ^ 1);
                        s32 v37 = (s32)((join(0, 0) + join(~v36, 0) + join((0 >= (u32)(stepCount - restSteps)), 0)) >> 32);
                        s32 v39 = v38;
                        data->mTodayCoinNum = todayCoinNum + newCoinNum;
                        if (v39 < 0) v38 = stepCount;
                        s32 v40 = -(((u32)daySteps >= (u32)restSteps) ^ 1);
                        data->mTotalStepNum = v39 >= 0 ? 0 : v38 - restSteps;
                        data->mTodayStepNum = -v40 - ((0 >= (u32)(daySteps - restSteps)) ^ 1) >= 0 ? 0 : daySteps - restSteps;
                    }
                    data->mCoinNum += newCoinNum;
                    field<s32>(today, 0xC) = 0;
                    field<s32>(today, 0x10) = 0;
                    s32 v41 = (s32)((s64)((u64)(u32)0x4E94 * (u32)(s32)(s32)0xD7B634DB));
                    s32 v42 = (s32)0x914F0000 * 0 + (0 * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)(s32)(s32)0x914F0000 * (u32)(s32)(s32)0xD7B634DB)) >> 32));
                    field<s32>(today, 0x14) = v41 + v42;
                    s32 v43 = 0x4E94 * 0 + ((0x4E94 >> 0x1F) * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)0x4E94 * (u32)(s32)(s32)0xD7B634DB)) >> 32)) + ((u32)(v41 + v42) < (u32)v42);
                    s32 v44 = field<s32>(today, 0xC);
                    s32 v45 = (s32)((s64)((u64)(u32)0x4E94 * (u32)0x431BDE82));
                    s32 v46 = v44 * (s32)0x914F0000 + (0 * 0x431BDE82 + (s32)(((s64)((u64)(u32)(s32)(s32)0x914F0000 * (u32)0x431BDE82)) >> 32)) + field<s32>(today, 0x10) + ((u32)((s32)((s64)((u64)(u32)(s32)(s32)0x914F0000 * (u32)0x431BDE82)) + field<s32>(today, 0x14)) < (u32)field<s32>(today, 0x14));
                    s32 v47 = v44 * 0x4E94 + ((0x4E94 >> 0x1F) * 0x431BDE82 + (s32)(((s64)((u64)(u32)0x4E94 * (u32)0x431BDE82)) >> 32)) + ((v46 >> 0x1F) + (v43 >> 0x1F) + ((u32)(v46 + v43) < (u32)v43)) + ((u32)(v45 + (v46 + v43)) < (u32)(v46 + v43));
                    s32 v48 = (u32)(v45 + (v46 + v43)) >> 0x12 | v47 << 0xE;
                    s32 v49 = v48 + (0x4E94 >> 0x1F);
                    s32 v50 = dayLow;
                    dayLow += v49;
                    dayHigh = dayHigh + ((v47 >> 0x12) + ((u32)(v48 + (0x4E94 >> 0x1F)) < (u32)(0x4E94 >> 0x1F))) + ((u32)(v50 + v49) < (u32)v49);
                }
            }
            if ((todayHigh ^ dayHigh | todayLow ^ dayLow) == 0) goto L39;
        } else if ((todayHigh ^ dayHigh | todayLow ^ dayLow) == 0) {
            goto L39;
        }
    }
L38_1:;
    data->mTodayCoinNum = 0;
L39:;
    data->mTotalStepNum = stepCount;
    nn::pl::getStepHistory((u16*)((s32)today + 0xC), 0x18, todayLow, todayHigh);
    v53 = field<u16>(today, 0xC);
    v54 = field<u16>(today, 0xE);
    v55 = (s32)today + 0xC;
    v56 = 0;
    j = 0xB;
    do {
        u16 v57 = field<u16>(v55, 0x4);
        v55 += 4;
        v53 += v54;
        v54 = field<u16>(v55, 0x2);
        j--;
        v56 += v57;
    } while (j != 0);
    data->mTodayStepNum = v53 + v56 + field<u16>(today, 0x3A);
LE2:;
    u16 coinNum2 = data->mCoinNum;
    data->mYear = field<s32>(today, 0x0);
    data->mMonth = field<u8>(today, 0x4);
    data->mDay = field<u8>(today, 0x5);
    if (coinNum2 > 0x12C) data->mCoinNum = 0x12C;
}
