// RTL demo: shows the same Arabic strings with the automatic, forced-LTR and forced-RTL paragraph
// direction, in rows that mirror when the layout direction is RTL.
//
//   AK_LAYOUT_DIRECTION=rtl ./rtl-demo     (or ltr; without it the direction follows LANG/LC_*)
#include <CZ/Marco/MApp.h>
#include <CZ/Marco/Roles/MToplevel.h>
#include <CZ/AK/Nodes/AKContainer.h>
#include <CZ/AK/Nodes/AKText.h>
#include <CZ/AK/AKApp.h>
#include <CZ/XDG/XDGKit.h>
#include <cstdlib>
#include <optional>
#include <string>

using namespace CZ;

static std::shared_ptr<XDGKit> xdg;

class Window : public MToplevel
{
public:
    Window() noexcept : MToplevel()
    {
        layout().setFlexDirection(YGFlexDirectionColumn);
        layout().setWidth(760);
        layout().setHeight(560);
        layout().setPadding(YGEdgeAll, 24);
        layout().setGap(YGGutterAll, 14);
        setTitle("RTL demo");

        const auto app { AKApp::Get() };
        const bool rtl { app && app->layoutDirection() == YGDirectionRTL };
        addRow("Layout direction", rtl ? "RTL" : "LTR", AKText::Direction::LTR);

        addRow("A  auto", "الإعدادات", {});
        addRow("B  auto", "لا", {});
        addRow("C  auto", "مُحَمَّد", {});
        addRow("D  auto", "شبكة Wi-Fi رقم 5G", {});
        addRow("E  auto", "(الإعدادات) [اختبار] ٢٠٢٦ و 2026", {});
        addRow("E  forced LTR", "(الإعدادات) [اختبار] ٢٠٢٦ و 2026", AKText::Direction::LTR);
        addRow("E  forced RTL", "(الإعدادات) [اختبار] ٢٠٢٦ و 2026", AKText::Direction::RTL);
        addRow("F  auto (English)", "Settings and Wi-Fi", {});
        addRow("G  auto (digits only)", "2026", {});
    }

private:
    void addRow(const std::string &label, const std::string &text, std::optional<AKText::Direction> direction)
    {
        auto *row { new AKContainer(YGFlexDirectionRow, false, this) };
        row->layout().setGap(YGGutterAll, 16);
        row->layout().setAlignItems(YGAlignCenter);

        // The label's box keeps a fixed width so the columns line up; the label's direction is fixed
        // (LTR) because it is English, the row itself still mirrors with the layout direction
        auto *labelBox { new AKContainer(YGFlexDirectionRow, false, row) };
        labelBox->layout().setWidth(200);
        auto *labelNode { new AKText(label, labelBox) };
        labelNode->setDirection(AKText::Direction::LTR);

        auto *textNode { new AKText(text, row) };

        if (direction)
            textNode->setDirection(*direction);
    }
};

int main()
{
    setenv("CZ_CORE_LOG_LEVEL", "3", 0);
    setenv("CZ_KAY_LOG_LEVEL", "3", 0);
    setenv("CZ_MARCO_LOG_LEVEL", "3", 0);
    setenv("CZ_REAM_LOG_LEVEL", "3", 0);
    setenv("CZ_REAM_GAPI", "GL", 0);

    xdg = XDGKit::Make();
    auto app { MApp::Make() };

    if (!app)
        return 1;

    app->setAppId("org.oryxos.rtl-demo");

    Window window;
    window.setMapped(true);

    return app->run();
}
