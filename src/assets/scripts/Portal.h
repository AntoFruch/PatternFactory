#ifndef COMPONENT_BASED_ARCH_PORTAL_H
#define COMPONENT_BASED_ARCH_PORTAL_H

#include "Engine.h"

#include <SFML/System/Clock.hpp>

class Portal : public ComponentBase<Portal> {
public:
    explicit Portal(std::string scene);

    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void OnTriggerEnter(std::vector<Collider*> hits) override;
    void OnTriggerStay(std::vector<Collider*> hits) override;
    void OnTriggerExit(std::vector<Collider*> hits) override;

private:
    static constexpr float ActivationDelaySeconds = 1.f;

    std::string scene;
    float playerStaySeconds{0.f};
    sf::Clock stayClock;
    bool playerInside{false};
    bool sceneRequested{false};

    static inline bool s_registered = ComponentFactory::Register("Portal",
        {{"scene", ""}},
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
            return std::make_unique<Portal>(attr.at("scene"));
        });
};

#endif // COMPONENT_BASED_ARCH_PORTAL_H
