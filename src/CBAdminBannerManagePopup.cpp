#include "CBAdminBannerManagePopup.hpp"
#include <dankmeme.argon/argon.hpp>
#include "Geode/ui/General.hpp"
#include "include/CBConstant.hpp"
#include "CBPendingBannerReasonPopup.hpp"
#include <Geode/ui/ProcessPopup.hpp>
#include <Geode/utils/web.hpp>

CBAdminBannerManagePopup* CBAdminBannerManagePopup::create(matjson::Value const& bannerData) {
    auto ret = new CBAdminBannerManagePopup();
    if (ret && ret->init(bannerData)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CBAdminBannerManagePopup::init(matjson::Value const& bannerData) {
    if (!Popup::init(350.f, 240.f, "GJ_square02.png")) return false;

    m_bannerData = bannerData;
    this->setTitle("Manage Banner");
    addSideArt(m_mainLayer, SideArt::All, SideArtStyle::PopupBlue);

    std::string name = m_bannerData["name"].asString().unwrapOr("Unknown");
    std::string desc = m_bannerData["description"].asString().unwrapOr("");
    int price = m_bannerData["price"].asInt().unwrapOr(0);
    bool isLimited = m_bannerData["isLimited"].asBool().unwrapOr(false);
    int amount = m_bannerData["amount"].asInt().unwrapOr(0);
    int totalBought = m_bannerData["totalBought"].asInt().unwrapOr(0);

    auto menu = CCMenu::create();
    menu->setPosition({m_mainLayer->getContentSize().width / 2, m_mainLayer->getContentSize().height / 2});
    m_mainLayer->addChild(menu);

    float startY = 80.f;
    float gap = 45.f;

    // Name
    m_nameInput = TextInput::create(130.f, "Banner Name");
    m_nameInput->setPosition({-85.f, startY - 20.f});
    m_nameInput->setString(name);
    m_nameInput->setCommonFilter(CommonFilter::Name);
    m_nameInput->setLabel("Banner Name");
    m_nameInput->getCaptionLabel()->setFont("goldFont.fnt");
    menu->addChild(m_nameInput);

    // Description
    m_descInput = TextInput::createMultiline({300.f, 70.f}, "Description", "chatFont.fnt");
    m_descInput->setPosition({0, startY - gap - 45.f});
    m_descInput->setString(desc);
    m_descInput->setCommonFilter(CommonFilter::Any);
    m_descInput->setLabel("Banner Description");
    m_descInput->getCaptionLabel()->setFont("goldFont.fnt");
    menu->addChild(m_descInput);

    // Price
    m_priceInput = TextInput::create(75.f, "Price");
    m_priceInput->setCommonFilter(CommonFilter::Int);
    m_priceInput->setLabel("Price");
    m_priceInput->getCaptionLabel()->setFont("goldFont.fnt");
    m_priceInput->setString(numToString(price));

    auto priceRow = CCMenu::create();
    priceRow->setContentSize({160.f, 30.f});
    priceRow->setLayout(RowLayout::create()->setGap(10.f)->setAutoScale(false)->setAxisAlignment(AxisAlignment::Start));
    priceRow->addChild(m_priceInput);

    if (isLimited) {
        m_amountInput = TextInput::create(75.f, "Amount");
        m_amountInput->setCommonFilter(CommonFilter::Int);
        m_amountInput->setLabel("Amount");
        m_amountInput->getCaptionLabel()->setFont("goldFont.fnt");
        m_amountInput->setString(numToString(amount));
        priceRow->addChild(m_amountInput);
    }
    priceRow->updateLayout();
    priceRow->setPosition({70.f, startY - 20.f});
    menu->addChild(priceRow);

    // Amount info
    std::string amountText = fmt::format("Bought: {}", totalBought);
    if (isLimited) {
        amountText += fmt::format(" / Left: {}", amount - totalBought);
    }
    auto amountLabel = Label::create(amountText.c_str(), "chatFont.fnt");
    amountLabel->setPosition({0, startY - gap * 3 - 5.f});
    amountLabel->setColor(ccWHITE);
    menu->addChild(amountLabel);

    // Buttons Menu
    auto btnMenu = CCMenu::create();
    btnMenu->setPosition({m_mainLayer->getContentSize().width / 2, 25.f});
    btnMenu->setLayout(RowLayout::create()->setGap(15.f)->setAxisAlignment(AxisAlignment::Center));
    m_mainLayer->addChild(btnMenu);

    // Save Button
    auto saveBtn = Button::createWithNode(ButtonSprite::create("Save", "goldFont.fnt", "GJ_button_01.png"), [this](Button* sender) { this->onSave(sender); });
    btnMenu->addChild(saveBtn);

    // Delete Button
    auto deleteBtn = Button::createWithNode(ButtonSprite::create("Delete", "goldFont.fnt", "GJ_button_06.png"), [this](Button* sender) { this->onDelete(sender); });
    btnMenu->addChild(deleteBtn);

    btnMenu->updateLayout();

    return true;
}

void CBAdminBannerManagePopup::onSave(CCObject*) {
    if (!numFromString<int>(m_priceInput->getString())) {
        Notification::create("Invalid price.", NotificationIcon::Error)->show();
        return;
    }
    Ref<CBAdminBannerManagePopup> self = this;
    CBPendingBannerReasonPopup::create(
        {.title = "Update Banner", .label = "Reason for Change:", .buttonText = "Save", .requireReason = true},
        [self](std::string const& reason) { self->submitSave(reason); })
        ->show();
}

void CBAdminBannerManagePopup::submitSave(std::string const& reason) {
    int bannerId = m_bannerData["id"].asInt().unwrapOr(0);
    std::string newName = m_nameInput->getString();
    std::string newDesc = m_descInput->getString();
    std::string priceStr = m_priceInput->getString();
    int newPrice = numFromString<int>(priceStr).unwrapOr(0);
    bool hasAmount = m_amountInput != nullptr;
    int newAmount = hasAmount ? numFromString<int>(m_amountInput->getString()).unwrapOr(0) : 0;

    auto accountId = argon::getGameAccountData().accountId;
    Ref<CBAdminBannerManagePopup> retainedSelf = this;

    Ref<ProcessPopup> popup = ProcessPopup::create("Saving changes...");
    popup->show();

    arc::spawn([retainedSelf, bannerId, accountId, newName, newDesc, newPrice, hasAmount, newAmount, reason, popup]() -> arc::Future<> {
        auto authResult = co_await comment::argonToken();
        if (authResult.empty()) {
            queueInMainThread([popup] {
                if (popup && popup->getParent()) {
                    popup->setFailure("Authentication failed.");
                }
            });
            co_return;
        }
        auto authToken = std::move(authResult);

        auto req = utils::web::WebRequest();
        auto body = matjson::makeObject({
            {"accountId", accountId},
            {"argonToken", authToken},
            {"bannerId", bannerId},
            {"price", newPrice},
            {"name", newName},
            {"description", newDesc},
            {"reason", reason}
        });
        if (hasAmount) {
            body["amount"] = newAmount;
        }

        auto res = co_await req.bodyJSON(body).post(fmt::format("{}/admin/updateBannerDetails", comment::baseUrl));
        bool ok = res.ok();

        queueInMainThread([retainedSelf, popup, ok] {
            if (popup && popup->getParent()) {
                if (ok) {
                    popup->setSuccess("Banner updated!");
                } else {
                    popup->setFailure("Failed to update banner.");
                }
            }
            if (ok && retainedSelf && retainedSelf->getParent()) {
                retainedSelf->onClose(nullptr);
            }
        });
        co_return;
    });
}

void CBAdminBannerManagePopup::onDelete(CCObject*) {
    Ref<CBAdminBannerManagePopup> self = this;
    CBPendingBannerReasonPopup::create(
        {.title = "Delete Banner", .label = "Reason for Deletion:", .buttonText = "Delete", .buttonSprite = "GJ_button_06.png", .requireReason = true},
        [self](std::string const& reason) { self->submitDelete(reason); })
        ->show();
}

void CBAdminBannerManagePopup::submitDelete(std::string const& reason) {
    int bannerId = m_bannerData["id"].asInt().unwrapOr(0);
    auto accountId = argon::getGameAccountData().accountId;
    Ref<CBAdminBannerManagePopup> retainedSelf = this;

    Ref<ProcessPopup> popup = ProcessPopup::create("Deleting banner...");
    popup->show();

    arc::spawn([retainedSelf, bannerId, accountId, reason, popup]() -> arc::Future<> {
        auto authResult = co_await comment::argonToken();
        if (authResult.empty()) {
            queueInMainThread([popup] {
                if (popup && popup->getParent()) {
                    popup->setFailure("Authentication failed.");
                }
            });
            co_return;
        }
        auto authToken = std::move(authResult);

        auto req = utils::web::WebRequest();
        auto body = matjson::makeObject({
            {"accountId", accountId},
            {"argonToken", authToken},
            {"bannerId", bannerId},
            {"reason", reason}
        });
        auto res = co_await req.bodyJSON(body).post(fmt::format("{}/admin/deleteBanner", comment::baseUrl));
        bool ok = res.ok();

        queueInMainThread([retainedSelf, popup, ok] {
            if (popup && popup->getParent()) {
                if (ok) {
                    popup->setSuccess("Banner deleted!");
                } else {
                    popup->setFailure("Failed to delete banner.");
                }
            }
            if (ok && retainedSelf && retainedSelf->getParent()) {
                retainedSelf->onClose(nullptr);
            }
        });
        co_return;
    });
}
