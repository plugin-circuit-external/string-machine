#pragma once
#include "Color.h"
#include "Geometry.h"
#include "Cairo++.h"
#include <cstdint>
#include <string>

struct Font;

///
class FontEngine {
public:
    bool addFont(const char *name, const uint8_t *data, unsigned size);

    enum Align {
        AlignCenter = 0,
        AlignTop = 1,
        AlignBottom = 2,
        AlignLeft = 4,
        AlignRight = 8,
        AlignInside = 16,
        AlignTopLeft = AlignTop | AlignLeft,
        AlignTopRight = AlignTop | AlignRight,
        AlignBottomLeft = AlignBottom | AlignLeft,
        AlignBottomRight = AlignBottom | AlignRight,
    };

    void drawInBox(cairo_t *cr, const char *text, const Font &font, const Rect &box, int align);
    void drawInBox(cairo_t *cr, const char *text, const Font &font, const RectF &box, int align);
};

///
struct Font {
    std::string name = "default";
    float size = 12.0;
    ColorRGBA8 color = {0x00, 0x00, 0x00, 0xff};
    float spacing = 0.0;
    float blur = 0;
};

inline bool operator==(const Font &a, const Font &b)
{
    return a.name == b.name && a.size == b.size && a.color == b.color &&
        a.spacing == b.spacing && a.blur == b.blur;
}

inline bool operator!=(const Font &a, const Font &b)
{
    return !operator==(a, b);
}
