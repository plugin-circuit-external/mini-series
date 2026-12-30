/*
 * The about picture inside the editor, for web pages: they can't open DGL's second window.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * For a full copy of the license see the LICENSE file.
 */

#pragma once

#include "Image.hpp"
#include "SubWidget.hpp"
#include "TopLevelWidget.hpp"

/**
   Used like DGL's ImageAboutWindow. The picture is in the middle; of Ping Pong Pan's, which is higher than the editor, only
   10 empty rows at the top and the bottom are missing. A click or Escape closes it.
 */
class AboutOverlay : public DGL_NAMESPACE::SubWidget
{
public:
    explicit AboutOverlay(DGL_NAMESPACE::TopLevelWidget* const parent)
        : SubWidget(parent)
    {
        setSize(DISTRHO_UI_DEFAULT_WIDTH, DISTRHO_UI_DEFAULT_HEIGHT);
        hide();
    }

    void setImage(const DGL_NAMESPACE::Image& image) { fImage = image; }

    void runAsModal()
    {
        toFront();
        show();
    }

protected:
    void onDisplay() override
    {
        fImage.drawAt(getGraphicsContext(), ((int)getWidth() - (int)fImage.getWidth()) / 2, ((int)getHeight() - (int)fImage.getHeight()) / 2);
    }

    bool onKeyboard(const KeyboardEvent& ev) override
    {
        if (isVisible() && ev.press && ev.key == DGL_NAMESPACE::kKeyEscape)
            hide();
        return isVisible();
    }

    bool onMouse(const MouseEvent& ev) override
    {
        if (ev.press)
            hide();
        return true;
    }

    bool onMotion(const MotionEvent&) override { return true; }
    bool onScroll(const ScrollEvent&) override { return true; }

private:
    DGL_NAMESPACE::Image fImage;
};
