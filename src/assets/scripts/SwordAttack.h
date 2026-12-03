#ifndef COMPONENT_BASED_ARCH_SWORDATTACK_H
#define COMPONENT_BASED_ARCH_SWORDATTACK_H

#include "Engine.h"

#include <unordered_set>

class EnnemyController;

class SwordAttack : public ComponentBase<SwordAttack> {
public:
    void Start() override;
    void OnTriggerEnter(std::vector<Collider*> hits) override;
    void OnTriggerStay(std::vector<Collider*> hits) override;

private:
    std::unordered_set<EnnemyController*> damagedEnemies;

    void damageEnemies(const std::vector<Collider*>& hits);

    static inline bool s_registered = ComponentFactory::Register("SwordAttack",
        {},
        [](ComponentFactory::AttributeMap) -> std::unique_ptr<Component> {
            return std::make_unique<SwordAttack>();
        });
};

#endif // COMPONENT_BASED_ARCH_SWORDATTACK_H
