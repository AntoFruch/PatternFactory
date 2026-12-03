//
// Created by Antonin Fruchet on 03/12/2026.
//

#include "MainMenu.h"

#include "AppContext.h"

void MainMenu::Start()
{
    UIDocument::Start();

    auto background = tgui::Panel::create({"100%", "100%"});
    background->setPosition(0, 0);
    background->getRenderer()->setBackgroundColor(tgui::Color(100, 100, 222));
    addElement(background, "MainMenuBackground");

    auto title = tgui::Label::create("Engine Demo");
    title->setTextSize(48);
    title->setPosition("50% - width*0.5", "25%");
    title->getRenderer()->setTextColor(tgui::Color::White);
    addElement(title, "MainMenuTitle");

    auto startButton = tgui::Button::create("Start");
    startButton->setSize(240, 60);
    startButton->setPosition("50% - width*0.5", "50% - height");
    startButton->onPress([] {
        AppContext::instance()->scene_manager()->requestLoading("resources/scenes/input_demo.xml");
    });
    addElement(startButton, "StartButton");

    auto quitButton = tgui::Button::create("Quit");
    quitButton->setSize(240, 60);
    quitButton->setPosition("50% - width*0.5", "50% + height");
    quitButton->onPress([] {
        AppContext::instance()->getWindow()->close();
    });
    addElement(quitButton, "QuitButton");

}

void MainMenu::Update(const sf::Time& elapsedTime)
{
    UIDocument::Update(elapsedTime);
}


