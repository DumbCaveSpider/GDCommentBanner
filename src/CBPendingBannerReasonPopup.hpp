#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <functional>

using namespace geode::prelude;

class CBAdminPanelLayer;

class CBPendingBannerReasonPopup : public Popup {
public:
    using ConfirmCallback = std::function<void(std::string const& reason)>;

    struct Options {
        std::string title;
        std::string label;
        std::string buttonText;
        std::string buttonSprite = "GJ_button_01.png";
        // when set, the popup refuses to confirm with an empty reason
        bool requireReason = false;
    };

    static CBPendingBannerReasonPopup* create(int bannerId, bool isReject, CBAdminPanelLayer* adminPanel);
    static CBPendingBannerReasonPopup* create(Options const& options, ConfirmCallback callback);

protected:
    Options m_options;
    ConfirmCallback m_callback;
    TextInput* m_reasonInput = nullptr;

    bool init(Options const& options, ConfirmCallback callback);
    void onConfirm(cocos2d::CCObject* sender);
};
