#include "Library/MessageStudio.hpp"

#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void LMS_CloseMessage(LMS_Message* message)
{
    LMS_Block* blocks = message->mBlocks;
    if (blocks) LMSi_Free(blocks);
    LMSi_Free(message);
}

s32 LMS_GetAttributeNum(LMS_Project* project)
{
    s32 attributeBlock = project->mAttributeBlock;
    return attributeBlock != -1 ? project->mBlocks[attributeBlock].mData->mNum : 0;
}

s32 LMS_GetAttributeOffset(LMS_Project* project, s32 index)
{
    s32 v2;
    s32 attributeBlock = project->mAttributeBlock;
    if (attributeBlock != -1) {
        LMS_BlockData* data = project->mBlocks[attributeBlock].mData;
        if (data->mNum > index) {
            s32 v = (index << 3) + 4;
            if ((s32)((u8*)data + v) != 0) {
                v2 = field<s32>(data, v + 0x4);
                return v2;
            }
        }
    }
    v2 = -1;
    return v2;
}

s32 LMS_GetAttributeType(LMS_Project* project, s32 index)
{
    s32 v2;
    s32 attributeBlock = project->mAttributeBlock;
    if (attributeBlock != -1) {
        LMS_BlockData* data = project->mBlocks[attributeBlock].mData;
        if (data->mNum > index) {
            s32 v = (index << 3) + 4;
            if ((s32)((u8*)data + v) != 0) {
                v2 = field<u8>(data, v);
                return v2;
            }
        }
    }
    v2 = 0xFF;
    return v2;
}

// -11 if the style has none; the font index does the same.
s32 LMS_GetStyleBaseColorIndex(LMS_Project* project, s32 index)
{
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LMS_BlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 v = (index << 4) + 4;
            if ((s32)((u8*)data + v) != 0) {
                s32 v2 = field<s32>(data, v + 0xC);
                if (v2 == -1) v2 = -0xB;
                return v2;
            }
        }
    }
    return -1;
}
