#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <imgui-cocos.hpp>
#include <filesystem>
#include <algorithm>
#include "Toggles.hpp"
#include "Utils.hpp"
using namespace geode::prelude;

// SET TO 1 TO TEST THE FLOATING BALL ON PC, OR -1 TO AUTO-DETECT (PC = keyboard, Android = floating ball)
constexpr int OnMobile = 1;

namespace {
    int g_currentTab = 0;
    bool g_showMenu = false;
    char g_decimalBuffer[8] = "2";

    constexpr bool isMobileMode =
        (OnMobile == 1) ||
        (OnMobile == -1 &&
    #ifdef GEODE_IS_ANDROID
         true
    #else
         false
    #endif
        );
}

#if !isMobileMode
struct $modify(CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(cocos2d::enumKeyCodes key, bool isKeyDown, bool isKeyRepeat, double timestamp) {
        if (isKeyDown && key == cocos2d::enumKeyCodes::KEY_Tab) {
            g_showMenu = !g_showMenu;
            return true;
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, isKeyDown, isKeyRepeat, timestamp);
    }
};
#endif

namespace vanta {
    bool g_floatingMenuToggleRequested = false;

    class FloatingButton : public cocos2d::CCNode, public cocos2d::CCTouchDelegate {
    protected:
        cocos2d::CCPoint m_dragStart;
        cocos2d::CCPoint m_nodeStart;
        bool m_dragging = false;
        float m_size = 50.f; // Made smaller

    public:
        static FloatingButton* create() {
            auto ret = new FloatingButton();
            if (ret && ret->init()) {
                ret->autorelease();
                return ret;
            }
            CC_SAFE_DELETE(ret);
            return nullptr;
        }

        bool init() override {
            if (!cocos2d::CCNode::init()) return false;

            this->setContentSize({m_size, m_size});
            this->ignoreAnchorPointForPosition(false);
            this->setAnchorPoint({0.5f, 0.5f}); // Center anchor is easier for dragging math

            // 1. LOAD THE LOGO
            auto spr = cocos2d::CCSprite::create("logo.png"_spr);
            if (!spr) {
                log::error("logo.png not found! Using red circle fallback.");
                auto fallback = cocos2d::CCDrawNode::create();
                fallback->drawDot({0, 0}, m_size/2, {1,0,0,1});
                this->addChild(fallback);
            } else {
                // Scale the image to fit the button
                float maxSide = std::max(spr->getContentSize().width, spr->getContentSize().height);
                spr->setScale(m_size / maxSide);
                spr->setPosition({0, 0}); // Center it
                
                // 2. MASK IT INTO A CIRCLE
                // We use a ClippingNode with a stencil circle
                auto stencil = cocos2d::CCDrawNode::create();
                stencil->drawDot({0, 0}, m_size/2, {1,1,1,1});
                auto clip = cocos2d::CCClippingNode::create(stencil);
                clip->addChild(spr);
                this->addChild(clip);
            }

            // Initial position (Top-left corner)
            auto win = cocos2d::CCDirector::sharedDirector()->getWinSize();
            this->setPosition({ 50.f, win.height - 50.f });
            this->setZOrder(999999);

            // 3. REGISTER TOUCHES MANUALLY
            // Use CCDirector to get the touch dispatcher since sharedDispatcher doesn't exist
            cocos2d::CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);

            return true;
        }

        // DETECT WHEN YOU START TOUCHING
        bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override {
            auto loc = this->convertTouchToNodeSpace(touch);
            
            // Because the node is centered (anchor 0.5), the rect goes from -size/2 to size/2
            cocos2d::CCRect hitbox = cocos2d::CCRect(-m_size/2, -m_size/2, m_size, m_size);
            if (hitbox.containsPoint(loc)) {
                m_dragStart = touch->getLocation();
                m_nodeStart = this->getPosition();
                m_dragging = false;
                return true; // Consume touch
            }
            return false;
        }

        // DETECT WHEN YOU DRAG
        void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override {
            auto delta = touch->getLocation() - m_dragStart;
            if (delta.getLength() > 5.0f) {
                m_dragging = true;
                this->setPosition(m_nodeStart + delta);
            }
        }

        // DETECT WHEN YOU RELEASE
        void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override {
            if (!m_dragging) {
                // If you didn't move, it's a click
                onTap();
            }
            m_dragging = false;
        }

