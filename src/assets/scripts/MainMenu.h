//
// Created by Antonin Fruchet on 03/12/2026.
//

#ifndef COMPONENT_BASED_ARCH_MAINMENU_H
#define COMPONENT_BASED_ARCH_MAINMENU_H


#include "Components/UIDocumentBase.h"

#include <TGUI/AllWidgets.hpp>

class MainMenu : public UIDocumentBase<MainMenu> {

public:
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;

private:
    static inline bool s_registered = ComponentFactory::Register("MainMenu",
        {},
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
            return std::make_unique<MainMenu>();
        });
};



#endif //COMPONENT_BASED_ARCH_MAINMENU_H
