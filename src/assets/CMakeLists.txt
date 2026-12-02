add_library(lib_assets
        scripts/CameraBehaviour.cpp
        scripts/CameraBehaviour.h
        scripts/PlayerController.cpp
        scripts/PlayerController.h
        scripts/TriggerDemo.cpp
        scripts/TriggerDemo.h
)

target_include_directories(lib_assets PUBLIC .)
target_link_libraries(lib_assets PUBLIC lib_engine sfml-graphics tgui)
