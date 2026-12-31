#include "Library/RegexNfaTransition.hpp"

#include "Library/Net/RegexNfaTransition.hpp"
#include "Library/Net/RegexNfaTransitionList.hpp"
#include "Library/ProfanityFilter.hpp"
#include "Library/RegexTransitionKind.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nn::ngc::RegexNfaTransition::setChar(nn::ngc::RegexNfaState** target, u16 character)
{
    mKind = cRegexTransitionKind_Char;
    mValue = character;
    mTarget = *target;
}

nn::ngc::RegexNfaTransition::RegexNfaTransition()
{
    mTarget = NULL;
    mKind = cRegexTransitionKind_Epsilon;
    mCharSet.mLastRange = (nn::ngc::RegexRange*)&mCharSet;
    mCharSet.mPool = NULL;
    mCharSet.mFirstRange = (nn::ngc::RegexRange*)&mCharSet;
}

nn::ngc::RegexNfaTransition::~RegexNfaTransition()
{
    if (mCharSet.mPool) {
        nn::ngc::RegexRange* firstRange = mCharSet.mFirstRange;
        while ((s32)firstRange != (s32)&mCharSet) {
            nn::ngc::RegexRange* regexRange = firstRange;
            firstRange = firstRange->mNext;
            mCharSet.mPool->free(regexRange, 1);
        }
        mCharSet.mPool = NULL;
        mCharSet.mLastRange = (nn::ngc::RegexRange*)&mCharSet;
        mCharSet.mFirstRange = (nn::ngc::RegexRange*)&mCharSet;
    }
}

// The list stands as a node in its own ring; the new node is the last one, or NULL if there is no memory left.
void nn::ngc::addRegexNfaTransition(nn::ngc::RegexNfaTransitionNode** node, nn::ngc::RegexNfaTransitionList* transitions)
{
    void* newNode = transitions->mPool->alloc(2);
    if (!newNode) {
        *node = (nn::ngc::RegexNfaTransitionNode*)newNode;
    } else {
        if ((s32)((u8*)newNode + 0x8) != 0) new ((u8*)newNode + 0x8) nn::ngc::RegexNfaTransition();
        field<s32>(newNode, 0x0) = (s32)transitions->mLast;
        field<s32>(newNode, 0x4) = (s32)transitions;
        transitions->mLast = (nn::ngc::RegexNfaTransitionNode*)newNode;
        field<s32>(field<s32>(newNode, 0x0), 0x4) = (s32)newNode;
        *node = (nn::ngc::RegexNfaTransitionNode*)newNode;
    }
}
