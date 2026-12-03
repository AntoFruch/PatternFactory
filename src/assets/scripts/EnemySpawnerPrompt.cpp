#include "EnemySpawnerPrompt.h"

void EnemySpawnerPrompt::Start()
{
    UIDocument::Start();

    auto background = tgui::Panel::create({600, 64});
    background->setPosition(480, 780);
    background->getRenderer()->setBackgroundColor(tgui::Color(0, 0, 0, 190));
    addElement(background, "EnemySpawnerPromptBackground");

    auto message = tgui::Label::create("Enemy defeated! Walk onto the red trigger to respawn it.");
    message->setSize(580, 48);
    message->setPosition(490, 792);
    message->setTextSize(18);
    message->getRenderer()->setTextColor(tgui::Color::White);
    addElement(message, "EnemySpawnerPromptText");

    hide();
}

void EnemySpawnerPrompt::showPrompt()
{
    show();
    moveToFront();
}

void EnemySpawnerPrompt::hidePrompt()
{
    hide();
}
