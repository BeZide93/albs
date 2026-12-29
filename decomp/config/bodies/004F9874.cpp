s32 playReflectSound(s32 attackKind, Actor* actor, s32 isThrown)
{
    return playReflectSound(attackKind, actor, &actor->mPosition, isThrown);
}
