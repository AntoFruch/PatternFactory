//
// Created by Antonin Fruchet on 02/12/2026.
//

#include "TriggerDemo.h"

void TriggerDemo::Start()
{
    Component::Start();
}
void TriggerDemo::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);
}

void TriggerDemo::OnTriggerEnter(std::vector<Collider*>& colliders, Collider* self)
{
    for (auto& collider : colliders)
    {
        std::cout << std::format("{} was triggered by {}", gameObject->getLabel(), collider->gameObject->getLabel()) << std::endl;
    }
}

