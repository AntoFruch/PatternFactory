#include "SwordAttack.h"

#include "EnnemyController.h"

void SwordAttack::Start()
{
    Component::Start();
}

void SwordAttack::OnTriggerEnter(std::vector<Collider*> hits)
{
    damageEnemies(hits);
}

void SwordAttack::OnTriggerStay(std::vector<Collider*> hits)
{
    damageEnemies(hits);
}

void SwordAttack::damageEnemies(const std::vector<Collider*>& hits)
{
    for (Collider* collider : hits)
    {
        if (collider == nullptr || collider->gameObject == nullptr)
            continue;

        if (auto* enemy = collider->gameObject->getComponent<EnnemyController>();
            enemy != nullptr && damagedEnemies.insert(enemy).second)
        {
            enemy->takeDamage();
        }
    }
}
