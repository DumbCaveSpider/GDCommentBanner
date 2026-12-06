#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/Popup.hpp>
#include <cue/ListNode.hpp>
#include <cue/LoadingCircle.hpp>
#include <Geode/ui/Button.hpp>

using namespace geode::prelude;

#include <Geode/binding/SetTextPopupDelegate.hpp>

class CBAdminPanelLayer : public Popup, public SetTextPopupDelegate {
public:
    static CBAdminPanelLayer* create();
    void processPendingBanner(int id, bool approve, const std::string& reason);
    int getUserRole() const { return m_userRole; } // 0 = All, 1 = Members, 2 = Supporter, 3 = Staff, 4 = Admin
    void setUserRole(int role);
private:
    bool init() override;

    void fetchPendingBanners();
    void fetchUsers(std::string query = "");
    void fetchBanners(std::string query = "");

    void setTextPopupClosed(SetTextPopup* popup, std::string text) override;

    void onTabPending(CCObject*);
    void onTabUsers(CCObject*);
    void onTabBanners(CCObject*);

    cue::ListNode* m_list = nullptr;
    cue::LoadingCircle* m_loadingCircle = nullptr;

    Toggler* m_tabPending = nullptr;
    Toggler* m_tabUsers = nullptr;
    Button* m_filterBtn = nullptr;

    enum class Tab { Pending,
        Users,
        Banners };
    Tab m_currentTab = Tab::Pending;

    void renderPage();
    void onNextPage(CCObject*);
    void onPrevPage(CCObject*);
    void updatePagination();

    matjson::Value m_currentData;
    int m_page = 0;
    Label* m_pageLabel = nullptr;
    Button* m_nextBtn = nullptr;
    Button* m_prevBtn = nullptr;
    Button* m_sortBtn = nullptr;
    int m_userRole = 0;
    std::string m_userQuery;
    CCMenu* m_paginationMenu = nullptr;
};
