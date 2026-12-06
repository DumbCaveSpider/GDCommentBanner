#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Toggler.hpp>
#include <cue/LoadingCircle.hpp>
#include <cue/ListNode.hpp>
#include <cue/RepeatingBackground.hpp>
#include "CBBannerCell.hpp"
#include <Geode/ui/Label.hpp>
#include "CBCounterLabel.hpp"
#include <Geode/binding/SetTextPopupDelegate.hpp>

using namespace geode::prelude;

class CBShopLayer : public CCLayer, public SetTextPopupDelegate {
public:
    static CBShopLayer* create();
    static CBShopLayer* getInstance();
    void updateAmethystLabel(int amethyst);
    void refreshBanners();
    void populateList();
    void onFilterClicked(CCObject* sender);
    void onSearchClicked(CCObject* sender);
    void onNextPage(CCObject* sender);
    void onPrevPage(CCObject* sender);
    void setEquippedBannerId(int bannerId);
    int getEquippedBannerId() const { return m_equippedBannerId; }
    void updateLocalEquippedState();
    void updateFilterSortLabel();
    int getFilterState() const { return m_filterState; }
    int getSortState() const { return m_sortState; }
    void setFilterState(int state);
    void setSortState(int state);
    bool getSupporterOnlyFilter() const { return m_supporterOnlyFilter; }
    void setSupporterOnlyFilter(bool enabled);
    void resetFilterSort();

    void setTextPopupClosed(SetTextPopup* popup, std::string text) override;

private:
    bool init() override;
    void onEnter() override;
    void onExit() override;
    bool isStaleFetch(int fetchId);
    ~CBShopLayer() override;
    void keyBackClicked() override;
    void fetchBanners();
    void fetchAmethyst();
    void onFilterSortChanged();

    static CBShopLayer* s_instance;

    // members
    Ref<CCSprite> m_background;
    Ref<cue::ListNode> m_list = nullptr;
    Ref<CBCounterLabel> m_amethystLabel = nullptr;
    Ref<Label> m_earningRateLabel = nullptr;  // "+x/mo" under the amethyst counter
    int m_equippedBannerId = -1;
    Ref<cue::LoadingCircle> m_loadingCircle = nullptr;
    bool m_isStaff = false;
    bool m_isAdmin = false;
    // bitmask, bit n for filter n: 1 = Owned, 2 = Unowned, 3 = Limited, 4 = Featured, 5 = Favorite. 0 = All
    int m_filterState = 0;
    int m_sortState = 0;
    bool m_supporterOnlyFilter = false;  // only show supporter-only banners    // 0 = Recent, 1 = Most Bought, 2 = Most Equipped, 3 = Highest Price, 4 = Lowest Price
    int m_currentPage = 0;
    int m_itemsPerPage = 10;
    int m_totalItems = 0;
    int m_fetchId = 0;  // bumped on every fetchBanners, older responses are ignored
    std::string m_searchQuery = "";
    Ref<Button> m_filterButton = nullptr;
    Ref<Button> m_searchButton = nullptr;
    Ref<Button> m_prevButton = nullptr;
    Ref<Button> m_nextButton = nullptr;
    Ref<Label> m_pageLabel = nullptr;
    Ref<Label> m_noBannersLabel = nullptr;
    Ref<Label> m_filterSortLabel = nullptr;
    Ref<CCNode> m_localOverlay = nullptr;
    std::vector<CBBannerItem> m_banners;
};