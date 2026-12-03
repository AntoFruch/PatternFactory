//
// Created by Antonin Fruchet on 02/12/2026.
//

#include "ArrowController.h"
#include "EnnemyController.h"
#include "cmath"

void ArrowController::Start()
{
    Component::Start();
}
void ArrowController::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);
    if (moving)
    {
        gameObject->transform.move(forceVect * elapsedTime.asSeconds());
    }
    lifeTime -= elapsedTime.asSeconds();
    if (lifeTime <= 0.f)
        gameObject->destroySelf();
}

void ArrowController::OnTriggerEnter(std::vector<Collider*> hits)
{
    for (Collider* collider : hits)
    {
        if (auto* enemy = collider->gameObject->getComponent<EnnemyController>())
        {
            enemy->takeDamage();
            gameObject->destroySelf();
        }
    }
}

void ArrowController::launch(const sf::Vector2f& dir, float force)
{
    moving = true;
    forceVect = dir.normalized() * force;
    gameObject->transform.setLocalRotation(sf::degrees(std::atan2(dir.y, dir.x) * 180.f / 3.14159f));
}


