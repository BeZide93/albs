#pragma once


class CommandWriter;
class H3dMaterialState;

// What a hook gets to change a material while its commands are written.
// 0x8 bytes, as far as is known
class MaterialHookArg
{
public:
    CommandWriter* mWriter; // 0
    H3dMaterialState* mState; // 4
};
