#pragma once


class ContactInfo;

// 0x4 bytes, as far as is known
class PlayerStateSwordWallFilter
{
public:
    virtual bool isWall(ContactInfo* contact); // 004377EC v00

};
