#include "PauseMenu.h"

#include "AppContext.h"

void PauseMenu::Start()
{
    UIDocument::Start();
    pauseAction = AppContext::instance()->input_manager()->findAction("Pause");

    auto background = tgui::Panel::create({"100%", "100%"});
    background->setPosition(0, 0);
    background->getRenderer()->setBackgroundColor(tgui::Color(0, 0, 0, 160));
    addElement(background, "PauseMenuBackground");

    auto title = tgui::Label::create("Pause");
    title->setTextSize(48);
    title->setPosition("50% - width*0.5", "25%");
    title->getRenderer()->setTextColor(tgui::Color::White);
    addElement(title, "PauseMenuTitle");

    auto resumeButton = tgui::Button::create("Resume");
    resumeButton->setSize(240, 60);
    resumeButton->setPosition("50% - width*0.5", "50% - height");
    resumeButton->onPress([this] { hide(); });
    addElement(resumeButton, "ResumeButton");

    auto titleButton = tgui::Button::create("Back to title");
    titleButton->setSize(240, 60);
    titleButton->setPosition("50% - width*0.5", "50% + height");
    titleButton->onPress([] {
        AppContext::instance()->scene_manager()->requestLoading("resources/scenes/menu.xml");
    });
    addElement(titleButton, "BackToTitleButton");

    hide();
}

void PauseMenu::Update(const sf::Time& elapsedTime)
{
    UIDocument::Update(elapsedTime);

    if (pauseAction && pauseAction->wasPerformedThisFrame())
    {
        if (hidden)
        {
            show();
            moveToFront();
        }
        else
            hide();
    }
}
