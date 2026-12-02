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

void TriggerDemo::OnTriggerEnter(std::vector<Collider*> hits)
{
    for (const Collider* other : hits)
    {
        if (other != nullptr)
        {
            std::cout << std::format("{} entered {}", other->gameObject->getLabel(), gameObject->getLabel()) << std::endl;
        }
    }
}

void TriggerDemo::OnTriggerStay(std::vector<Collider*> hits)
{
    for (const Collider* other : hits)
    {
        if (other != nullptr)
        {
            std::cout << std::format("{} is staying in {}", other->gameObject->getLabel(), gameObject->getLabel()) << std::endl;
        }
    }
}
void TriggerDemo::OnTriggerExit(std::vector<Collider*> hits)
{
    for (const Collider* other : hits)
    {
        if (other != nullptr)
        {
            std::cout << std::format("{} exited {}", other->gameObject->getLabel(), gameObject->getLabel()) << std::endl;
        }
    }
}