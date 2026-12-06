#include "CBAdminSortUser.hpp"
#include "CBAdminPanelLayer.hpp"
#include "include/CBConstant.hpp"
#include <Geode/ui/Label.hpp>
#include <array>

using namespace geode::prelude;

// order matches CBAdminPanelLayer::getUserRole()
constexpr std::array kRoleNames = {"All", "Members", "Supporter", "Staff", "Admin"};

constexpr float kRowWidth = 90.f;

CBAdminSortUser* CBAdminSortUser::create(CBAdminPanelLayer* adminPanel) {
    auto ret = new CBAdminSortUser();
    if (ret && ret->init(adminPanel)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CBAdminSortUser::init(CBAdminPanelLayer* adminPanel) {
    if (!adminPanel) return false;
    m_adminPanel = adminPanel;

    if (!Popup::init(180.f, 220.f, "GJ_square02.png")) return false;
    addSideArt(m_mainLayer, SideArt::All, SideArtStyle::PopupBlue, false);
    this->setTitle("Sort Users");

    auto header = Label::create("Role", "goldFont.fnt");
    header->setScale(0.5f);
    m_mainLayer->addChildAtPosition(header, Anchor::Center, {0.f, 70.f}, false);

    auto roleMenu = comment::createToggleMenu(kRowWidth, kRoleNames.size());
    int current = adminPanel->getUserRole();
    for (int i = 0; i < static_cast<int>(kRoleNames.size()); ++i) {
        m_roleToggles.push_back(comment::addToggle(roleMenu, kRowWidth, kRoleNames[i], i == current, [this, i](Toggler* sender, bool) {
            comment::selectOnly(m_roleToggles, sender);
            if (m_adminPanel) m_adminPanel->setUserRole(i);
        }));
    }
    roleMenu->updateLayout();
    m_mainLayer->addChildAtPosition(roleMenu, Anchor::Center, {0.f, 55.f}, false);

    auto resetButton = Button::createWithNode(
        ButtonSprite::create("Reset", "goldFont.fnt", "GJ_button_05.png", .7f),
        [this](Button*) {
            comment::selectOnly(m_roleToggles, m_roleToggles.front());
            if (m_adminPanel) m_adminPanel->setUserRole(0);
        });
    m_mainLayer->addChildAtPosition(resetButton, Anchor::Bottom, {0.f, 25.f}, false);

    return true;
}
