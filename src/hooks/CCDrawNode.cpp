#include <Geode/Geode.hpp>
#include <Geode/modify/CCDrawNode.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(CCDrawNode) {
    bool drawPolygon(cocos2d::CCPoint *vertex, unsigned int count, const cocos2d::ccColor4F &fillColor,
                     float borderWidth, const cocos2d::ccColor4F &borderColor) {
        borderWidth = std::abs(borderWidth);

        if (vanta::main::showHitboxes && PlayLayer::get() && this == PlayLayer::get()->m_debugDrawNode) {
            cocos2d::ccColor4F modifiedFill = fillColor;
            cocos2d::ccColor4F modifiedBorder = borderColor;

            // Detectar color por defecto del juego y reemplazarlo
            if (borderColor.r == 1.0f && borderColor.g == 0.0f) { // Danger
                modifiedBorder = { 1.0f, 0.0f, 0.0f, 1.0f };
                modifiedFill = { 1.0f, 0.0f, 0.0f, 0.2f };
            } else if (borderColor.g == 1.0f && borderColor.r == 0.0f) { // Solid
                modifiedBorder = { 0.0f, 0.247f, 1.0f, 1.0f };
                modifiedFill = { 0.0f, 0.247f, 1.0f, 0.2f };
            } else if (borderColor.r == 1.0f && borderColor.g == 1.0f) { // Player
                modifiedBorder = { 1.0f, 1.0f, 0.0f, 1.0f };
                modifiedFill = { 1.0f, 1.0f, 0.0f, 0.2f };
            }

            return cocos2d::CCDrawNode::drawPolygon(vertex, count, modifiedFill, borderWidth, modifiedBorder);
        }

        return cocos2d::CCDrawNode::drawPolygon(vertex, count, fillColor, borderWidth, borderColor);
    }

    bool drawCircle(cocos2d::CCPoint const &position, float radius, cocos2d::_ccColor4F const &color,
                    float borderWidth, cocos2d::_ccColor4F const &borderColor, unsigned int segments) {
        borderWidth = std::abs(borderWidth);
        
        if (vanta::main::showHitboxes && PlayLayer::get() && this == PlayLayer::get()->m_debugDrawNode) {
            cocos2d::_ccColor4F modifiedFill = color;
            cocos2d::_ccColor4F modifiedBorder = borderColor;

            if (borderColor.r == 1.0f && borderColor.g == 0.0f) {
                modifiedBorder = { 1.0f, 0.0f, 0.0f, 1.0f };
                modifiedFill = { 1.0f, 0.0f, 0.0f, 0.2f };
            } else if (borderColor.g == 1.0f && borderColor.r == 0.0f) {
                modifiedBorder = { 0.0f, 0.247f, 1.0f, 1.0f };
                modifiedFill = { 0.0f, 0.247f, 1.0f, 0.2f };
            } else if (borderColor.r == 1.0f && borderColor.g == 1.0f) {
                modifiedBorder = { 1.0f, 1.0f, 0.0f, 1.0f };
                modifiedFill = { 1.0f, 1.0f, 0.0f, 0.2f };
            }

            return cocos2d::CCDrawNode::drawCircle(position, radius, modifiedFill, borderWidth, modifiedBorder, segments);
        }
        
        return cocos2d::CCDrawNode::drawCircle(position, radius, color, borderWidth, borderColor, segments);
    }
};