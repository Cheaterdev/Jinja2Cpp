#ifndef JINJA2CPP_SRC_STRING_ALGORITHMS_H
#define JINJA2CPP_SRC_STRING_ALGORITHMS_H

#include <algorithm>
#include <locale>

namespace jinja2
{
namespace strings
{
// Character classification and case folding use the global locale.

struct IsSpace
{
    std::locale loc;
    template<typename CharT>
    bool operator()(CharT ch) const { return std::isspace(ch, loc); }
};

struct IsAlpha
{
    std::locale loc;
    template<typename CharT>
    bool operator()(CharT ch) const { return std::isalpha(ch, loc); }
};

struct IsAlnum
{
    std::locale loc;
    template<typename CharT>
    bool operator()(CharT ch) const { return std::isalnum(ch, loc); }
};

template<typename Str1, typename Str2>
bool IEquals(const Str1& left, const Str2& right)
{
    std::locale loc;
    return std::equal(left.begin(), left.end(), right.begin(), right.end(), [&loc](auto l, auto r) {
        return std::toupper(l, loc) == std::toupper(r, loc);
    });
}

template<typename Str1, typename Str2>
bool ILess(const Str1& left, const Str2& right)
{
    std::locale loc;
    return std::lexicographical_compare(left.begin(), left.end(), right.begin(), right.end(), [&loc](auto l, auto r) {
        return std::toupper(l, loc) < std::toupper(r, loc);
    });
}

template<typename Str>
void TrimRight(Str& str)
{
    IsSpace isSpace;
    auto end = str.end();
    while (end != str.begin() && isSpace(*(end - 1)))
        --end;
    str.erase(end, str.end());
}

// Trims both ends and reduces every inner run of spaces to its first character.
template<typename Str>
void TrimAll(Str& str)
{
    IsSpace isSpace;
    TrimRight(str);
    auto out = str.begin();
    bool inSpaces = true;
    for (auto ch : str)
    {
        const bool space = isSpace(ch);
        if (!space || !inSpaces)
            *out++ = ch;
        inSpaces = space;
    }
    str.erase(out, str.end());
}

// Both replace functions leave the string untouched when `what` is empty.
template<typename Str>
void ReplaceFirst(Str& str, const Str& what, const Str& with)
{
    if (what.empty())
        return;
    const auto pos = str.find(what);
    if (pos != Str::npos)
        str.replace(pos, what.size(), with);
}

template<typename Str>
void ReplaceAll(Str& str, const Str& what, const Str& with)
{
    if (what.empty())
        return;
    for (auto pos = str.find(what); pos != Str::npos; pos = str.find(what, pos + with.size()))
        str.replace(pos, what.size(), with);
}
} // namespace strings
} // namespace jinja2

#endif // JINJA2CPP_SRC_STRING_ALGORITHMS_H
