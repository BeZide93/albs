#include "Library/RegexNfaStateCopier.hpp"

#include "Library/Net/RegexNfaTransition.hpp"
#include "Library/ProfanityFilter.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u16 sRegexCaseVariants[1398][4];

// Four characters: the one asked for and up to three with the same letter in another case.
const char16* nn::ngc::findRegexCaseVariants(s32 character)
{
    s32 middle;
    s32 high = 0x575;
    s32 low = 0;
    for (;;) {
        middle = low + ((s32)(high - low + ((u32)(high - low) >> 0x1F)) >> 1);
        u16 middleChar = sRegexCaseVariants[middle][0];
        if (middleChar > (u32)character) {
            high = middle - 1;
        } else {
            if (middleChar >= (u32)character) break;
            low = middle + 1;
            if (middleChar == character) break;
        }
        if (low > high) return NULL;
    }
    return (const char16*)sRegexCaseVariants[middle];
}

bool nn::ngc::RegexNfaStateCopier::copy(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    nn::ngc::RegexNfaState* b48;
    nn::ngc::RegexNfaState* b44[2];
    s32 targetState[2];
    nn::ngc::RegexNfaState** states = mStates;
    s32 v = (s32)((nn::ngc::RegexPool*)states[2])->alloc(2);
    if (v) {
        s32 v3 = v + 8;
        if (v + 8 != 0) {
            field<s32>(v3, 0x8) = 0;
            field<s32>(v3, 0x0) = v3;
            field<s32>(v3, 0xC) = 0;
            field<s32>(v3, 0x4) = v3;
        }
        s32 copiedState = v;
        field<s32>(v, 0x0) = (s32)*states;
        field<s32>(v, 0x4) = (s32)states;
        *states = (nn::ngc::RegexNfaState*)v;
        field<s32>(field<s32>(v, 0x0), 0x4) = v;
        field<s32>(v, 0x10) = (s32)mTransitionPool;
        v = (s32)mPool->alloc(1);
        if (v) {
            s32 v6 = v + 8;
            if (v + 8 != 0) {
                field<s32>(v6, 0x0) = 0;
                field<s32>(v6, 0x4) = 0;
            }
            field<s32>(v, 0x0) = (s32)mLastNode;
            field<s32>(v, 0x4) = (s32)this;
            mLastNode = (nn::ngc::RegexStateMapNode*)v;
            field<s32>(field<s32>(v, 0x0), 0x4) = v;
            field<s32>(v, 0x8) = (s32)*start;
            field<s32>(v, 0xC) = copiedState;
            nn::ngc::RegexNfaState* start2 = *start;
            if (start2 != *end) {
                b44[1] = (nn::ngc::RegexNfaState*)&start2->mLastTransition;
                nn::ngc::RegexNfaTransitionNode* transition = (*start)->mFirstTransition;
                if ((s32)transition != (s32)&start2->mLastTransition) {
                    for (;;) {
                        nn::ngc::RegexStateMapNode* stateMapNode = mFirstNode;
                        nn::ngc::RegexNfaState* target = transition->mTransition.mTarget;
                        if ((s32)stateMapNode != (s32)this) {
                            while (stateMapNode->mOriginal != target) {
                                stateMapNode = stateMapNode->mNext;
                                if ((s32)stateMapNode == (s32)this) break;
                            }
                        }
                        if ((s32)stateMapNode == (s32)this) {
                            b44[0] = NULL;
                            field<s32>(targetState, 0x0) = (s32)transition->mTransition.mTarget;
                            b48 = *end;
                            v = copy((nn::ngc::RegexNfaState**)b44, (nn::ngc::RegexNfaState**)targetState, &b48);
                            if (!v) return v;
                            void* newTransition = ((nn::ngc::RegexPool*)field<s32>(copiedState, 0x10))->alloc(2);
                            if (!newTransition) break;
                            if ((s32)((u8*)newTransition + 0x8) != 0) new ((u8*)newTransition + 0x8) nn::ngc::RegexNfaTransition();
                            field<s32>(newTransition, 0x0) = field<s32>(copiedState, 0x8);
                            field<s32>(newTransition, 0x4) = copiedState + 8;
                            field<s32>(copiedState, 0x8) = (s32)newTransition;
                            field<s32>(field<s32>(newTransition, 0x0), 0x4) = (s32)newTransition;
                            b48 = b44[0];
                            v = ((nn::ngc::RegexNfaTransition*)((u8*)newTransition + 0x8))->copyFrom(&transition->mTransition, &b48, mTransitionPool);
                            if (!v) return v;
                        } else {
                            void* newTransition2 = ((nn::ngc::RegexPool*)field<s32>(copiedState, 0x10))->alloc(2);
                            if (!newTransition2) break;
                            if ((s32)((u8*)newTransition2 + 0x8) != 0) new ((u8*)newTransition2 + 0x8) nn::ngc::RegexNfaTransition();
                            field<s32>(newTransition2, 0x0) = field<s32>(copiedState, 0x8);
                            field<s32>(newTransition2, 0x4) = copiedState + 8;
                            field<s32>(copiedState, 0x8) = (s32)newTransition2;
                            field<s32>(field<s32>(newTransition2, 0x0), 0x4) = (s32)newTransition2;
                            b48 = stateMapNode->mCopy;
                            v = ((nn::ngc::RegexNfaTransition*)((u8*)newTransition2 + 0x8))->copyFrom(&transition->mTransition, &b48, mTransitionPool);
                            if (!v) return v;
                        }
                        transition = transition->mNext;
                        if ((s32)transition == (s32)b44[1]) goto L82;
                    }
                    return false;
                }
            }
        L82:;
            *out = (nn::ngc::RegexNfaState*)copiedState;
            v = true;
        }
    }
    return v;
}
