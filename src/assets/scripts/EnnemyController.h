#ifndef COMPONENT_BASED_ARCH_ENNEMYCONTROLLER_H
#define COMPONENT_BASED_ARCH_ENNEMYCONTROLLER_H

#include "Engine.h"

#include "Signal.h"

class EnnemyController : public ComponentBase<EnnemyController>
{
    int hp{3};
    Animator* animator{nullptr};
    bool dying{false};
    bool deathNotified{false};

public:
    Signal<> deathSignal;

    EnnemyController() = default;
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void takeDamage();

private:
    static inline bool s_registered = ComponentFactory::Register("EnnemyController", {},
        [](ComponentFactory::AttributeMap) -> std::unique_ptr<Component> {
            return std::make_unique<EnnemyController>();
        });
};

#endif // COMPONENT_BASED_ARCH_ENNEMYCONTROLLER_H
