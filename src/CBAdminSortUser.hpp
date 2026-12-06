#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/Toggler.hpp>

using namespace geode::prelude;

#include "CBAdminPanelLayer.hpp"

class CBAdminSortUser : public Popup {
public:
    static CBAdminSortUser* create(CBAdminPanelLayer* adminPanel);

private:
    bool init(CBAdminPanelLayer* adminPanel);

    Ref<CBAdminPanelLayer> m_adminPanel;
    std::vector<Toggler*> m_roleToggles;
};
