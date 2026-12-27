#include "Cairo++.h"

void cairo_set_source_rgba8(cairo_t *cr, ColorRGBA8 c)
{
    double k = 1.0 / 0xff;
    cairo_set_source_rgba(cr, c.r * k, c.g * k, c.b * k, c.a * k);
}
