---
header-includes:
  - \usepackage[english]{babel}
  - \usepackage[en-GB]{datetime2}
  - \usepackage{fancyhdr}
  - \usepackage{float}
  - \usepackage[T1]{fontenc}
  - \usepackage[includehead,headheight=40pt,top=1.5cm,left=2.5cm,bottom=2.5cm,right=2.5cm,headsep=0.5cm]{geometry}
  - \usepackage{graphicx}
  - \usepackage{inconsolata}
  - \usepackage[utf8]{inputenc}
  - \usepackage{sectsty}
  - \usepackage{setspace}
  - \usepackage{xcolor}
  - \setstretch{1.2}
  - \pagestyle{fancy}
  - \fancyhf{}
  - \fancyhead[L]{6II0025 Design Patterns}
  - \fancyhead[R]{\includegraphics[height=40pt]{img/doc-header-img-en.jpg}}
  - \fancyfoot[C]{\thepage}
  - \definecolor{DarkBlue}{RGB}{0,45,114}
  - \sectionfont{\color{DarkBlue}\rmfamily}
  - \subsectionfont{\color{DarkBlue}\rmfamily}
  - \subsubsectionfont{\color{DarkBlue}\rmfamily}
  - \renewcommand{\familydefault}{\sfdefault}
  - \renewcommand{\ttdefault}{zi4}
---


\begin{titlepage}
\centering
\begin{figure}[H]
\centering
\includegraphics[width=0.5\textwidth]{img/doc-title-en.jpg}
\end{figure}
\bigskip
{\LARGE Design Patterns \\}
{\large Semestral Project \\}
\bigskip
{\large First Name Last Name \\}
\end{titlepage}



\clearpage

\tableofcontents

\clearpage



