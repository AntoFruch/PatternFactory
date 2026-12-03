#ifndef COMPONENT_BASED_ARCH_ENEMYSPAWNERPROMPT_H
#define COMPONENT_BASED_ARCH_ENEMYSPAWNERPROMPT_H

#include "Components/UIDocumentBase.h"

#include <TGUI/AllWidgets.hpp>

class EnemySpawnerPrompt : public UIDocumentBase<EnemySpawnerPrompt> {
public:
    void Start() override;
    void showPrompt();
    void hidePrompt();
private:
    static inline bool s_registered = ComponentFactory::Register("EnemySpawnerPrompt",
        {},
        [](ComponentFactory::AttributeMap) -> std::unique_ptr<Component> {
            return std::make_unique<EnemySpawnerPrompt>();
        });
};

#endif // COMPONENT_BASED_ARCH_ENEMYSPAWNERPROMPT_H
