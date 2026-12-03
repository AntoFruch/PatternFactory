#include "Portal.h"

#include "AppContext.h"
#include "PlayerController.h"

Portal::Portal(std::string scene) : scene(std::move(scene))
{
}

void Portal::Start()
{
    Component::Start();
}

void Portal::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);

    if (!playerInside || sceneRequested)
        return;

    if (playerStaySeconds >= ActivationDelaySeconds && !scene.empty())
    {
        sceneRequested = true;
        AppContext::instance()->scene_manager()->requestLoading(scene);
    }
}

void Portal::OnTriggerEnter(std::vector<Collider*> hits)
{
    for (const Collider* collider : hits)
    {
        if (collider != nullptr && collider->gameObject != nullptr &&
            collider->gameObject->getComponent<PlayerController>() != nullptr)
        {
            playerInside = true;
            playerStaySeconds = 0.f;
            stayClock.restart();
            return;
        }
    }
}

void Portal::OnTriggerStay(std::vector<Collider*> hits)
{
    if (!playerInside || sceneRequested)
        return;

    for (const Collider* collider : hits)
    {
        if (collider == nullptr || collider->gameObject == nullptr ||
            collider->gameObject->getComponent<PlayerController>() == nullptr)
        {
            continue;
        }

        playerStaySeconds += stayClock.restart().asSeconds();
        return;
    }
}

void Portal::OnTriggerExit(std::vector<Collider*> hits)
{
    for (const Collider* collider : hits)
    {
        if (collider == nullptr || collider->gameObject == nullptr ||
            collider->gameObject->getComponent<PlayerController>() == nullptr)
        {
            continue;
        }

        playerInside = false;
        playerStaySeconds = 0.f;
        return;
    }
}
