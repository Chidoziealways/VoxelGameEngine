//
// Created by Hanzo on 6/2/2026.
//

export module vgclient.gui.Widget;

import vgclient.gui.GuiRenderer;

namespace gui {
    export class Widget {
    public:
        virtual void render(GuiRenderer* renderer) = 0;
    };
}