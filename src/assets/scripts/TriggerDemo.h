//
// Created by Antonin Fruchet on 02/12/2026.
//

#ifndef COMPONENT_BASED_ARCH_TRIGGERDEMO_H
#define COMPONENT_BASED_ARCH_TRIGGERDEMO_H


#include "Engine.h"

class TriggerDemo : public ComponentBase<TriggerDemo> {
public:
    TriggerDemo() = default;
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void OnTriggerEnter(std::vector<Collider*>) override;
    void OnTriggerStay(std::vector<Collider*>) override;
    void OnTriggerExit(std::vector<Collider*>) override;

private:
    static inline bool s_registered = ComponentFactory::Register("TriggerDemo",
        {},
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
            return std::make_unique<TriggerDemo>();
        });
};



#endif //COMPONENT_BASED_ARCH_TRIGGERDEMO_H
