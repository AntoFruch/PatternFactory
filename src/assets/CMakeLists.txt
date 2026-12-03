add_library(lib_assets
        scripts/CameraBehaviour.cpp
        scripts/CameraBehaviour.h
        scripts/PlayerController.cpp
        scripts/PlayerController.h
        scripts/ArrowController.cpp
        scripts/ArrowController.h
        scripts/EnnemyController.cpp
        scripts/EnnemyController.h
        scripts/MainMenu.cpp
        scripts/MainMenu.h
        scripts/PauseMenu.cpp
        scripts/PauseMenu.h
        scripts/InGameHUD.cpp
        scripts/InGameHUD.h
        scripts/Portal.cpp
        scripts/Portal.h
        scripts/EnemySpawner.cpp
        scripts/EnemySpawner.h
        scripts/SwordAttack.cpp
        scripts/SwordAttack.h
        scripts/EnemySpawnerPrompt.cpp
        scripts/EnemySpawnerPrompt.h
)

target_include_directories(lib_assets PUBLIC .)
target_link_libraries(lib_assets PUBLIC lib_engine sfml-graphics tgui)
