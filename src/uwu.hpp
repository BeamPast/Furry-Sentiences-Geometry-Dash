#pragma once
#include <cctype>
#include <functional>
#include <string>
#include <string_view>

// Adds a face after each sentence. With finishLast, text that has
// no closing punctuation gets one at the very end too.
inline std::string uwuify(std::string_view in, bool finishLast = false) {
    static constexpr std::string_view faces[] = {"UwU", "OwO", ":3"};
    // Picked from the text itself, so refreshed labels don't flicker.
    size_t seed = std::hash<std::string_view>{}(in);
    auto space = [](char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; };
    auto punct = [](char c) { return c == '.' || c == '!' || c == '?'; };
    auto hasFace = [&](size_t i) {
        while (i < in.size() && space(in[i])) ++i;
        for (auto f : faces)
            if (in.substr(i).starts_with(f)) return true;
        return false;
    };

    std::string out;
    bool pending = false; // words that haven't received a face yet
    size_t i = 0;
    while (i < in.size()) {
        bool isFace = false;
        for (auto f : faces) {
            if (in.substr(i).starts_with(f)) {
                out += f;
                i += f.size();
                pending = false;
                isFace = true;
                break;
            }
        }
        if (isFace) continue;

        char c = in[i++];
        out += c;
        if (std::isalpha(static_cast<unsigned char>(c))) pending = true;
        if (!punct(c)) continue;

        while (i < in.size() && punct(in[i])) out += in[i++];
        // keep GD colour/delay tags such as </c> attached to the sentence
        while (i < in.size() && in[i] == '<') {
            size_t end = in.find('>', i);
            if (end == std::string_view::npos) break;
            out += in.substr(i, end - i + 1);
            i = end + 1;
        }
        bool boundary = i == in.size() || space(in[i]);
        if (boundary && pending && !hasFace(i)) {
            out += ' ';
            out += faces[seed++ % 3];
        }
        if (boundary) pending = false;
    }
    if (finishLast && pending) {
        out += ' ';
        out += faces[seed % 3];
    }
    return out;
}
