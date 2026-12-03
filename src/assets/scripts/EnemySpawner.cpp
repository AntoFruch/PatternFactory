#include "EnemySpawner.h"

#include "AppContext.h"
#include "PlayerController.h"
#include "EnnemyController.h"
#include "EnemySpawnerPrompt.h"

EnemySpawner::EnemySpawner(std::string enemyPrefab, sf::Vector2f spawnPosition)
    : enemyPrefab(std::move(enemyPrefab)), spawnPosition(spawnPosition)
{
}

void EnemySpawner::Start()
{
    Component::Start();
    spawnEnemy();
}

void EnemySpawner::OnTriggerEnter(std::vector<Collider*> hits)
{
    if (enemyAlive)
        return;

    for (const Collider* collider : hits)
    {
        if (collider != nullptr && collider->gameObject != nullptr &&
            collider->gameObject->getComponent<PlayerController>() != nullptr)
        {
            spawnEnemy();
            return;
        }
    }
}

void EnemySpawner::onEnemyDied()
{
    enemyAlive = false;
    if (auto prompt = gameObject->getComponent<EnemySpawnerPrompt>())
    {
        std::cout << "EnemySpawner: Enemy died, showing prompt." << std::endl;
        prompt->showPrompt();
    }
}

void EnemySpawner::spawnEnemy()
{
    if (enemyAlive || enemyPrefab.empty())
        return;

    GameObject* enemyObject = AppContext::instance()->scene_manager()->instantiate(enemyPrefab);
    if (enemyObject == nullptr)
        return;

    enemyObject->transform.setLocalPosition(spawnPosition);
    if (auto* enemy = enemyObject->getComponent<EnnemyController>())
    {
        enemy->deathSignal.connect(this, &EnemySpawner::onEnemyDied);
        enemyAlive = true;
        if (auto* prompt = gameObject->getComponent<EnemySpawnerPrompt>())
            prompt->hidePrompt();
    }
}
