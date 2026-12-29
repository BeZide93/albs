#include "Actor/Npc/NpcAttention.hpp"

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void NpcAttention::calc()
{

}

NpcAttention::~NpcAttention()
{

}

s32 NpcAttention::getTalkPosition(sead::Vector3f* out)
{
    NpcAttention* self = this;
    if (out) {
        out->x = self->mPosition.x;
        f32 y = self->mPosition.y;
        out->y = y;
        self = (NpcAttention*)bits(self->mPosition.z);
        out->z = flt((s32)self);
        out->y = y + 1.0f;
    }
    return (s32)self;
}
