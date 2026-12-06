#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Label.hpp>

using namespace geode::prelude;

// same thing as CCCounterLabel but formatted and uses geode::Label :)
// shouldve add this on the actual geode repo but i dont wanna mess up my pr like last time
class CBCounterLabel : public Label {
public:
    static CBCounterLabel* create(int count, char const* font);

    void setTargetCount(int count);
    int getTargetCount() const { return m_targetCount; }
    int getCurrentCount() const { return m_currentCount; }
    bool isDone() const { return m_currentCount == m_targetCount; }

    void fastUpdateCounter();
    void updateCounter(float dt);
    void disableCounter();

    int m_stepCount = 10;

protected:
    bool init(int count, char const* font);
    void updateString();

    int m_currentCount = 0;
    int m_targetCount = 0;
    int m_stepSize = 0;
    bool m_counterEnabled = false;
};
