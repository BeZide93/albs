#pragma once


class ShadowLinkList;
class StaffrollShadowLinksDisposer;
namespace sead { class Heap; }

void createStaffrollShadowLinks(sead::Heap* heap); // 002615BC

extern ShadowLinkList* sStaffrollShadowLinks;
extern StaffrollShadowLinksDisposer* sStaffrollShadowLinksDisposer;
extern const char* sStaffrollBgmName;
