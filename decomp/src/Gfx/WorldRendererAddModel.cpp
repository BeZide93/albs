#include "Gfx/WorldRendererAddModel.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void WorldRenderer::addModel(ActorModel* model)
{
    sead::ListNode* listNode = model ? &model->unk10 : NULL;
    s32 v = field<s32>(listNode, 0xC);
    if (v != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(v, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mActorModels;
    ((sead::ListNode*)&mActorModels)->insertFront(listNode);
    mActorModels.mModel = (ActorModel*)((u8*)mActorModels.mModel + 0x1);
}
