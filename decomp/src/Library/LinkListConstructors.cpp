#include "Library/LinkListConstructors.hpp"


void nw::snd::internal::driver::constructFxList(nw::ut::internal::LinkListImpl* list)
{
    list->mNode.mNext = &list->mNode;
    list->mCount = 0;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructSoundList(nw::ut::internal::LinkListImpl* list)
{
    list->mNode.mNext = &list->mNode;
    list->mCount = 0;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructStreamSoundList(nw::ut::internal::LinkListImpl* list)
{
    list->mNode.mNext = &list->mNode;
    list->mCount = 0;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructSequenceSoundList(nw::ut::internal::LinkListImpl* list)
{
    list->mNode.mNext = &list->mNode;
    list->mCount = 0;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::internal::constructTaskList(nw::ut::internal::LinkListImpl* list)
{
    list->mNode.mNext = &list->mNode;
    list->mCount = 0;
    list->mNode.mPrev = &list->mNode;
}

void nw::snd::constructWaveSoundList(nw::ut::internal::LinkListImpl* list)
{
    list->mNode.mNext = &list->mNode;
    list->mCount = 0;
    list->mNode.mPrev = &list->mNode;
}
