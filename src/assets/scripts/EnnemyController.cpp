#include "EnnemyController.h"

void EnnemyController::Start()
{
    Component::Start();
    animator = gameObject->getComponent<Animator>();
    animator->registerAnimationEvent("Death", -1, [this]() {
        if (!deathNotified)
        {
            deathNotified = true;
            deathSignal.emit();
        }
        gameObject->destroySelf();
    });
}

void EnnemyController::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);
    if (hp <= 0 && !dying)
    {
        dying = true;
        animator->setParam("dead", true);
    }
}

void EnnemyController::takeDamage()
{
    if (hp > 0 && !dying)
    {
        --hp;
        animator->setParam("hit", true);
    }
}
