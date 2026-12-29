#include "Menu/ItemMenuGuideToSlider.hpp"

#include "Hud/LifeGaugeParts.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemGuide.hpp"
#include "Menu/ItemGuideMask.hpp"
#include "Menu/ItemGuideMode.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/ItemSliderTypes.hpp"

void ItemMenu::guideToSlider()
{
    sead::Vector2f position;
    ItemGuide* guideY = mGuideY;
    if (guideY && guideY->mMode != cItemGuideMode_Button) {
        nw::lyt::Pane* rootPane = mSlider->mLayout->mLayout->mRootPane;
        position.x = rootPane->mGlobalMtx.m[0][3];
        position.y = rootPane->mGlobalMtx.m[1][3];
        mGuideY->setMode(cItemGuideMode_Slider, &position);
    }
    ItemGuide* guideX = mGuideX;
    if (guideX) guideX->mMode = cItemGuideMode_None;
    ItemGuideMask* guideMask = mGuideMask;
    if (guideMask) guideMask->mMode = 4;
}
