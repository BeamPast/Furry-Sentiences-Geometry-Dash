#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/modify/TextArea.hpp>
#include "uwu.hpp"

using namespace geode::prelude;

// TextArea (popups, dialogue) builds its own labels line by line,
// so the label hook must stay out of the way while it does.
static int s_inTextArea = 0;

class $modify(UwUTextArea, TextArea) {
    void setString(gd::string text) {
        std::string result = uwuify(std::string(text), true);
        ++s_inTextArea;
        TextArea::setString(result);
        --s_inTextArea;
    }
};

class $modify(UwULabel, CCLabelBMFont) {
    void setString(char const* text, bool update) {
        if (!text || s_inTextArea > 0) {
            return CCLabelBMFont::setString(text, update);
        }
        std::string result = uwuify(text);
        CCLabelBMFont::setString(result.c_str(), update);
    }
};
