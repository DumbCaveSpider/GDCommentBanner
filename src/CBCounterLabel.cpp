#include "CBCounterLabel.hpp"
#include <Geode/binding/GameToolbox.hpp>
#include <cmath>

CBCounterLabel* CBCounterLabel::create(int count, char const* font) {
    auto ret = new CBCounterLabel();
    if (ret->init(count, font)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CBCounterLabel::init(int count, char const* font) {
    if (!Label::initWithString(" ", font)) return false;
    m_targetCount = count;
    this->fastUpdateCounter();
    return true;
}

void CBCounterLabel::setTargetCount(int count) {
    m_targetCount = count;
    int diff = m_targetCount - m_currentCount;
    int steps = std::min(m_stepCount, std::abs(diff));
    // at least 1 so the counter always moves
    m_stepSize = steps > 0 ? diff / steps : 0;
    if (m_stepSize == 0 && diff != 0) m_stepSize = diff > 0 ? 1 : -1;

    if (m_counterEnabled) return;
    m_counterEnabled = true;
    this->schedule(schedule_selector(CBCounterLabel::updateCounter), 1.f / 30.f);
}

void CBCounterLabel::updateCounter(float) {
    if (!m_counterEnabled) return;
    if (m_currentCount == m_targetCount) {
        this->disableCounter();
        return;
    }
    if (m_currentCount < m_targetCount) {
        m_currentCount = std::min(m_currentCount + m_stepSize, m_targetCount);
    } else {
        m_currentCount = std::max(m_currentCount + m_stepSize, m_targetCount);
    }
    this->updateString();
}

void CBCounterLabel::disableCounter() {
    if (!m_counterEnabled) return;
    m_counterEnabled = false;
    this->unschedule(schedule_selector(CBCounterLabel::updateCounter));
}

void CBCounterLabel::fastUpdateCounter() {
    m_currentCount = m_targetCount;
    this->updateString();
}

void CBCounterLabel::updateString() {
    this->setString(GameToolbox::pointsToString(m_currentCount).c_str());
}
