#pragma once
#include "SubWidget.hpp"
#include <functional>
#include <string>
#include <vector>
class FontEngine;

/** Shows the name of a preset, with arrows to the one before and after it. A click on the name opens the list. */
class PresetMenu : public SubWidget {
public:
    PresetMenu(FontEngine &fe, std::vector<std::string> names, unsigned width, Widget *group);

    /** -1 for none */
    void setCurrent(int index);

    bool onMouse(const MouseEvent &event) override;
    bool onMotion(const MotionEvent &event) override;
    bool onScroll(const ScrollEvent &event) override;
    void onDisplay() override;

    std::function<void(unsigned)> ChosenCallback;

private:
    enum { BarHeight = 16, RowHeight = 11, ListTop = BarHeight + 2, ArrowWidth = 16 };

    void setOpen(bool open);
    void choose(int index);
    int rowAt(double x, double y) const;

private:
    FontEngine &fFontEngine;
    std::vector<std::string> fNames;
    int fCurrent = -1;
    int fHovered = -1;
    bool fIsOpen = false;
};