        void onTap() {
            log::info("Floating ball clicked!");
            vanta::g_floatingMenuToggleRequested = true;
        }
    };
}

// SPAWNS DIRECTLY ON THE MENU LAYER
struct $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        
        auto ball = vanta::FloatingButton::create();
        if (ball) {
            this->addChild(ball, 999999);
        }
        
        return true;
    }
};

struct $modify(GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (vanta::main::unlockItems) return true;
        return GameManager::isIconUnlocked(id, type);
    }
    bool isColorUnlocked(int id, UnlockType type) {
        if (vanta::main::unlockItems) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};

void DrawAboutTab() {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 8));
    ImGui::Text("VantaMenu");
    ImGui::PopStyleVar();
    ImGui::Spacing();
    ImGui::Text("VantaMenu developed by FaQMaybe & kaizmm");
    ImGui::Spacing();
    ImGui::TextWrapped("VantaMenu is a free menu & open source, this menu have (for the moment) 20 cheats for use, like NoClip, Show Hitbox and more...");
}

void DrawMainTab() {
    ImGui::Text("Performance");
    ImGui::Spacing();
    if (vanta::utils::DrawInputWithSet("FPS", &vanta::main::fpsValue, 1)) {
        float fps = std::stof(vanta::main::fpsValue);
        if (auto playLayer = PlayLayer::get()) {
            playLayer->updateTimeMod(fps, true, false);
        }
    }
    if (vanta::utils::DrawInputWithSet("TPS", &vanta::main::tpsValue, 2)) {
        log::info("TPS set to: {}", vanta::main::tpsValue);
    }
    if (vanta::utils::DrawInputWithSet("Speed", &vanta::main::speedValue, 3)) {
        float speed = std::stof(vanta::main::speedValue);
        if (auto playLayer = PlayLayer::get()) {
            if (playLayer->m_player1) {
                playLayer->m_player1->m_playerSpeed = speed;
            }
        }
    }
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    ImGui::Text("Cheats");
    ImGui::Spacing();
    vanta::utils::DrawToggle("NoClip", &vanta::main::noClip);
    vanta::utils::DrawToggle("Freeze Player", &vanta::main::freezePlayer);
    vanta::utils::DrawToggle("Show Hitboxes", &vanta::main::showHitboxes);
    vanta::utils::DrawToggle("Auto-Kill", &vanta::main::autoKill);
    if (vanta::main::autoKill) {
        ImGui::Indent();
        vanta::utils::DrawSlider("Kill at %", &vanta::main::autoKillPercent, 1.0f, 100.0f, "%.1f%%");
        ImGui::Unindent();
    }
    vanta::utils::DrawToggle("Instant Complete", &vanta::main::instantComplete);
    vanta::utils::DrawToggle("Collect All Coins", &vanta::main::collectAllCoins);
    vanta::utils::DrawToggle("Music Unlocker", &vanta::main::musicUnlocker);
    vanta::utils::DrawToggle("Unlock Items", &vanta::main::unlockItems);
}

void DrawOtherTab() {
    ImGui::Text("Editor");
    ImGui::Spacing();
    ImGui::TextDisabled("Editor features coming soon...");
}

