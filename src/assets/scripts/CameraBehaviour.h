//
// Created by Antonin Fruchet on 22/10/2026.
//

#ifndef COMPONENT_BASED_ARCH_CAMERABEHAVIOUR_H
#define COMPONENT_BASED_ARCH_CAMERABEHAVIOUR_H

#include "Engine.h"

class CameraBehaviour : public ComponentBase<CameraBehaviour>
{
    const float speed;
    InputAction* moveAction;

public:
    explicit CameraBehaviour(float speed);

    void Start() override;
    void Update(const sf::Time& elapsedTime) override;

private:
    static inline bool s_registered =
        ComponentFactory::Register("CameraBehaviour",
           {{"speed", "300"}},
           [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component>
           {
               return std::make_unique<CameraBehaviour>(std::stof(attr.at("speed")));
           });
};


#endif //COMPONENT_BASED_ARCH_CAMERABEHAVIOUR_H
