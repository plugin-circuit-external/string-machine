// In the place of DGL's Cairo.hpp
#pragma once
#include "NanoVG.hpp"
#include <cairo/cairo.h>
#include <vector>

/** One for the whole editor. The window's GL context has to be current. */
DGL::NanoVG &cairoNanoVG();

struct cairo_t {
    DGL::NanoVG &vg;
    double width, height; // of the widget

    // Kept here: once NanoVG has drawn a path, it ignores what is added to it
    enum Command { MoveTo, LineTo, Arc, Rectangle, Close };
    struct Step { Command command; double a, b, c, d, e; };
    std::vector<Step> path = {};
};

/** Draws on a widget as long as it exists: make one in onDisplay() */
class WidgetDrawing {
public:
    explicit WidgetDrawing(DGL::Widget &widget);
    ~WidgetDrawing();
    operator cairo_t *() { return &fContext; }

private:
    cairo_t fContext;
    DISTRHO_DECLARE_NON_COPYABLE(WidgetDrawing)
};
