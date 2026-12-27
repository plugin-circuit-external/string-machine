#include "PresetMenu.hpp"
#include "ui/FontEngine.h"
#include "Cairo.hpp"

PresetMenu::PresetMenu(FontEngine &fe, std::vector<std::string> names, unsigned width, Widget *group)
    : SubWidget(group), fFontEngine(fe), fNames(std::move(names))
{
    setSize(width, BarHeight);
}

void PresetMenu::setCurrent(int index)
{
    if (fCurrent == index)
        return;

    fCurrent = index;
    repaint();
}

void PresetMenu::setOpen(bool open)
{
    fIsOpen = open;
    fHovered = -1;
    setHeight(open ? ListTop + RowHeight * fNames.size() + 2 : BarHeight);
    getTopLevelWidget()->repaint();
}

void PresetMenu::choose(int index)
{
    if (index >= 0 && index < (int)fNames.size() && ChosenCallback)
        ChosenCallback(index);
}

int PresetMenu::rowAt(double x, double y) const
{
    if (!fIsOpen || x < 0 || x >= getWidth() || y < ListTop + 1)
        return -1;

    const int row = (int)((y - ListTop - 1) / RowHeight);
    return row < (int)fNames.size() ? row : -1;
}

bool PresetMenu::onMouse(const MouseEvent &event)
{
    if (!event.press || event.button != 1)
        return false;

    const double x = event.pos.getX();
    const double y = event.pos.getY();
    const double w = getWidth();

    if (!contains(event.pos)) {
        if (!fIsOpen)
            return false;
        setOpen(false);
        return true;
    }

    if (y < BarHeight) {
        if (x < ArrowWidth)
            choose(fCurrent < 0 ? (int)fNames.size() - 1 : fCurrent - 1);
        else if (x >= w - ArrowWidth)
            choose(fCurrent + 1);
        else
            setOpen(!fIsOpen);
        return true;
    }

    const int row = rowAt(x, y);
    if (row >= 0) {
        setOpen(false);
        choose(row);
    }
    return true;
}

bool PresetMenu::onMotion(const MotionEvent &event)
{
    const int row = rowAt(event.pos.getX(), event.pos.getY());
    if (row != fHovered) {
        fHovered = row;
        repaint();
    }
    return fIsOpen && contains(event.pos);
}

bool PresetMenu::onScroll(const ScrollEvent &event)
{
    return fIsOpen && contains(event.pos); // not to the knobs below
}

void PresetMenu::onDisplay()
{
    WidgetDrawing cr(*this);

    const double w = getWidth();
    const ColorRGBA8 white{0xff, 0xff, 0xff, 0xff};
    const ColorRGBA8 dark{0x2e, 0x34, 0x35, 0xff};

    Font font;
    font.size = 10.0;
    font.color = white;

    cairo_rectangle(cr, 0, 0, w, BarHeight);
    cairo_set_source_rgba8(cr, {0x00, 0x00, 0x00, 0xff});
    cairo_fill(cr);

    const double middle = 0.5 * BarHeight;
    cairo_set_source_rgba8(cr, white);
    cairo_move_to(cr, 5, middle);
    cairo_line_to(cr, 10, middle - 4);
    cairo_line_to(cr, 10, middle + 4);
    cairo_close_path(cr);
    cairo_fill(cr);
    cairo_move_to(cr, w - 5, middle);
    cairo_line_to(cr, w - 10, middle + 4);
    cairo_line_to(cr, w - 10, middle - 4);
    cairo_close_path(cr);
    cairo_fill(cr);

    const std::string title = fCurrent < 0 ? "Presets" : fNames[fCurrent];
    fFontEngine.drawInBox(cr, title.c_str(), font, RectF(0, 1, w, BarHeight), FontEngine::AlignCenter);

    if (!fIsOpen)
        return;

    cairo_rectangle(cr, 0, ListTop, w, getHeight() - ListTop);
    cairo_set_source_rgba8(cr, {0x00, 0x00, 0x00, 0xff});
    cairo_fill(cr);

    for (int i = 0; i < (int)fNames.size(); ++i) {
        const RectF row(0, ListTop + 1 + i * RowHeight, w, RowHeight);
        if (i == fHovered || i == fCurrent) {
            cairo_rectangle(cr, row);
            cairo_set_source_rgba8(cr, i == fHovered ? ColorRGBA8{0xc1, 0x7d, 0x11, 0xff} : dark);
            cairo_fill(cr);
        }
        fFontEngine.drawInBox(cr, fNames[i].c_str(), font, row.off_by({8, 1}), FontEngine::AlignLeft|FontEngine::AlignInside);
    }
}
