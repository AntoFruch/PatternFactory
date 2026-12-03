#ifndef COMPONENT_BASED_ARCH_PAUSEMENU_H
#define COMPONENT_BASED_ARCH_PAUSEMENU_H

#include "Engine.h"
#include <TGUI/AllWidgets.hpp>

class PauseMenu : public UIDocumentBase<PauseMenu> {
public:
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;

private:
    InputAction* pauseAction{nullptr};

    static inline bool s_registered = ComponentFactory::Register("PauseMenu",
        {},
        [](ComponentFactory::AttributeMap) -> std::unique_ptr<Component> {
            return std::make_unique<PauseMenu>();
        });
};

#endif // COMPONENT_BASED_ARCH_PAUSEMENU_H
