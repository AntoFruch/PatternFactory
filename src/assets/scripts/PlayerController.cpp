//
// Created by Antonin Fruchet on 02/12/2026.
//

#include "PlayerController.h"

#include "ArrowController.h"

PlayerController::PlayerController(float speed) : speed(speed)
{}

void PlayerController::Start()
{
    Component::Start();
    auto* inputManager = AppContext::instance()->input_manager();
    moveAction = inputManager->findAction("Move");
    slashAction = inputManager->findAction("Slash");
    fistAction = inputManager->findAction("Fight");
    bowAction = inputManager->findAction("Shoot");
    wandAction = inputManager->findAction("Cast");
    animator = gameObject->getComponent<Animator>();
    characterController = gameObject->getComponent<CharacterController>();

    animator->registerAnimationEvent("Bow", 0, [this]() {
        auto arrow = AppContext::instance()->scene_manager()->instantiate("resources/prefabs/arrow.xml");
        arrow->transform.setLocalPosition(gameObject->transform.getWorldPosition());
        arrow->transform.setLocalRotation(gameObject->transform.getWorldRotation());
        arrow->getComponent<ArrowController>()->launch(facingDir, 500.f);
    });
}
void PlayerController::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);

    // Movement
    auto dir = moveAction->ReadValue<sf::Vector2f>();
    const bool moving = dir != sf::Vector2f{0, 0} && !animator->isPlayingAction();
    animator->setParam("moving", moving);
    animator->setParam("forwardWalk", moving ? dir.y : 0.f);
    animator->setParam("sideWalk", moving ? dir.x : 0.f);
    if (moving)
    {
        characterController->move(dir.normalized() * speed * elapsedTime.asSeconds());
        facingDir = dir;
    }


    if (slashAction->wasPerformedThisFrame()) {
        animator->setParam("slash", true);
    }
    if (fistAction->wasPerformedThisFrame()) {
        animator->setParam("fist", true);
    }
    if (bowAction->wasPerformedThisFrame()) {
        animator->setParam("bow", true);
    }
    if (wandAction->wasPerformedThisFrame()) {
        animator->setParam("wand", true);
    }
}
