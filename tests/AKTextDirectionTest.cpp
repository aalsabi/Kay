#include <CZ/AK/AKTextDirection.h>
#include <cstdio>
using CZ::AKTextDirection::firstStrongIsRTL;
static int fails = 0;
#define T(str, fb, expect) do { bool r = firstStrongIsRTL(str, fb); if (r != (expect)) { printf("FAIL: %s (fallback %d) -> %d, expected %d\n", #str, fb, r, (int)(expect)); fails++; } } while (0)
int main() {
    T("Settings", true, false);
    T("الإعدادات", false, true);
    T("(الإعدادات) [اختبار] ٢٠٢٦ و 2026", false, true);
    T("شبكة Wi-Fi رقم 5G", false, true);
    T("Wi-Fi شبكة", true, false);
    T("مُحَمَّد", false, true);
    T("لا", false, true);
    T("שלום", false, true);
    T("日本語", true, false);
    T("٢٠٢٦", false, false);   // Arabic-Indic digits are neutral -> fallback
    T("٢٠٢٦", true, true);
    T("2026", false, false);
    T("2026", true, true);
    T("", true, true);
    T("   ... ", false, false);
    T("😀", true, true);
    T("😀 abc", true, false);
    T("😀 مرحبا", false, true);
    T("\xff\xd8" "abc", true, false);
    T("\xd8", false, false);   // truncated sequence only -> fallback
    T("\xd8" "abc", true, false);  // malformed lead byte then Latin
    T("\xe2\x80\x8f" "abc", false, true);  // RLM first
    T("\xe2\x80\x8e" "مرحبا", true, false); // LRM first
    T("\xef\xbb\xbf" "abc", true, false); // BOM is neutral, then Latin
    T("\xef\xbb\xbf", true, true);   // BOM only -> fallback
    T("\xef\xbb\xbc", false, true);  // U+FEFC Arabic ligature -> RTL
    T("ﻻ", false, true); // presentation form lam-alef
    printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    return fails != 0;
}
