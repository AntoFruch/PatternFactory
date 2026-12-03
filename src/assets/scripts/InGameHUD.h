#ifndef COMPONENT_BASED_ARCH_INGAMEHUD_H
#define COMPONENT_BASED_ARCH_INGAMEHUD_H

#include "Components/UIDocumentBase.h"

#include <TGUI/AllWidgets.hpp>

class InGameHUD : public UIDocumentBase<InGameHUD> {
public:
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;

private:
    static inline bool s_registered = ComponentFactory::Register("InGameHUD",
        {},
        [](ComponentFactory::AttributeMap) -> std::unique_ptr<Component> {
            return std::make_unique<InGameHUD>();
        });
};

#endif // COMPONENT_BASED_ARCH_INGAMEHUD_H
