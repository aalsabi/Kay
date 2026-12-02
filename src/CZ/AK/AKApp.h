#ifndef CZ_AKAPPLICATION_H
#define CZ_AKAPPLICATION_H

#include <CZ/AK/Input/AKPointer.h>
#include <CZ/AK/Input/AKKeyboard.h>
#include <CZ/AK/AKClipboard.h>
#include <CZ/Core/Cuarzo.h>
#include <CZ/Ream/Ream.h>
#include <CZ/skia/modules/skparagraph/include/FontCollection.h>
#include <yoga/Yoga.h>

/**
 * @brief Core application class.
 *
 * A per-process singleton providing shared services to all scenes: input state and
 * focus (pointer(), keyboard()), font services and access to the CZCore (event loop)
 * and RCore (Ream graphics) instances. Input events are typically sent to the AKApp,
 * which dispatches them to the focused AKScene (see @ref events_page "Event System").
 *
 * @ingroup AKCore
 */
class CZ::AKApp : public AKObject
{
public:
    /**
     * @brief Returns the current AKApp instance, or creates one if none exists.
     *
     * Kay requires both a CZCore and an RCore instance to function. The CZCore instance
     * handles Kay's event loop source, which is dispatched via CZCore::dispatch(). If you
     * are not using Louvre or Marco, you must create both CZCore and RCore instances manually
     * before calling this, otherwise, nullptr will be returned.
     *
     * @return A shared pointer to the AKApp, or nullptr on failure.
     */
    static std::shared_ptr<AKApp> GetOrMake() noexcept;

    /**
     * @brief Returns the current AKApp instance.
     *
     * @return A shared pointer to the AKApp, or nullptr if no instance exists.
     */
    static std::shared_ptr<AKApp> Get() noexcept;

    /**
     * @brief The CZCore instance handling the event loop.
     */
    std::shared_ptr<CZCore> core() const noexcept { return m_cuarzo; }

    /**
     * @brief The RCore (Ream) graphics context.
     */
    std::shared_ptr<RCore> ream() const noexcept { return m_ream; }

    /**
     * @brief The Skia font manager used by text nodes.
     */
    sk_sp<SkFontMgr> fontManager() const noexcept;

    /**
     * @brief The Skia font collection used by text nodes (e.g. AKText).
     */
    sk_sp<skia::textlayout::FontCollection> fontCollection() const noexcept;

    /**
     * @brief Global pointer state, focus and event history.
     */
    AKPointer &pointer() noexcept { return m_pointer; };

    /**
     * @brief Global keyboard state, focus and event history.
     */
    AKKeyboard &keyboard() noexcept;

    /**
     * @brief The system clipboard, or `nullptr` if the windowing layer doesn't provide one.
     *
     * @see setClipboard()
     */
    AKClipboard *clipboard() const noexcept { return m_clipboard.get(); }

    /**
     * @brief Sets the clipboard implementation (called by the windowing layer, e.g. Marco).
     */
    void setClipboard(std::shared_ptr<AKClipboard> clipboard) noexcept { m_clipboard = std::move(clipboard); }

    /**
     * @brief The direction in which layouts flow: YGDirectionLTR or YGDirectionRTL.
     *
     * Taken at startup from SystemLayoutDirection(). It is the owner direction of every root
     * layout, so an RTL app mirrors flex rows (and Start/End edges) unless a node sets its own
     * with AKLayout::setDirection(). Neutral text (digits, punctuation) also follows it.
     *
     * @note Set it before the first AKScene::render(): changing it later doesn't re-layout
     *       scenes that already exist.
     */
    YGDirection layoutDirection() const noexcept { return m_layoutDirection; }

    /** @brief Sets layoutDirection(). Anything other than YGDirectionRTL means YGDirectionLTR. */
    void setLayoutDirection(YGDirection direction) noexcept { m_layoutDirection = direction == YGDirectionRTL ? YGDirectionRTL : YGDirectionLTR; }

    /**
     * @brief The layout direction implied by the environment.
     *
     * AK_LAYOUT_DIRECTION=rtl|ltr overrides everything (handy for testing). Otherwise the language
     * of LC_ALL, LC_MESSAGES or LANG (the first one that is set) decides: Arabic, Hebrew, Persian,
     * Urdu, Pashto, Sindhi, Uyghur, Yiddish, Divehi and Central Kurdish are RTL, everything else LTR.
     */
    static YGDirection SystemLayoutDirection() noexcept;
protected:
    bool event(const CZEvent &event) noexcept override;
private:
    friend class AKScene;
    friend class AKAnimation;
    AKApp(std::shared_ptr<CZCore> cuarzo, std::shared_ptr<RCore> ream) noexcept;
    void setKeyboard(AKKeyboard *keyboard) noexcept;
    std::shared_ptr<CZCore> m_cuarzo;
    std::shared_ptr<RCore> m_ream;
    AKPointer m_pointer;
    std::unique_ptr<AKKeyboard> m_keyboard;
    sk_sp<SkFontMgr> m_fontManager;
    sk_sp<skia::textlayout::FontCollection> m_fontCollection;
    std::shared_ptr<AKClipboard> m_clipboard;
    YGDirection m_layoutDirection { YGDirectionLTR };
};

#endif // CZ_AKAPPLICATION_H
