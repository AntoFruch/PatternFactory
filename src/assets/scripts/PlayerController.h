//
// Created by Antonin Fruchet on 02/12/2026.
//

#ifndef COMPONENT_BASED_ARCH_PLAYERCONTROLLER_H
#define COMPONENT_BASED_ARCH_PLAYERCONTROLLER_H


#include "Engine.h"

class PlayerController : public ComponentBase<PlayerController>
{

    const float speed;
    InputAction* moveAction{nullptr};
    InputAction* slashAction{nullptr};
    InputAction* fistAction{nullptr};
    InputAction* bowAction{nullptr};
    InputAction* wandAction{nullptr};
    Animator* animator{nullptr};
    CharacterController* characterController{nullptr};
    GameObject* meleeHitbox{nullptr};
    bool busy;
    sf::Vector2f facingDir{0, 1};

public:
    PlayerController(float speed);
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;


private:
    static inline bool s_registered = ComponentFactory::Register("PlayerController",
         {
             {"speed", "200"}
         },
         [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
                 return std::make_unique<PlayerController>(
                            std::stof(attr.at("speed"))
                    );
         });
};


#endif //COMPONENT_BASED_ARCH_PLAYERCONTROLLER_H
