#ifndef COMPONENT_BASED_ARCH_ENEMYSPAWNER_H
#define COMPONENT_BASED_ARCH_ENEMYSPAWNER_H

#include "Engine.h"

class EnemySpawnerPrompt;

class EnemySpawner : public ComponentBase<EnemySpawner> {
public:
    EnemySpawner(std::string enemyPrefab, sf::Vector2f spawnPosition);

    void Start() override;
    void OnTriggerEnter(std::vector<Collider*> hits) override;

private:
    std::string enemyPrefab;
    sf::Vector2f spawnPosition;
    bool enemyAlive{false};

    void onEnemyDied();
    void spawnEnemy();

    static inline bool s_registered = ComponentFactory::Register("EnemySpawner",
        {{"enemy", ""}, {"spawnX", "0"}, {"spawnY", "0"}},
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
            return std::make_unique<EnemySpawner>(
                attr.at("enemy"),
                sf::Vector2f{std::stof(attr.at("spawnX")), std::stof(attr.at("spawnY"))});
        });
};

#endif // COMPONENT_BASED_ARCH_ENEMYSPAWNER_H
