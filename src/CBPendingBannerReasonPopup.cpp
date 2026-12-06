#include "CBPendingBannerReasonPopup.hpp"
#include "CBAdminPanelLayer.hpp"
#include <Geode/binding/FLAlertLayer.hpp>

using namespace geode::prelude;

CBPendingBannerReasonPopup* CBPendingBannerReasonPopup::create(int bannerId, bool isReject, CBAdminPanelLayer* adminPanel) {
    Ref<CBAdminPanelLayer> panel = adminPanel;
    return create(
        Options{
            .title = isReject ? "Reject Banner" : "Approve Banner",
            .label = isReject ? "Reason for Rejection:" : "Reason for Approval:",
            .buttonText = isReject ? "Reject" : "Approve",
            .buttonSprite = isReject ? "GJ_button_06.png" : "GJ_button_01.png",
        },
        [panel, bannerId, isReject](std::string const& reason) {
            if (panel) panel->processPendingBanner(bannerId, !isReject, reason);
        });
}

CBPendingBannerReasonPopup* CBPendingBannerReasonPopup::create(Options const& options, ConfirmCallback callback) {
    auto ret = new CBPendingBannerReasonPopup();
    if (ret && ret->init(options, std::move(callback))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CBPendingBannerReasonPopup::init(Options const& options, ConfirmCallback callback) {
    if (!Popup::init(320.f, 180.f, "GJ_square02.png")) return false;

    m_options = options;
    m_callback = std::move(callback);

    this->setTitle(m_options.title.c_str());
    addSideArt(m_mainLayer, SideArt::All, SideArtStyle::PopupBlue);

    m_reasonInput = TextInput::create(260.f, "Enter reason here...");
    m_reasonInput->setCommonFilter(CommonFilter::Any);
    m_reasonInput->setLabel(m_options.label.c_str());
    m_reasonInput->getCaptionLabel()->setFont("goldFont.fnt");
    m_reasonInput->setMaxCharCount(150);
    m_mainLayer->addChildAtPosition(m_reasonInput, Anchor::Center, {0.f, 0.f});

    auto btnSpr = ButtonSprite::create(m_options.buttonText.c_str(), "goldFont.fnt", m_options.buttonSprite.c_str(), 0.8f);
    auto submitBtn = Button::createWithNode(btnSpr, [this](Button* sender) { this->onConfirm(sender); });

    m_buttonMenu->addChildAtPosition(submitBtn, Anchor::Bottom, {0.f, 25.f}, false);

    return true;
}

void CBPendingBannerReasonPopup::onConfirm(CCObject* sender) {
    std::string reason = m_reasonInput->getString();
    if (m_options.requireReason && reason.find_first_not_of(" \t\n") == std::string::npos) {
        Notification::create("Please enter a reason.", NotificationIcon::Warning)->show();
        return;
    }
    // keep the callback alive past onClose
    auto callback = m_callback;
    this->onClose(nullptr);
    if (callback) callback(reason);
}