void DrawSettingsTab() {
    ImGui::Text("Settings");
    ImGui::Spacing();
    vanta::utils::DrawToggle("Safe Mode", &vanta::main::safeMode);
    ImGui::Spacing();
    vanta::utils::DrawToggleWithStar("Accurate Percentage", &vanta::main::accuratePercentage, "AccuratePercentagePopup");
    if (ImGui::BeginPopupModal("Accurate Percentage", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Decimal Places");
        ImGui::Spacing();
        ImGui::SetNextItemWidth(200.f);
        if (ImGui::InputText("##decimals", g_decimalBuffer, sizeof(g_decimalBuffer), ImGuiInputTextFlags_CharsDecimal)) {
            int val = std::atoi(g_decimalBuffer);
            if (val < 0) val = 0;
            if (val > 14) val = 14;
            vanta::main::accurateDecimalPlaces = val;
        }
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        if (ImGui::Button("Close", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

$on_mod(Loaded) {
    ImGuiCocos::get().setup([] {
        auto fontPath = (Mod::get()->getResourcesDir() / "arial.ttf").string();
        if (std::filesystem::exists(fontPath)) {
            ImGui::GetIO().Fonts->AddFontFromFileTTF(fontPath.c_str(), 18.0f);
        } else {
            log::warn("arial.ttf not found in resources folder");
        }
        
        ImGuiStyle& style = ImGui::GetStyle();
#if isMobileMode
        style.ScaleAllSizes(1.8f);
        ImGui::GetIO().FontGlobalScale = 1.5f;
#endif
        style.WindowRounding = 0.0f;
        style.FrameRounding = 0.0f;
        style.GrabRounding = 0.0f;
        style.ChildRounding = 0.0f;
        style.PopupRounding = 0.0f;
        style.ScrollbarRounding = 0.0f;
        style.TabRounding = 0.0f;
        style.WindowBorderSize = 1.0f;
        style.FrameBorderSize = 0.0f;
        style.ItemSpacing = ImVec2(6, 4);
        style.ItemInnerSpacing = ImVec2(6, 4);
        
        ImVec4* c = style.Colors;
        c[ImGuiCol_WindowBg] = ImVec4(0.02f, 0.02f, 0.02f, 1.0f);
        c[ImGuiCol_Border] = ImVec4(0.12f, 0.12f, 0.12f, 1.0f);
        c[ImGuiCol_TitleBg] = ImVec4(0.02f, 0.02f, 0.02f, 1.0f);
        c[ImGuiCol_TitleBgActive] = ImVec4(0.02f, 0.02f, 0.02f, 1.0f);
        c[ImGuiCol_TitleBgCollapsed] = ImVec4(0.02f, 0.02f, 0.02f, 1.0f);
        c[ImGuiCol_Text] = ImVec4(0.92f, 0.92f, 0.92f, 1.0f);
        c[ImGuiCol_TextDisabled] = ImVec4(0.45f, 0.45f, 0.45f, 1.0f);
        c[ImGuiCol_FrameBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.0f);
        c[ImGuiCol_FrameBgHovered] = ImVec4(0.16f, 0.16f, 0.16f, 1.0f);
        c[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.0f);
        c[ImGuiCol_CheckMark] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        c[ImGuiCol_SliderGrab] = ImVec4(0.20f, 0.80f, 0.50f, 1.0f);
        c[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.90f, 0.60f, 1.0f);
        c[ImGuiCol_Button] = ImVec4(0.12f, 0.12f, 0.12f, 1.0f);
        c[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.20f, 0.20f, 1.0f);
        c[ImGuiCol_ButtonActive] = ImVec4(0.26f, 0.26f, 0.26f, 1.0f);
        c[ImGuiCol_Separator] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
        c[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 1.0f);
        c[ImGuiCol_ScrollbarGrab] = ImVec4(0.20f, 0.20f, 0.20f, 1.0f);
        c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.0f);
        c[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.40f, 0.40f, 0.40f, 1.0f);
    }).draw([] {
        if (vanta::g_floatingMenuToggleRequested) {
            vanta::g_floatingMenuToggleRequested = false;
            g_showMenu = !g_showMenu;
        }
        
        if (!g_showMenu) return;
        
        ImGui::SetNextWindowPos(ImVec2(100.f, 100.f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(700.f, 450.f), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("VantaMenu", &g_showMenu, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize)) {
            ImGui::BeginChild("##Sidebar", ImVec2(120, 0), false, ImGuiWindowFlags_NoScrollbar);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.06f, 0.06f, 0.06f, 1.0f));
            ImGui::Spacing();
            if (vanta::utils::DrawSidebarButton("About", g_currentTab == 0)) g_currentTab = 0;
            if (vanta::utils::DrawSidebarButton("Main", g_currentTab == 1)) g_currentTab = 1;
            if (vanta::utils::DrawSidebarButton("Other", g_currentTab == 2)) g_currentTab = 2;
            if (vanta::utils::DrawSidebarButton("Settings", g_currentTab == 3)) g_currentTab = 3;
            ImGui::PopStyleColor();
            ImGui::EndChild();
            ImGui::SameLine();
            ImGui::BeginChild("##Content", ImVec2(0, 0), false);
            switch (g_currentTab) {
                case 0: DrawAboutTab(); break;
                case 1: DrawMainTab(); break;
                case 2: DrawOtherTab(); break;
                case 3: DrawSettingsTab(); break;
            }
            ImGui::EndChild();
        }
        ImGui::End();
    });
}