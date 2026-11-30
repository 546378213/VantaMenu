#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "../Toggles.hpp"
#include <algorithm>
#include <cmath>
using namespace geode::prelude;
struct $modify(PlayLayer) {
static inline std::vector<GameObject*> m_coins;
bool init(GJGameLevel* level, bool dontCreateObjects) {
m_coins.clear();
return PlayLayer::init(level, dontCreateObjects);
}
void addObject(GameObject* object) {
PlayLayer::addObject(object);
if (object->m_objectID == 142 || object->m_objectID == 1329) {
m_coins.push_back(object);
}
}
void destroyPlayer(PlayerObject* player, GameObject* object) {
if (vanta::main::noClip) {
if (object && object->m_positionX == 0.f) {
PlayLayer::destroyPlayer(player, object);
}
return;
}
PlayLayer::destroyPlayer(player, object);
}
void update(float dt) {
PlayLayer::update(dt);
if (vanta::main::autoKill && m_player1) {
float percent = this->getCurrentPercent();
if (percent >= vanta::main::autoKillPercent) {
bool wasNoClip = vanta::main::noClip;
vanta::main::noClip = false;
if (!m_player1->m_isDead) {
this->destroyPlayer(m_player1, m_player1);
}
vanta::main::noClip = wasNoClip;
vanta::main::autoKill = false;
}
}
}
void resetLevel() {
PlayLayer::resetLevel();
if (vanta::main::instantComplete) {
if (m_level) {
if (m_level->isPlatformer()) {
this->playPlatformerEndAnimationToPos({2, 2}, false);
} else {
this->playEndAnimationToPos({2, 2});
}
}
vanta::main::instantComplete = false;
}
if (vanta::main::collectAllCoins) {
for (auto* coin : m_coins) {
if (!coin) continue;
this->pickupItem(static_cast<EffectGameObject*>(coin));
this->destroyObject(coin);
}
vanta::main::collectAllCoins = false;
}
}
void postUpdate(float dt) {
PlayLayer::postUpdate(dt);
if (vanta::main::showHitboxes) {
if (m_debugDrawNode) {
m_debugDrawNode->setVisible(true);
this->updateDebugDraw();
}
this->drawPlayerHitboxes();
} else {
if (m_debugDrawNode) {
m_debugDrawNode->setVisible(false);
}
}
if (vanta::main::accuratePercentage && m_percentageLabel) {
bool isPlatformer = m_level && m_level->isPlatformer();
if (!isPlatformer) {
float percent = this->getCurrentPercent();
int decimals = vanta::main::accurateDecimalPlaces;
if (decimals < 0) decimals = 0;
if (decimals > 14) decimals = 14;
m_percentageLabel->setString(fmt::format("{:.{}f}%", percent, decimals).c_str());
}
}
}
void levelComplete() {
if (vanta::main::safeMode) return;
PlayLayer::levelComplete();
}
private:
void drawRect(cocos2d::CCDrawNode* node, const cocos2d::CCRect& rect, cocos2d::ccColor4F fill, float borderWidth, cocos2d::ccColor4F border) {
std::vector<cocos2d::CCPoint> vertices = {
cocos2d::CCPoint(rect.getMinX(), rect.getMinY()),
cocos2d::CCPoint(rect.getMinX(), rect.getMaxY()),
cocos2d::CCPoint(rect.getMaxX(), rect.getMaxY()),
cocos2d::CCPoint(rect.getMaxX(), rect.getMinY())
};
node->drawPolygon(vertices.data(), vertices.size(), fill, borderWidth, border);
}
void drawPlayerHitboxes() {
if (!m_player1) return;
cocos2d::ccColor4F borderColor = { 1.0f, 1.0f, 0.0f, 1.0f };
cocos2d::ccColor4F fillColor = { 1.0f, 1.0f, 0.0f, 0.2f };
cocos2d::ccColor4F innerColor = { 1.0f, 0.0f, 0.5f, 1.0f };
cocos2d::ccColor4F innerFill = { 1.0f, 0.0f, 0.5f, 0.2f };
auto rect = m_player1->getObjectRect();
drawRect(m_debugDrawNode, rect, fillColor, 0.25f, borderColor);
float sizeMod = m_player1->m_vehicleSize >= 1.f ? 0.25f : 0.4f;
cocos2d::CCRect tinyRect = {
rect.origin.x + (rect.size.width - (rect.size.width * sizeMod)) / 2,
rect.origin.y + (rect.size.height - (rect.size.height * sizeMod)) / 2,
rect.size.width * sizeMod,
rect.size.height * sizeMod
};
drawRect(m_debugDrawNode, tinyRect, innerFill, 0.25f, innerColor);
}
};