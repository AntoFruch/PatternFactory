//
// Created by Antonin Fruchet on 02/12/2026.
//

#include "PlayerController.h"

PlayerController::PlayerController(float speed) : speed(speed)
{}

void PlayerController::Start()
{
    Component::Start();
    moveAction = GameContext::instance()->input_manager()->findAction("Move");
    animator = gameObject->getComponent<Animator>();
}
void PlayerController::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);

    // Movement
    auto dir = moveAction->ReadValue<sf::Vector2f>();
    auto moving = dir!=sf::Vector2f{0,0};
    animator->setParam("moving", moving);
    animator->setParam("forwardWalk", dir.y);
    animator->setParam("sideWalk", dir.x);
    if (moving)
        gameObject->transform.move(dir.normalized() * speed * elapsedTime.asSeconds());

    // Other...
}