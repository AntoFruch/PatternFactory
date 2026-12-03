#include "InGameHUD.h"

#include "AppContext.h"

#include <array>
#include <tuple>

namespace {
tgui::Picture::Ptr createLeftKeyHalf(ResourceManager* resources, const std::string& key)
{
    const std::string path = "resources/textures/Keys/" + key + "-Key.png";
    auto texture = std::make_shared<tgui::Texture>(path, tgui::UIntRect{0, 0, 32, 32});
    return tgui::Picture::create(*texture);
}
}

namespace {
void addControlLabel(InGameHUD& hud, const std::string& name, const std::string& text,
                     const std::string& x, const std::string& y)
{
    auto label = tgui::Label::create(text);
    label->setPosition(x.data(), y.data());
    label->setTextSize(20);
    label->getRenderer()->setTextColor(tgui::Color::White);
    hud.addElement(label, name);
}
}

void InGameHUD::Start()
{
    UIDocument::Start();
    auto* resources = AppContext::instance()->resource_manager();

    auto pauseIcon = createLeftKeyHalf(resources, "Esc");
    pauseIcon->setSize(36, 36);
    pauseIcon->setPosition(20, 20);
    addElement(pauseIcon, "PauseKeyIcon");

    addControlLabel(*this, "PauseControlLabel", "Pause", "64", "24");

    auto controlsPanel = tgui::Panel::create({"auto", "auto"});
    controlsPanel->setSize(320, 250);
    controlsPanel->setPosition("100% - width - 20", 20);
    controlsPanel->getRenderer()->setBackgroundColor(tgui::Color(0, 0, 0, 150));
    addElement(controlsPanel, "ControlsPanel");

    auto movementTitle = tgui::Label::create("Movement");
    movementTitle->setPosition(12, 8);
    movementTitle->setTextSize(20);
    movementTitle->getRenderer()->setTextColor(tgui::Color::White);
    controlsPanel->add(movementTitle);

    // ZQSD layout: Z above Q/S/D.
    const std::array<std::tuple<std::string, std::string, int, int>, 4> movementKeys{{
        {"Z", "Z", 56, 42}, {"Q", "Q", 12, 86}, {"S", "S", 56, 86}, {"D", "D", 100, 86}
    }};
    for (const auto& [label, filename, x, y] : movementKeys)
    {
        auto image = createLeftKeyHalf(resources, filename);
        image->setSize(40, 40);
        image->setPosition(x, y);
        controlsPanel->add(image, "MoveKey" + label);
    }

    auto actionsTitle = tgui::Label::create("Actions");
    actionsTitle->setPosition(170, 8);
    actionsTitle->setTextSize(20);
    actionsTitle->getRenderer()->setTextColor(tgui::Color::White);
    controlsPanel->add(actionsTitle);

    const std::array<std::tuple<std::string, std::string, int>, 4> actions{{
        {"Slash", "U", 46}, {"Fight", "I", 92}, {"Shoot", "O", 138}, {"Cast", "P", 184}
    }};
    for (const auto& [action, key, y] : actions)
    {
        auto image = createLeftKeyHalf(resources, key);
        image->setSize(36, 36);
        image->setPosition(170, y);
        controlsPanel->add(image, "ActionKey" + action);

        auto label = tgui::Label::create(action);
        label->setPosition(214, y + 5);
        label->setTextSize(17);
        label->getRenderer()->setTextColor(tgui::Color::White);
        controlsPanel->add(label, "ActionLabel" + action);
    }

    auto moveDescription = tgui::Label::create("Move");
    moveDescription->setPosition(12, 132);
    moveDescription->setTextSize(17);
    moveDescription->getRenderer()->setTextColor(tgui::Color::White);
    controlsPanel->add(moveDescription);
}

void InGameHUD::Update(const sf::Time& elapsedTime)
{
    UIDocument::Update(elapsedTime);
}
