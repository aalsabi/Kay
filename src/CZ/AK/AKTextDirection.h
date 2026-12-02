#ifndef CZ_AKTEXTDIRECTION_H
#define CZ_AKTEXTDIRECTION_H

#include <string>

/**
 * Base direction of a run of UTF-8 text, from the first strong character (the "first strong"
 * rule of UAX #9, P2/P3). Header-only and free of Kay/Skia dependencies.
 *
 * This is an approximation by Unicode ranges: letters of Hebrew, Arabic, Syriac, Thaana, NKo,
 * Samaritan and Mandaic (and the Hebrew/Arabic presentation forms) are strong RTL; Latin, Greek,
 * Cyrillic, Armenian, the Indic and South-East Asian scripts, CJK and the like are strong LTR.
 * Digits (including Arabic-Indic), punctuation, spaces, combining marks and private-use code
 * points are neutral. U+200E (LRM) and U+200F (RLM) are explicit strong marks.
 *
 * TODO: replace by the Unicode bidi data (SkUnicode/ICU) once it is reliably available here.
 */
namespace CZ::AKTextDirection
{
    enum class Strong { None, LTR, RTL };

    constexpr Strong strongOf(char32_t cp) noexcept
    {
        if (cp == 0x200F)
            return Strong::RTL;

        if (cp == 0x200E)
            return Strong::LTR;

        if ((cp >= 0x05D0 && cp <= 0x05EA) || (cp >= 0x05EF && cp <= 0x05F4) || // Hebrew
            (cp >= 0x0620 && cp <= 0x064A) || (cp >= 0x066E && cp <= 0x06D5) || // Arabic letters (not the digits)
            (cp >= 0x06FA && cp <= 0x07A5) || // Arabic, Syriac, Thaana letters
            (cp >= 0x07B1 && cp <= 0x07EA) || // NKo
            (cp >= 0x0800 && cp <= 0x0858) || // Samaritan, Mandaic
            (cp >= 0x0860 && cp <= 0x08C9) || // Syriac supplement, Arabic extended
            (cp >= 0xFB1D && cp <= 0xFB4F) || // Hebrew presentation forms
            (cp >= 0xFB50 && cp <= 0xFDFB) || // Arabic presentation forms A
            (cp >= 0xFE70 && cp <= 0xFEFC))   // Arabic presentation forms B
            return Strong::RTL;

        if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z') ||
            cp == 0xAA || cp == 0xB5 || cp == 0xBA ||
            (cp >= 0xC0 && cp <= 0x2B8 && cp != 0xD7 && cp != 0xF7) || // Latin
            (cp >= 0x370 && cp <= 0x58F && cp != 0x37E && cp != 0x387) || // Greek, Cyrillic, Armenian
            (cp >= 0x900 && cp <= 0x1FFF) || // Indic, South-East Asian, Georgian, Hangul Jamo, Latin/Greek extended
            (cp >= 0x2C00 && cp <= 0xDFFF) || // CJK, Hangul and others (not the private-use area)
            (cp >= 0xF900 && cp <= 0xFB1C) ||
            (cp >= 0xFF21 && cp <= 0xFF3A) || (cp >= 0xFF41 && cp <= 0xFF5A) || // Fullwidth Latin
            (cp >= 0x20000 && cp <= 0x3FFFF)) // CJK extensions
            return Strong::LTR;

        return Strong::None;
    }

    /**
     * Whether the first strong character of `utf8` is right-to-left.
     * @param fallback Returned when there is no strong character (empty or neutral-only text).
     */
    inline bool firstStrongIsRTL(const std::string &utf8, bool fallback) noexcept
    {
        const size_t n { utf8.size() };

        for (size_t i = 0; i < n;)
        {
            const unsigned char c { static_cast<unsigned char>(utf8[i]) };
            const auto cont = [&](size_t k) noexcept { return (static_cast<unsigned char>(utf8[i + k]) & 0xC0) == 0x80; };
            char32_t cp { 0 };
            size_t len { 1 };

            if (c < 0x80)
            {
                cp = c;
            }
            else if ((c & 0xE0) == 0xC0 && i + 1 < n && cont(1))
            {
                cp = (char32_t(c & 0x1F) << 6) | (utf8[i + 1] & 0x3F);
                len = 2;
            }
            else if ((c & 0xF0) == 0xE0 && i + 2 < n && cont(1) && cont(2))
            {
                cp = (char32_t(c & 0x0F) << 12) | (char32_t(utf8[i + 1] & 0x3F) << 6) | (utf8[i + 2] & 0x3F);
                len = 3;
            }
            else if ((c & 0xF8) == 0xF0 && i + 3 < n && cont(1) && cont(2) && cont(3))
            {
                cp = (char32_t(c & 0x07) << 18) | (char32_t(utf8[i + 1] & 0x3F) << 12) |
                     (char32_t(utf8[i + 2] & 0x3F) << 6) | (utf8[i + 3] & 0x3F);
                len = 4;
            }
            else
            {
                // Stray continuation byte, invalid lead byte or truncated/malformed sequence: skip one byte
                i++;
                continue;
            }

            i += len;

            switch (strongOf(cp))
            {
            case Strong::RTL: return true;
            case Strong::LTR: return false;
            default: break;
            }
        }

        return fallback;
    }
}

#endif // CZ_AKTEXTDIRECTION_H