\clearpage
*This template uses the [Pandoc markdown](https://garrettgman.github.io/rmarkdown/authoring_pandoc_markdown.html)*
*format. The linked page contains documentation on formatting the various parts*
*of the document.  The template includes an example of the basic formatting that*
*is sufficient for writing your documentation. Do not change the structure of the*
*document (sections and subsections).  Remove all text formatted in italics after*
*using the template. On the title page defined above, change the author's name*
*only; do not modify the other parts.*



# Problem Description
The project is a simple 2D Game Engine inspired by the "way of coding" of Unity. 
It uses XML (instead of graphical interface in Unity) to design scenes, premade gameObjects and animation trees.
The main goal is to assemble scene and gameObjects in XML and program only components to give those objects specific behaviors.



\clearpage
# General Design

![UML class diagram](img/doc-uml.png "Alternative image description"){ width=40% }



\clearpage
# Design Patterns
The following design patterns are used in the semestral project:
- Dependency Injection
- Builder / Abstract Factory
- Prototype
- Template Method
- Observer
- Composite
- FlyWeight

## Creational
### Dependency Injection
Components self-register with the Component Factory. The parser passes component attributes as a `ComponentFactory::AttributeMap` (`std::unordered_map<std::string, std::string>`), keeping XML types out of the factory interface. A component's registration lambda converts strings to the types required by its constructor.
(see any component class and [ComponentFactory.h](../src/engine/Scene/ComponentFactory.h))
* **Client** : ComponentFactory
* **Injector** : Component
* **Service** : component creation lambda function

### Builder / AbstractFactory
The current scene building system has a huge dependency to XML and it mixes game update logic 
and loading from xml logic. 
I need to use an interface/abstract class SceneBuilder that is realised by specific
implementation (XMLSceneBuilder, JsonSceneBuilder f.e.)
Then use the builder to build a new Scene object. 

Also GameObjects are complex objects, with lot of attributes etc.
So the Builder patter may be useful inside the factory.

### Prototype
A premade gameObject template must be kept in memory after being read for the first time, 
then it is easy to clone it to instantiate it again without parsing an XML file again.  

### Modified Singleton with RAII
`GameContext` class is a sort of Singleton that holds managers and global app data.<br>
This class has been made so the all the data does not depend on a static instance.
First the instance is instantiated in `Game` after the window is created, then it is 
destroyed in `Game` destructor before the window (and the OpenGL context). So we dont 
have to worry about the order of destruction of static objects and the OpenGL context.
Then the pointer is stored as static pointer in the class so `GameContext` behaves like a Singleton

## Behavioral
### Template Method
onEnable(), onDisable(), Awake(), Start(). <br>
Solves a need to clearly separate multiple wave
of action (first building everything, then enabling everything, then starting everything, etc)

### Strategy 
Parser detects the file extension and uses the right derived class to handle the parsing (implemented only for XML but it is quite simple to add a new file format)

### Observer
In the collision system :
* **Observable** : Collider
* **Observer** : The trigger std::function (as it captures the scope from anyone that register 
that std:function, it is like anyone could be the Observer)
* **Subscription** is made via `Collider::setTriggerCallback(...)`
* **Notification** `Collider::update()` looks if the trigger is triggered, and execute the function if needed. Doing so, the object that registered the callback does not need to know the trigger has been executed.

## Structural
### Composite Pattern
Used to define hierarchy between gameObject via their Transforms

### FlyWeight Pattern 
For texture management, at the moment each renderer has is own instance of a texture, which is a waste of memory.<br>
FlyWeight is already used for animation trees, they are parsed and built 
only once, then stored in an unordered map once built. As it is pure 
constant data, one tree can be shared and used by multiple animated object.

\clearpage
# Implementation


## Choice of Programming Language
C++

## Third-Party Libraries
The following libraries and technologies are used in the semestral project:
- SFML  
- PugiXML
- TGUI

*In the individual subsections, describe the libraries and technologies listed*
*above. Add a link to the technology and its version.*

### SFML 
- [direct download link](https://github.com/SFML/SFML/archive/refs/tags/3.0.1.tar.gz)
- **Version** : 3.0.1 
- Simple lib to make a C++ app fast, well documented, high compatibility with everything.

### PugiXML
- [direct download link](https://github.com/zeux/pugixml/releases/download/v1.15/pugixml-1.15.tar.gz)
- **Version** : 1.15
- XML parsing library.

### TGUI 
- [direct download link](https://github.com/texus/TGUI/archive/refs/tags/v1.12.1.tar.gz)
- **Version** : 1.12.1
- UI library based on SFML Rendering engine.
- It also handles other rendering engines, but it's convenient for SFML. 


\clearpage
# Programmer's Guide
_This guide targets developers that want to extend the core engine located in [engine](../src/engine).
While game designers and gameplay scriptwriters develop custom behaviors outside the engine (described 
in the User Guide), engine developers can extend the core capabilities by adding built-in components, 
managing new subsystems, or supporting alternative file formats._

## Engine's Structure

\begin{minipage}{1\textwidth}
\dirtree{%
.1 engine/.
.2 Animation/ \DTcomment{Animation state machines and clips}.
.2 Collisions/ \DTcomment{Collision detection and trigger callbacks}.
.2 Components/ \DTcomment{Built-in entity components}.
.2 exceptions/ \DTcomment{Custom engine exceptions}.
.2 Input/ \DTcomment{Input mapping and event polling}.
.2 Parsing/ \DTcomment{XML and file parsing strategies}.
.2 Rendering/ \DTcomment{Render pipeline and resource caching}.
.2 Scene/ \DTcomment{GameObjects, transforms, and scene graphs}.
.2 Engine.h \DTcomment{Public API facade header}.
.2 Game.h / Game.cpp \DTcomment{Application runner and main loop}.
.2 GameContext.h / GameContext.cpp \DTcomment{Central service locator and manager container}.
}
\end{minipage}

## Core Engine Architecture (Root Classes)

The root folder of the engine (`src/engine/`) defines the foundational runtime backbone of the application. Rather than dispersing lifecycle control across submodules, the architecture isolates top-level orchestration into two key classes—**`Game`** and **`GameContext`**—and exposes a unified public interface through **`Engine.h`**.

The subdirectories provide specialized modular subsystems (such as rendering, collisions, input, parsing, and scene management), while the root classes govern their initialization, execution ordering, shared state access, and deterministic teardown.

### Game

The `Game` class ([Game.h](../src/engine/Game.h), [Game.cpp](../src/engine/Game.cpp)) serves as the application's central controller and execution driver. It encapsulates the main window, the graphical user interface, and the game loop.

#### Responsibilities & Architecture
- **Window and GUI Lifecycle**: `Game` creates and manages the lifetime of the primary SFML window (`sf::RenderWindow`) with a default resolution of $1560 \times 900$, as well as the TGUI interface context (`tgui::Gui`).
- **RAII-Based Context Lifetime**: It owns an instance of `GameContext` as a direct member variable (`mCtx`). Because member variables are initialized in order of declaration, `mCtx` is initialized after `mWindow` and `gui`, and destroyed before them. This guarantees that OpenGL-dependent resources held within `GameContext`'s subsystems are properly cleaned up while the window context is still alive, avoiding undefined behavior and termination crashes.
- **Fixed-Timestep Game Loop**: `Game::run()` implements a fixed-timestep game loop running at 60 Hz (`TimePerFrame = sf::seconds(1.f / 60.f)`). Accumulated delta time drives logic updates in constant increments to guarantee deterministic physics and gameplay updates, decoupled from the rendering rate.
- **Event Distribution**: In `processEvents()`, window events are gathered. Close and resize events are handled, and input events are routed to the `InputManager` and `RenderManager`.
- **Frame Orchestration**: Each iteration processes pending input events, executes the logical scene update via `SceneManager`, and triggers drawing of all rendered layers followed by buffer display (`mWindow.display()`).
- **Scene Initialization**: The constructor takes a scene file path and requests its asynchronous/deferred loading through `SceneManager::requestLoading(scenePath)`.

---

### GameContext

The `GameContext` class ([GameContext.h](../src/engine/GameContext.h), [GameContext.cpp](../src/engine/GameContext.cpp)) implements a **Modified Singleton** pattern. It acts as the central dependency container owning all subsystem managers.

#### Responsibilities & Architecture
- **Controlled Singleton via RAII**: Traditional static singletons suffer from the *static initialization/destruction order fiasco*, which frequently leads to segmentation faults when releasing GPU/OpenGL textures after the window context is destroyed. To solve this, `GameContext` has a private constructor accessible only to `Game` (`friend class Game;`). When `Game` instantiates `mCtx`, `GameContext` registers its `this` pointer in a static member (`self`). It is accessible application-wide via `GameContext::instance()`, while its lifetime is strictly bound to `Game`.
- **Subsystem Orchestration & Ownership**: `GameContext` owns the core engine subsystems using `std::unique_ptr`, managing their instantiation in the correct sequence:
  - `SceneManager`: Manages active scenes, GameObjects, and scene transitions.
  - `InputManager`: Handles action mappings and key/mouse polling.
  - `RenderManager`: Manages camera viewpoints, draw layers, SFML graphics, and TGUI rendering.
  - `ResourceManager`: Implements a Flyweight texture and font cache to avoid redundant asset loads.
  - `AnimatorTreeManager`: Caches and shares animation trees across animated entities.
  - `CollisionsManager`: Handles spatial collision detection and trigger callbacks.
  - `Parser` (instantiated as `ParserDispatcher`): Implements the Strategy pattern for loading scenes, configurations, and prefabs.
- **Non-Owning Context References**: Stores non-owning raw pointers to `sf::RenderWindow*` and `tgui::Gui*`, allowing managers and components to access the active target without circular ownership.

---

### Engine.h (Public API)

The header [Engine.h](../src/engine/Engine.h) acts as the public interface for the whole engine. 
External application entry points (like `mainLauncher.cpp`) and user gameplay scripts only need 
to include `Engine.h` rather than navigating internal folder structures.

---

## Extending the Engine

### Adding other file format support
For now only parsing in XML is available, but XML is encapsulated in the Parser class hierarchy.
Here is how to add new file format support (exemple with JSON): 
1. Create a new `Parser` derived class -> `JSONParser`.
2. Write the parsing logic by implementing `Parser`'s methods
3. In [ParserDispatcher.h](../src/engine/Parsing/ParserDispatcher.h) add the member instance of your new parser:

```c++
class ParserDispatcher : public Parser {
    XMLParser xml;
    JSONParser json; //<-- HERE

public:
    ...
};
```
4. Finally, in [ParserDispatcher.cpp](../src/engine/Parsing/ParserDispatcher.cpp), add the file extension based logic in the `dispatchByExtension` method.
```c++
template <typename Func>
auto ParserDispatcher::dispatchByExtension(std::string_view filePath, Func invoke)
{
    const std::string extension = resolveFileType(filePath);

    if (extension == "xml") {
        return invoke(xml);
    }
    // ADD IF STATEMENT HERE
    if (extension == "json") {
        return invoke(json); //<-- NEW PARSER HERE
    }

    throw IllegalOperationException(std::format("file format {} not supported", extension));
}


```


\clearpage
# User Guide

This guide explains how to design games, assemble scenes, create reusable prefabs, configure inputs and animations, and implement custom gameplay components using the engine.

## Overview & Workflow

The engine follows a **component-based architecture** inspired by Unity, it uses text files for declarative data (to replace a graphical interface).

- **Declarative Data (XML)**: Scenes, prefabs, animation state machines, and input mappings are defined entirely in human-readable XML files located under `resources/`.
- **Gameplay Logic (C++)**: Behaviors and mechanics are written as modular C++ components in `scripts/`, which attach to GameObjects.

A typical game project structure is organized as follows:
```text
assets/
├── scripts/              # Custom C++ components and gameplay scripts
│   ├── PlayerController.h/.cpp
│   ├── CameraBehaviour.h/.cpp
│   └── Assets.h          # Header aggregating all custom components
└── resources/            # Runtime game assets and configuration
    ├── scenes/           # XML scene graphs (e.g., main.xml, level1.xml)
    ├── prefabs/          # Reusable entity templates (e.g., player.xml, enemy.xml)
    ├── textures/         # PNG/JPG sprites and spritesheets
    ├── animations/       # XML animation trees and blend trees
    ├── config/           # input-config.xml action mappings
    └── fonts/            # TTF fonts for UI and text
```

---

## Scene Composition

Scenes are defined in XML files stored under `resources/scenes/`. A scene file represents a hierarchical tree of game entities.

### Scene XML Structure
A scene file begins with a root `<Scene>` tag and contains any combination of `<GameObject>` definitions and `<Prefab>` references:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<Scene>
    <!-- Background map prefab -->
    <Prefab src="resources/prefabs/background.xml" x="0" y="0"/>

    <!-- Player prefab instance -->
    <Prefab src="resources/prefabs/player.xml" x="200" y="300" label="Player"/>

    <!-- Inline camera entity with components -->
    <GameObject label="MainCamera" x="0" y="0">
        <Components>
            <Component name="Camera"/>
            <Component name="CameraBehaviour" speed="300"/>
        </Components>
    </GameObject>
</Scene>
```

### GameObject Attributes
Each `<GameObject>` can be configured with the following XML attributes:

| Attribute | Type | Default | Description |
|---|---|---|---|
| `label` | string | `""` | Human-readable identifier for debugging and searches. |
| `x`, `y` | float | `0.0` | Local position coordinates relative to the parent. |
| `angle` | float | `0.0` | Local rotation angle in degrees. |
| `sx`, `sy` | float | `1.0` | Local scaling factors along X and Y axes. |
| `active` | boolean | `true` | Whether the object is active upon scene load. |

### Hierarchical Entities (Parent-Child)
GameObjects can be nested inside other GameObjects. Children inherit the world transform (position, rotation, scale) of their parent:

```xml
<GameObject label="Vehicle" x="100" y="100">
    <Components>
        <Component name="Renderer" src="resources/textures/car.png" sprite_w="64" sprite_h="32"/>
    </Components>

    <!-- Child turret inherits vehicle's position and orientation -->
    <GameObject label="Turret" x="16" y="0">
        <Components>
            <Component name="Renderer" src="resources/textures/turret.png" sprite_w="32" sprite_h="16"/>
        </Components>
    </GameObject>
</GameObject>
```

---

## Prefab System

A **Prefab** is a reusable GameObject template saved as an independent XML file in `resources/prefabs/`. Prefabs avoid duplication and allow entities to be instantiated across multiple scenes or dynamically spawned at runtime.

### Defining a Prefab
A prefab XML file has a root `<GameObject>` element containing its components and child objects:

```xml
<!-- resources/prefabs/enemy.xml -->
<?xml version="1.0" encoding="UTF-8"?>
<GameObject label="Enemy" sx="2.0" sy="2.0">
    <Components>
        <Component name="Renderer" src="resources/textures/Soldier-Yellow.png"
                   sprite_w="32" sprite_h="32"
                   anchorX="0" anchorY="3"
                   layer="1"/>
        <Component name="Collider" x="0" y="0" width="16" height="16" trigger="false"/>
        <Component name="Animator" src="resources/animations/EnemyAnimationTree.xml"/>
        <Component name="EnemyAI" patrolSpeed="80"/>
    </Components>
</GameObject>
```

### Instantiating Prefabs in Scenes
Prefabs are referenced in scenes using the `<Prefab>` tag. You can override transform attributes (`x`, `y`, `angle`, `sx`, `sy`), `label`, and `active` state at the instantiation point:

```xml
<Scene>
    <Prefab src="resources/prefabs/enemy.xml" label="Enemy_Guard" x="150" y="80"/>
    <Prefab src="resources/prefabs/enemy.xml" label="Enemy_Patrol" x="400" y="200" sx="2.5" sy="2.5"/>
</Scene>
```

### Dynamic Runtime Spawning
To spawn a prefab dynamically from code (e.g., projectiles, loot drops, or dynamically spawned enemies), use `SceneManager::instantiate`:

```cpp
// Spawn a projectile prefab at runtime
GameObject* projectile = GameContext::instance()->scene_manager()->instantiate("resources/prefabs/bullet.xml");
projectile->transform.setLocalPosition(gameObject->transform.getWorldPosition());
```

---

## Writing Custom Components

Gameplay behavior is created by writing custom C++ component classes that inherit from `ComponentBase<T>`.

### Step 1: Component Header Declaration
Derive your class from `ComponentBase<YourComponent>`. This template base class provides automatic Prototype cloning (`clone()`) via CRTP. Implement the lifecycle methods and declare the static self-registration member `s_registered`:

```cpp
// scripts/PlayerController.h
#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include "Engine.h"

class PlayerController : public ComponentBase<PlayerController> {
    float speed{150.0f};
    InputAction* moveAction{nullptr};
    CharacterController* controller{nullptr};
    Animator* animator{nullptr};

public:
    explicit PlayerController(float speed);

    void Start() override;
    void Update(const sf::Time& elapsedTime) override;

private:
    // Self-register to ComponentFactory
    static inline bool s_registered = ComponentFactory::Register(
        "PlayerController",
        {{"speed", "150"}},
        [](ComponentFactory::AttributeMap attributes) -> std::unique_ptr<Component> {
            return std::make_unique<PlayerController>(std::stof(attributes.at("speed")));
        }
    );
};

#endif // PLAYERCONTROLLER_H
```

### Step 2: Implementation & Lifecycle Hooks
Components participate in standard lifecycle stages:
- **`Start()`**: Invoked once after the entire scene hierarchy and all components have been instantiated. **Always** perform component lookups (`getComponent<T>()`) and input queries here rather than in the constructor.
- **`Update(elapsedTime)`**: Invoked on every fixed-timestep logical frame tick. Implement movement, input processing, and game logic here.

```cpp
// scripts/PlayerController.cpp
#include "PlayerController.h"

PlayerController::PlayerController(float speed) : speed(speed) {}

void PlayerController::Start() {
    // 1. Query required components on the same GameObject
    controller = gameObject->getComponent<CharacterController>();
    animator = gameObject->getComponent<Animator>();

    // 2. Fetch input action binding from InputManager
    moveAction = GameContext::instance()->input_manager()->findAction("Move");
}

void PlayerController::Update(const sf::Time& elapsedTime) {
    if (!moveAction) return;

    // Read 2D direction from input system
    auto dir = moveAction->ReadValue<sf::Vector2f>();

    if (dir.length() > 0.0f) {
        dir = dir.normalized();
        
        // Move character using kinematic collision controller
        if (controller) {
            controller->move(dir * speed * elapsedTime.asSeconds());
        } else {
            gameObject->transform.move(dir * speed * elapsedTime.asSeconds());
        }

        // Update animation parameters
        if (animator) {
            animator->setParam("moving", true);
        }
    } else {
        if (animator) {
            animator->setParam("moving", false);
        }
    }
}
```

The registration callback receives plain string attributes, so it does not depend on pugixml. The second `Register` argument declares defaults that the factory adds before calling the callback; attributes explicitly provided by the scene or prefab override them. XML parsing and conversion from XML nodes to runtime data stay inside the parsing layer.

### Step 3: Registration Activation (`Assets.h`)
Because C++ linker optimization may strip unreferenced translation units, ensure that your custom component headers are included in an activation header (such as `scripts/Assets.h`) included in `mainLauncher.cpp`:

```cpp
// scripts/Assets.h
#ifndef ASSETS_H
#define ASSETS_H

#include "PlayerController.h"
#include "CameraBehaviour.h"
// Include all custom gameplay component headers here

#endif // ASSETS_H
```
OR

Force the linking of all files by putting those lines in the main executable CMakeList.txt : 
```cmake
if(APPLE)
    # ── macOS (ld) ────────────────────────────────────────────────────────────
    target_link_options(mainLauncher PRIVATE
            -Wl,-force_load,$<TARGET_FILE:lib_engine>
            -Wl,-force_load,$<TARGET_FILE:lib_assets>
    )

elseif(WIN32)
    # ── Windows ───────────────────────────────────────────────────────────────
    if(MSVC)
        # Cas 1 : Visual Studio / MSVC
        target_link_options(mainLauncher PRIVATE
                /WHOLEARCHIVE:$<TARGET_FILE:lib_engine>
                /WHOLEARCHIVE:$<TARGET_FILE:lib_assets>
        )
    elseif(MINGW OR CYGWIN OR CMAKE_COMPILER_IS_GNUCC)
        # Cas 2 : MinGW / GCC sur Windows
        target_link_options(mainLauncher PRIVATE
                -Wl,--whole-archive
                $<TARGET_FILE:lib_engine>
                $<TARGET_FILE:lib_assets>
                -Wl,--no-whole-archive
        )
    endif()

else()
    # ── Linux / Autres (GNU ld / lld) ─────────────────────────────────────────
    target_link_options(mainLauncher PRIVATE
            -Wl,--whole-archive
            $<TARGET_FILE:lib_engine>
            $<TARGET_FILE:lib_assets>
            -Wl,--no-whole-archive
    )
endif()
```
---

## Built-in Components Reference

The engine provides a collection of built-in components ready to attach to any GameObject via XML:

### `Renderer`
Renders a 2D textured rectangle or sprite. It integrates with `ResourceManager` to share textures efficiently and supports sorting layers.

```xml
<Component name="Renderer"
           src="resources/textures/Soldier-Yellow.png"
           sprite_w="32" sprite_h="32"
           anchorX="0" anchorY="3"
           layer="1"
           sortOffsetY="0"/>
```

- **`src`**: Relative path to the texture image.
- **`sprite_w`, `sprite_h`**: Width and height of the individual sprite sub-rectangle (in pixels).
- **`anchorX`, `anchorY`**: Offset origin for rotation and alignment.
- **`layer`**: Render pass layer index (lower values draw first).
- **`sortOffsetY`**: Vertical offset added to the entity's Y position for perspective-correct Y-sorting (sprites with lower Y render behind sprites with higher Y).

### `Camera`
Controls the view of the window. Typically attached to the player or a dedicated camera GameObject.

```xml
<GameObject label="MainCamera">
    <Components>
        <Component name="Camera"/>
    </Components>
</GameObject>
```
When a `Camera` component is active, its view matches the world position and scale of its parent `GameObject`.

### `Collider`
Defines an oriented bounding box (OBB) hitbox for physical blocking or trigger overlap detection.

```xml
<!-- Solid blocking collider -->
<Component name="Collider" x="0" y="0" width="32" height="32" trigger="false"/>

<!-- Trigger detector collider -->
<Component name="Collider" x="0" y="0" width="48" height="48" trigger="true"/>
```

- **`x`, `y`**: Local offset relative to the GameObject's position.
- **`width`, `height`**: Width and height of the hitbox.
- **`trigger`**: If `true`, the collider does not block movement. Instead, it reports overlaps via callback.

#### Handling Trigger Callbacks
In your custom component's `Start()` method:
```cpp
void CollectibleItem::Start() {
    auto* col = gameObject->getComponent<Collider>();
    if (col && col->isTrigger()) {
        col->setTriggerCallback([this](const std::vector<Collider*>& hits, Collider* self) {
            for (auto* other : hits) {
                if (other->gameObject->getLabel() == "Player") {
                    this->collect();
                    break;
                }
            }
        });
    }
}
```

### `CharacterController`
A kinematic movement helper that relies on a `Collider` component on the same `GameObject`. It handles collision checking against all solid colliders in the scene.

```xml
<Component name="Collider" x="0" y="0" width="16" height="16" trigger="false"/>
<Component name="CharacterController"/>
```

Move the character safely in code:
```cpp
controller->move(displacementVector);
```

### `Animator`
Controls sprite frame animations based on an XML animation tree definition. It updates the sprite rectangle of a sibling `Renderer` component on each frame tick.

```xml
<Component name="Animator" src="resources/animations/PlayerAnimationTree.xml"/>
```

- **Requirements**: Requires a `Renderer` component on the same `GameObject`.
- **Key Methods**:
  - `setParam(label, value)`: Updates state machine parameters (`Bool`, `Float`, `Trigger`) to drive transitions.
  - `registerAnimationEvent(state, frame, callback)`: Attaches callback functions to specific animation frames.
*(See [Animation Trees & State Machines](#animation-trees--state-machines) for complete details and code examples on using `setParam` and `registerAnimationEvent`).*

### `UIDocument`
Base component for creating graphical user interfaces powered by TGUI.

```cpp
class GameHUD : public UIDocument {
    tgui::Label::Ptr scoreLabel;

public:
    void Start() override {
        UIDocument::Start();

        scoreLabel = tgui::Label::create("Score: 0");
        scoreLabel->setPosition("20", "20");
        scoreLabel->setTextSize(18);
        addElement(scoreLabel, "ScoreLabel");

        auto exitBtn = tgui::Button::create("Quit");
        exitBtn->setPosition("100% - 120", "20");
        exitBtn->setSize(100, 35);
        exitBtn->onPress([]() {
            GameContext::instance()->getWindow()->close();
        });
        addElement(exitBtn, "QuitBtn");
    }

    void setScore(int score) {
        scoreLabel->setText("Score: " + std::to_string(score));
    }
};
```

---

## Input Configuration

Input actions and hardware keybindings are declared in `resources/config/input-config.xml`. This decouples gameplay actions from physical keys.

### Defining Actions in XML
Two action types are supported:
- **`Vector2D`**: Four-directional 2D axis (e.g., ZQSD or WASD movement).
- **`Button`**: Single key press or action trigger (e.g., Attack, Jump, Interact).

```xml
<!-- resources/config/input-config.xml -->
<?xml version="1.0" encoding="UTF-8"?>
<InputActions>
    <!-- Directional Vector2D Action -->
    <Action label="Move" type="Vector2D">
        <binding>
            <up bind="Z"/>
            <down bind="S"/>
            <left bind="Q"/>
            <right bind="D"/>
        </binding>
    </Action>

    <!-- Single Button Actions -->
    <Action label="Attack" type="Button">
        <binding bind="Space"/>
    </Action>
    <Action label="Interact" type="Button">
        <binding bind="E"/>
    </Action>
</InputActions>
```

### Querying Inputs in Scripts
In your component:
```cpp
// 1. Fetch action reference (ideally during Start())
InputAction* attackAction = GameContext::instance()->input_manager()->findAction("Attack");
InputAction* moveAction = GameContext::instance()->input_manager()->findAction("Move");

// 2. Read directional vector
sf::Vector2f dir = moveAction->ReadValue<sf::Vector2f>();

// 3. Detect single-frame button press
if (attackAction && attackAction->wasPerformedThisFrame()) {
    triggerAttack();
}
```

---

## Animation Trees & State Machines

Sprite animations and transitions are managed through XML animation trees stored in `resources/animations/`.

### Animation Tree Structure
An animation tree consists of parameters, an entry state, and states containing frame slicing parameters and conditional transitions:

```xml
<!-- resources/animations/PlayerAnimationTree.xml -->
<?xml version="1.0" encoding="UTF-8"?>
<AnimationTree label="PlayerAnimator">
    <!-- Parameters controlling state transitions -->
    <Parameters>
        <Parameter label="moving" default="false" type="Bool"/>
        <Parameter label="attack" default="false" type="Trigger"/>
        <Parameter label="speed" default="0.0" type="Float"/>
    </Parameters>

    <!-- Initial state when entity spawns -->
    <EntryState label="Idle"/>

    <Tree>
        <!-- Idle State -->
        <Animation label="Idle" startx="0" starty="0" length="2" frameDuration="300" loop="true" breakable="true">
            <Transition to="Move">
                <Condition parameter="moving" value="true"/>
            </Transition>
            <Transition to="Slash">
                <Condition parameter="attack" value="true"/>
            </Transition>
        </Animation>

        <!-- Move State -->
        <Animation label="Move" startx="2" starty="0" length="4" frameDuration="120" loop="true" breakable="true">
            <Transition to="Idle">
                <Condition parameter="moving" value="false"/>
            </Transition>
            <Transition to="Slash">
                <Condition parameter="attack" value="true"/>
            </Transition>
        </Animation>

        <!-- Slash State (Non-breakable, plays full length) -->
        <Animation label="Slash" startx="6" starty="0" length="3" frameDuration="80" loop="false" breakable="false">
            <Transition to="Idle">
                <Condition parameter="moving" value="false"/>
            </Transition>
            <Transition to="Move">
                <Condition parameter="moving" value="true"/>
            </Transition>
        </Animation>
    </Tree>
</AnimationTree>
```

### State Configuration Attributes
- **`startx`, `starty`**: Grid coordinates (index multiplied by sprite size) on the texture spritesheet.
- **`length`**: Number of consecutive animation frames.
- **`frameDuration`**: Frame duration in milliseconds.
- **`loop`**: Whether the animation repeats infinitely.
- **`breakable`**: If `false`, transitions to other states will not occur until the animation completes all frames.

### Interfacing with Animator from Scripts

Custom gameplay scripts interact with the animation system through two primary methods: **`setParam`** (driving transitions) and **`registerAnimationEvent`** (registering frame-synchronized callbacks).

#### 1. Controlling State Machine Parameters with `setParam`

Transitions between states in the animation tree depend on parameter conditions evaluated at runtime. The `setParam` method allows C++ gameplay scripts to update these values dynamically:

```cpp
void setParam(const std::string& label, const std::variant<bool, float>& value);
```

- **Method Parameters**:
  - `label`: The exact name of the parameter as defined in the `<Parameters>` block of the `<AnimationTree>` XML file. If the specified label does not exist in the graph, the method safely ignores the call without throwing.
  - `value`: A `std::variant<bool, float>` representing the new parameter state.

##### Supported Parameter Types & Behaviors:
1. **`Bool`**:
   - Represents a persistent boolean flag (`true` or `false`).
   - Stays at its assigned value until explicitly modified again by code.
   - Ideal for continuous states such as locomotion or grounding.
   ```cpp
   anim->setParam("moving", true);
   anim->setParam("isGrounded", false);
   ```

2. **`Trigger`**:
   - Represents a one-shot action event (e.g., attack swing, receiving damage, jumping).
   - Passed to `setParam` as a boolean (`true`).
   - **Auto-Reset Mechanism**: When an outgoing transition condition evaluates a parameter of type `Trigger` via `Parameter::getValue()`, the engine automatically resets its value back to `false`. This guarantees that the transition is triggered exactly once without requiring the developer to manually reset the trigger in gameplay code.
   ```cpp
   // Triggers transition to "Slash" state; automatically resets to false once evaluated
   anim->setParam("attack", true);
   ```

3. **`Float`**:
   - Represents a continuous numerical value.
   - Evaluated against condition thresholds in transitions using comparison operators (`Equals`, `Less`, `Greater`).
   - Ideal for blend trees or multi-directional movement speeds (e.g., walk vs. sprint).
   ```cpp
   anim->setParam("speed", 320.0f);
   anim->setParam("forwardWalk", 1.0f);
   ```

---

#### 2. Frame Synchronization with `registerAnimationEvent` (Animation Callbacks)

Gameplay systems often need to synchronize logic (such as spawning a damage hitbox, triggering sound effects, or initiating entity destruction) with precise animation frames. The `registerAnimationEvent` method registers a callback function to be executed when an animation state hits a specific frame:

```cpp
using EventCallback = std::function<void()>;
void registerAnimationEvent(const std::string& animationState, int triggerFrame, EventCallback cbFunc);
```

- **Method Parameters**:
  - `animationState`: The string identifier of the target animation state (e.g., `"Slash"`, `"Hit"`, `"Death"`). If `animationState` does not exist in the parsed animation graph, `registerAnimationEvent` throws an `IllegalOperationException` indicating that the requested animation state does not exist.
  - `triggerFrame`: The frame index within the animation sequence at which the callback should execute:
    - **Specific Frame (`triggerFrame >= 0`)**: A zero-based index relative to the state's `startx`. For example, `0` triggers on the very first frame of the animation, and `2` triggers on the 3rd frame.
    - **End of Animation (`triggerFrame < 0`)**: Passing a negative integer (such as `-1`) automatically resolves to the **last frame** of the state (`length - 1`). This is particularly useful for end-of-action cleanup (e.g., removing a corpse after a death animation or unlocking player controls after an unskippable sequence).
  - `cbFunc`: An `std::function<void()>` callback (lambda expression, free function, or `std::bind`).

##### Practical Example:
```cpp
void PlayerCombat::Start() {
    auto* anim = gameObject->getComponent<Animator>();
    if (!anim) return;

    // 1. Mid-animation callback: Deal damage at frame 2 of the 4-frame "Slash" animation
    anim->registerAnimationEvent("Slash", 2, [this]() {
        this->spawnAttackHitbox();
    });

    // 2. End-of-animation callback: Pass -1 to automatically bind to the last frame
    anim->registerAnimationEvent("Slash", -1, [this]() {
        this->isAttacking = false; // Re-enable movement or combo input
    });

    // 3. Death sequence: Destroy the GameObject when the death animation finishes
    anim->registerAnimationEvent("Death", -1, [this]() {
        this->gameObject->destroySelf();
    });
}
```

---

## Scene Transitions & Entity Lifecycle

### Loading a New Scene
Scene changes should be triggered through `SceneManager::requestLoading`. The engine defers loading until the end of the current frame update, ensuring no objects are destroyed while iterating:

```cpp
void ExitPortal::onPlayerEnter() {
    GameContext::instance()->scene_manager()->requestLoading("resources/scenes/level2.xml");
}
```

### Destroying GameObjects
To safely remove an entity (e.g., a defeated enemy or expired projectile) without dangling pointer risks:

```cpp
// Flags the GameObject for deferred removal at the end of the frame
gameObject->destroySelf();
```
