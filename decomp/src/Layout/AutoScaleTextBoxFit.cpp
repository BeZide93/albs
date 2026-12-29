#include "Layout/AutoScaleTextBoxFit.hpp"

#include "Layout/AutoScaleTextBox.hpp"

void GameTextBox::fitText(TextSpan* text)
{
    if (!mAutoScale) return;
    scaleText(text);
}
