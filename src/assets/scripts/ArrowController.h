//
// Created by Antonin Fruchet on 02/12/2026.
//

#ifndef COMPONENT_BASED_ARCH_ARROWCONTROLLER_H
#define COMPONENT_BASED_ARCH_ARROWCONTROLLER_H


#include "Engine.h"

class ArrowController : public ComponentBase<ArrowController>
{
    bool moving{false};
    sf::Vector2f forceVect{0, 0};
    float lifeTime{1.f};
public:
    ArrowController()=default;
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void OnTriggerEnter(std::vector<Collider*> hits) override;
    void launch(const sf::Vector2f& dir, float force);

private:
    static inline bool s_registered = ComponentFactory::Register("ArrowController",
                                                                 {},
                                                                 [](ComponentFactory::AttributeMap attr) ->
                                                                 std::unique_ptr<Component>
                                                                 {
                                                                     return std::make_unique<ArrowController>();
                                                                 });
};


#endif //COMPONENT_BASED_ARCH_ARROWCONTROLLER_H
