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
The project is a simple 2D App Engine inspired by the "way of coding" of Unity. 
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
(see any component class and [ComponentFactory.h](../src/engine/Components/ComponentFactory.h))
* **Client** : ComponentFactory
* **Injector** : Component
* **Service** : component creation lambda function

### Builder / AbstractFactory
The current scene building system has a huge dependency to XML and it mixes game update logic 
and loading from xml logic. 
I need to use an interface/abstract class SceneBuilder that is realised by specific
implementation (XMLSceneBuilder, JsonSceneBuilder f.e.)
Then use the builder to build a new Scene object. 

Also AppObjects are complex objects, with lot of attributes etc.
So the Builder patter may be useful inside the factory.

### Prototype
A premade gameObject template must be kept in memory after being read for the first time, 
then it is easy to clone it to instantiate it again without parsing an XML file again.  

### Modified Singleton with RAII
`AppContext` class is a sort of Singleton that holds managers and global app data.<br>
This class has been made so the all the data does not depend on a static instance.
First the instance is instantiated in `App` after the window is created, then it is 
destroyed in `App` destructor before the window (and the OpenGL context). So we dont 
have to worry about the order of destruction of static objects and the OpenGL context.
Then the pointer is stored as static pointer in the class so `AppContext` behaves like a Singleton

## Behavioral

### Strategy 
Parser detects the file extension and uses the right derived class to handle the parsing (implemented only for XML but it is quite simple to add a new file format)

### Observer

* **Observable** : Signal
* **Observer** : any class (possible because of the variadic template implementation of Signal class)
* **Subscription** : is made via `Signal::connect`
* **Notification** : is made via `Signal::emit`

The engine uses signals for trigger notifications. Gameplay components can use
the same mechanism to communicate without depending directly on each other's
implementation; see [Signals Between Components](#signals-between-components)
in the User Guide.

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

```text
engine/
├── Animation/                      # Animation state machines and clips
├── Collisions/                     # Collision
├── Components/                     # Built-in components
├── exceptions/                     # Custom engine exceptions
├── Input/                          # Input mapping and event polling
├── Parsing/                        # File parsing strategies
├── Rendering/                      # Render pipeline
├── Scene/                          # GameObjects, transforms, Factories...
├── Engine.h                        # Public API header
├── App.h / App.cpp                 # Application runner and main loop
├── AppContext.h / AppContext.cpp   # Central service locator and manager container
└── Signal.h                        # Signal and observer implementation
```

## Core Engine Architecture (Root Classes)

The root folder of the engine (`src/engine/`) defines the foundational runtime backbone of the application. Rather than dispersing lifecycle control across submodules, the architecture isolates top-level orchestration into two key classes—**`App`** and **`AppContext`**—and exposes a unified public interface through **`Engine.h`**.

The subdirectories provide specialized subsystems (such as rendering, collisions, input, parsing, and scene management), while the root classes govern their initialization, execution ordering, shared state access, and deterministic teardown.

### App

The `App` class ([App.h](../src/engine/App.h), [App.cpp](../src/engine/App.cpp)) serves as the application's central controller and execution driver. It encapsulates the main window, the graphical user interface, and the game loop.

#### Responsibilities & Architecture
- **Window and GUI Lifecycle**: `App` creates and manages the lifetime of the primary SFML window (`sf::RenderWindow`) with a default resolution of $1560 \times 900$, as well as the TGUI interface context (`tgui::Gui`).
- **RAII-Based Context Lifetime**: It owns an instance of `AppContext` as a direct member variable (`mCtx`). Because member variables are initialized in order of declaration, `mCtx` is initialized after `mWindow` and `gui`, and destroyed before them. This guarantees that OpenGL-dependent resources held within `AppContext`'s subsystems are properly cleaned up while the window context is still alive, avoiding undefined behavior and termination crashes.
- **Fixed-Timestep App Loop**: `App::run()` implements a fixed-timestep game loop running at 60 Hz (`TimePerFrame = sf::seconds(1.f / 60.f)`). Accumulated delta time drives logic updates in constant increments to guarantee deterministic physics and gameplay updates, decoupled from the rendering rate.
- **Event Distribution**: In `processEvents()`, window events are gathered. Close and resize events are handled, and input events are routed to the `InputManager` and `RenderManager`.
- **Frame Orchestration**: Each iteration processes pending input events, executes the logical scene update via `SceneManager`, and triggers drawing of all rendered layers followed by buffer display (`mWindow.display()`).
- **Scene Initialization**: The constructor takes a scene file path and requests its asynchronous/deferred loading through `SceneManager::requestLoading(scenePath)`.

---

### AppContext

The `AppContext` class ([AppContext.h](../src/engine/AppContext.h), [AppContext.cpp](../src/engine/AppContext.cpp)) implements a **Modified Singleton** pattern. It acts as the central dependency container owning all subsystem managers.

#### Responsibilities & Architecture
- **Controlled Singleton via RAII**: Traditional static singletons suffer from the *static initialization/destruction order fiasco*, which frequently leads to segmentation faults when releasing GPU/OpenGL textures after the window context is destroyed. To solve this, `AppContext` has a private constructor accessible only to `App` (`friend class App;`). When `App` instantiates `mCtx`, `AppContext` registers its `this` pointer in a static member (`self`). It is accessible application-wide via `AppContext::instance()`, while its lifetime is strictly bound to `App`.
- **Subsystem Orchestration & Ownership**: `AppContext` owns the core engine subsystems using `std::unique_ptr`, managing their instantiation in the correct sequence:
  - `SceneManager`: Manages active scenes, AppObjects, and scene transitions.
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

## Frame Execution and Update Order

`App::run()` owns the main loop. It accumulates elapsed time and runs logical updates with a fixed step of 1/60 second. Rendering happens once after the update loop.

Each fixed update follows this sequence:

1. `App::processEvents()` resets per-frame input action state with `InputManager::beginFrame()`, polls all window events, handles close and resize events, and forwards events to `InputManager` (which also forwards them to TGUI).
2. `App::update()` calls `SceneManager::Update()` with the fixed time step.
3. `SceneManager` updates the current scene, applies any queued scene-loading request, and then attaches queued prefab instanciation to the scene.
4. `Scene::Update()` calls `GameObject::update()` for each object in its owned object list and removes objects marked for destruction after that iteration.
5. `App::render()` calls `RenderManager::renderAll()` and then displays the window. `RenderManager` clears the window, sorts registered renderers by layer and Y position, applies the main camera, draws renderers, and draws the TGUI interface.

A scene load requested during an update is deferred until the end of `SceneManager::Update()`. The current scene is updated first; the new scene is parsed and its objects receive `Start()` before the next update. Prefab instances requested at runtime are likewise queued so they are added after the current scene update.

## GameObject and Component Lifecycle

![Component model and factory UML](img/components.png){ width=75% }

The right `Parser` derived class creates each `GameObject`, reads its transform and active state, and builds its components from resource files (Prefab or Scene Files), it collects the attributes and asks `ComponentFactory::Create()` to make the component. `GameObject::addComponent()` sets the component's parent pointer and stores it in a `std::unique_ptr`, making the GameObject its owner. Components are added in declaration order.

When a scene is first loaded, `SceneManager::applyLoadingRequest()` parses it and calls `Scene::Start()`. `Scene::Start()` calls `start()` on each GameObject in its owned object list; each GameObject calls `Start()` on its components. For runtime prefab instances, `Scene::instantiate()` is responsible for adding the cloned objects and calling `Start()` ensuring objects are started only after ownership has been transferred safely. The object hierarchy is represented by `Transform` parent-child links, while the parsed object list is owned by the scene.

On every scene update, active GameObjects call each component's `Update(elapsedTime)` in component order. An inactive GameObject skips its component updates. `GameObject::destroySelf()` only marks the object; `Scene::Update()` erases marked objects from its list after updating the current list, and their owned components are then destroyed with them. Component destructors should unregister any non-owning pointers they previously registered with managers; for example, `Renderer` unregisters from `RenderManager` and `Collider` unregisters from `CollisionsManager`.

`Component` provides the virtual `Start()` and `Update()` hooks and the parent `gameObject` pointer. `ComponentBase<Derived>` supplies cloning by copying the derived component, which is used by prefab instantiation. A component that relies on another component should normally find and cache it in `Start()`, after the GameObject has all its components attached.

## Subsystem Managers

`AppContext` owns the managers with `std::unique_ptr` and provides application-wide access through `AppContext::instance()`. The managers generally own their data, while components register non-owning pointers with the systems they participate in.

### Scene and Prefab Management

![Scene and prefab subsystem UML](img/sceneSystem.png){ width=60% }

`SceneManager` owns the active `Scene`, holds a non-owning pointer to `Parser`, and queues scene changes and runtime prefab instances. It delegates parsing to the parser and uses its `PrefabManager` to instantiate prototypes. `PrefabManager` caches parsed prefab prototypes by path and returns clones for each use.

### Rendering and Resources

![Rendering and resource subsystem UML](img/renderSystem.png){ width=55% }

`RenderManager` stores non-owning pointers to active `Renderer` components, tracks the main `Camera`, and uses the window and TGUI GUI supplied by `App`. Components register during `Start()` and unregister during destruction. It sorts and draws renderers and updates the camera when the window is resized. `ResourceManager` owns texture and font caches keyed by asset path; renderers obtain textures through it.

### Collisions

![Collision subsystem UML](img/collisionsSystem.png){ width=55% }

`CollisionsManager` tracks non-owning pointers to solid and trigger `Collider` components. Colliders register during `Start()` and unregister during destruction. It resolves movement against solid colliders and provides overlap checks used by trigger colliders to emit enter, stay, and exit signals. Extend the manager when changing collision queries or movement resolution; collider shape synchronization and trigger event timing currently live in `Collider`.

### Input

![Input subsystem UML](img/inputSystem.png){ width=55% }

`InputManager` owns the configured `InputAction` objects and tracks currently pressed keys. `App` calls `beginFrame()` before polling events and forwards each event to the manager. The manager passes events to TGUI and updates action states; scripts retrieve actions by name with `findAction()`. It currently does not support mouse input, but it would be interesting to do so.

### Animation

![Animation subsystem UML](img/animationSystem.png){ width=70% }

`AnimatorTreeManager` caches parsed `AnimatorGraph` objects by path and uses a non-owning `Parser` pointer to load them. Each `Animator` holds a pointer to a cached graph (Flyweight), its current state, and its own parameter values; during `Update()` it advances frames, evaluates transitions, and applies the selected sprite frame to a `Renderer`. Extend graph parsing or graph data for new state-machine features, and extend `Animator` for runtime playback behavior or event handling.

---

## Extending the Engine

### Adding other file format support
For now only parsing in XML is available, but XML is encapsulated in the Parser class hierarchy.

![File parsing subsystem UML](img/fileParsing.png){ width=65% }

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
- **Appplay Logic (C++)**: Behaviors and mechanics are written as modular C++ components in `scripts/`, which attach to AppObjects.

A typical game project structure is organized as follows:
```text
assets/
├── scripts/              # Custom C++ components and gameplay scripts
│   ├── PlayerController.h/.cpp
│   └── CameraBehaviour.h/.cpp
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
A scene file begins with a root `<Scene>` tag and contains any combination of `<AppObject>` definitions and `<Prefab>` references:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<Scene>
    <!-- Background map prefab -->
    <Prefab src="resources/prefabs/background.xml" x="0" y="0"/>

    <!-- Player prefab instance -->
    <Prefab src="resources/prefabs/player.xml" x="200" y="300" label="Player"/>

    <!-- Inline camera entity with components -->
    <AppObject label="MainCamera" x="0" y="0">
        <Components>
            <Component name="Camera"/>
            <Component name="CameraBehaviour" speed="300"/>
        </Components>
    </AppObject>
</Scene>
```

### AppObject Attributes
Each `<AppObject>` can be configured with the following XML attributes:

| Attribute | Type | Default | Description |
|---|---|---|---|
| `label` | string | `""` | Human-readable identifier for debugging and searches. |
| `x`, `y` | float | `0.0` | Local position coordinates relative to the parent. |
| `angle` | float | `0.0` | Local rotation angle in degrees. |
| `sx`, `sy` | float | `1.0` | Local scaling factors along X and Y axes. |
| `active` | boolean | `true` | Whether the object is active upon scene load. |

### Hierarchical Entities (Parent-Child)
AppObjects can be nested inside other AppObjects. Children inherit the world transform (position, rotation, scale) of their parent:

```xml
<AppObject label="Vehicle" x="100" y="100">
    <Components>
        <Component name="Renderer" src="resources/textures/car.png" sprite_w="64" sprite_h="32"/>
    </Components>

    <!-- Child turret inherits vehicle's position and orientation -->
    <AppObject label="Turret" x="16" y="0">
        <Components>
            <Component name="Renderer" src="resources/textures/turret.png" sprite_w="32" sprite_h="16"/>
        </Components>
    </AppObject>
</AppObject>
```

---

## Prefab System

A **Prefab** is a reusable AppObject template saved as an independent XML file in `resources/prefabs/`. Prefabs avoid duplication and allow entities to be instantiated across multiple scenes or dynamically spawned at runtime.

### Defining a Prefab
A prefab XML file has a root `<AppObject>` element containing its components and child objects:

```xml
<!-- resources/prefabs/enemy.xml -->
<?xml version="1.0" encoding="UTF-8"?>
<AppObject label="Enemy" sx="2.0" sy="2.0">
    <Components>
        <Component name="Renderer" src="resources/textures/Soldier-Yellow.png"
                   sprite_w="32" sprite_h="32"
                   anchorX="0" anchorY="3"
                   layer="1"/>
        <Component name="Collider" x="0" y="0" width="16" height="16" trigger="false"/>
        <Component name="Animator" src="resources/animations/EnemyAnimationTree.xml"/>
        <Component name="EnemyAI" patrolSpeed="80"/>
    </Components>
</AppObject>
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

```c++
// Spawn a projectile prefab at runtime
AppObject* projectile = AppContext::instance()
                            ->scene_manager()
                            ->instantiate("resources/prefabs/bullet.xml");
projectile->transform.setLocalPosition(gameObject->transform.getWorldPosition());
```

---

## Writing Custom Components

Appplay behavior is created by writing custom C++ component classes that inherit from `ComponentBase<T>`.

### Step 1: Component Header Declaration
Derive your class from `ComponentBase<YourComponent>`. This template base class provides automatic Prototype cloning (`clone()`) via CRTP. Implement the lifecycle methods and declare the static self-registration member `s_registered`:

```c++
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

`ComponentFactory::Register` takes three parameters: the component name, a map of default attribute values, and a lambda function that constructs the component instance from the actual parsed attribute map.
Though, user still need to convert string to whatever type they need (e.g., `std::stof`, `std::stoi`, etc.) in the lambda.


CLion file template to create a new Component class file in one or two clicks :
```
#parse("C File Header.h")
#[[#ifndef]]# ${INCLUDE_GUARD}
#[[#define]]# ${INCLUDE_GUARD}

${NAMESPACES_OPEN}
#[[#include]]# "Engine.h"

class ${NAME} : public ComponentBase<${NAME}> {
public:
    ${NAME}();
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
private:
    static inline bool s_registered = ComponentFactory::Register("${NAME}",
        {},
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
            return std::make_unique<${NAME}>();
        });
};

${NAMESPACES_CLOSE}

#[[#endif]]# //${INCLUDE_GUARD}

```

### Step 2: Implementation & Lifecycle Hooks
Components participate in standard lifecycle stages:
- **`Start()`**: Invoked once after the entire scene hierarchy and all components have been instantiated. **Always** perform component lookups (`getComponent<T>()`) and input queries here rather than in the constructor.
- **`Update(elapsedTime)`**: Invoked on every fixed-timestep logical frame tick. Implement movement, input processing, and game logic here.

```c++
// scripts/PlayerController.cpp
#include "PlayerController.h"

PlayerController::PlayerController(float speed) : speed(speed) {}

void PlayerController::Start() {
    // 1. Query required components on the same AppObject
    controller = gameObject->getComponent<CharacterController>();
    animator = gameObject->getComponent<Animator>();

    // 2. Fetch input action binding from InputManager
    moveAction = AppContext::instance()->input_manager()->findAction("Move");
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

### Using Signal class

`Signal<Args...>` lets one component announce an event and another component
react to it. Declare a typed signal in the emitter, connect an observer's
member function, and call `emit(...)` when the event occurs:

```cpp
class Enemy : public ComponentBase<Enemy> {
public:
    Signal<> died;

    void die() {
        died.emit();
        gameObject->destroySelf();
    }
};

class Spawner : public ComponentBase<Spawner> {
public:
    void onEnemyDied() { enemyAlive = false; }
    void watch(Enemy* enemy) {
        enemy->died.connect(this, &Spawner::onEnemyDied);
    }

private:
    bool enemyAlive{true};
};
```

The signal's template arguments define the callback signature: `Signal<int>`
connects to a method such as `void onValueChanged(int)`. Connections store a
non-owning observer pointer, so the observer must remain alive while the signal
can be emitted. Make sure to handle disconnection as well so no dangling pointer 
remains in a Signal.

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

The engine provides a collection of built-in components ready to attach to any AppObject via XML:

### Renderer
Renders a 2D textured rectangle or sprite. It uses `ResourceManager` to share textures efficiently and supports sorting layers so perspective depth can be simulated in 2D.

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

### Camera
Controls the view of the window. Typically attached to the player or a dedicated camera AppObject.

```xml
<AppObject label="MainCamera">
    <Components>
        <Component name="Camera"/>
    </Components>
</AppObject>
```
When a `Camera` component is active, its view matches the world position and scale of its parent `AppObject`.

### `Collider`
Defines an oriented bounding box (OBB) hitbox for physical blocking or trigger overlap detection. Hitbox can be rotated but only by rotating is holding gameObject's transform. The `Collider` component is used by the physics engine to detect collisions and overlaps with other colliders.

```xml
<!-- Solid blocking collider -->
<Component name="Collider" x="0" y="0" width="32" height="32" trigger="false"/>

<!-- Trigger detector collider -->
<Component name="Collider" x="0" y="0" width="48" height="48" trigger="true"/>
```

- **`x`, `y`**: Local offset relative to the AppObject's position.
- **`width`, `height`**: Width and height of the hitbox.
- **`trigger`**: If `true`, the collider does not block movement. Instead, it reports overlaps via callback.

#### Trigger Hooks
Component provides three hooks for trigger events that can be overridden in derived classes.
By implementing those methods, you can respond to trigger events when other colliders enter, stay, or exit the trigger area.

```c++
// ================ TriggerDemo.h ================ 
class TriggerDemo : public ComponentBase<TriggerDemo> {
public:
    TriggerDemo() = default;
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void OnTriggerEnter(std::vector<Collider*>) override;
    void OnTriggerStay(std::vector<Collider*>) override;
    void OnTriggerExit(std::vector<Collider*>) override;

private:
    static inline bool s_registered = ComponentFactory::Register("TriggerDemo",
        {},
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
            return std::make_unique<TriggerDemo>();
        });
};

// ================ TriggerDemo.cpp ================ 
void TriggerDemo::Start()
{
    Component::Start();
}

void TriggerDemo::OnTriggerEnter(std::vector<Collider*> hits)
{
    for (const Collider* other : hits)
{
        if (other != nullptr)
            std::cout << std::format("{} entered {}", other->gameObject->getLabel(), gameObject->getLabel()) << std::endl;
    }
}

void TriggerDemo::OnTriggerStay(std::vector<Collider*> hits)
{
    for (const Collider* other : hits)
    {
        if (other != nullptr)
            std::cout << std::format("{} is staying in {}", other->gameObject->getLabel(), gameObject->getLabel()) << std::endl;
    }
}
void TriggerDemo::OnTriggerExit(std::vector<Collider*> hits)
{
    for (const Collider* other : hits)
    {
        if (other != nullptr)
            std::cout << std::format("{} exited {}", other->gameObject->getLabel(), gameObject->getLabel()) << std::endl;
    }
}
```




### `CharacterController`
A kinematic movement helper that relies on a `Collider` component on the same `AppObject`. It handles collision checking against all solid colliders in the scene.

```xml
<Component name="Collider" x="0" y="0" width="16" height="16" trigger="false"/>
<Component name="CharacterController"/>
```

`CharacterController` does NOT provide the `Collider` component itself; it must be added separately.


Move the character safely with:
```c++
controller->move(displacementVector);
```

### `Animator`
Controls sprite frame animations based on an XML animation tree definition. It updates the sprite rectangle of a sibling `Renderer` component on each frame tick.

```xml
<Component name="Animator" src="resources/animations/PlayerAnimationTree.xml"/>
```

- **Requirements**: Requires a `Renderer` component on the same `AppObject`.
- **Key Methods**:
  - `setParam(label, value)`: Updates state machine parameters (`Bool`, `Float`, `Trigger`) to drive transitions.
  - `registerAnimationEvent(state, frame, callback)`: Attaches callback functions to specific animation frames.
*(See [Animation Trees & State Machines](#animation-trees--state-machines) for complete details and code examples on using `setParam` and `registerAnimationEvent`).*

### `UIDocument`
Base component for creating graphical user interfaces powered by TGUI.

`UIDocument` provides the TGUI document lifecycle but does not implement
component cloning. Custom UI components must derive from
`UIDocumentBase<Derived>` (from `Components/UIDocumentBase.h`), which implements
`clone()` with the concrete derived type through CRTP.

```c++
#include "Components/UIDocumentBase.h"

class AppHUD : public UIDocumentBase<AppHUD> {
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
            AppContext::instance()->getWindow()->close();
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

Two main methods are provided to query input states in scripts:
- **`InputAction::ReadValue<Format>()`**: Returns the current value of the action in the specified format (`Vector2f` for directional movement, `boolean` for buttons).
- **`Input::wasPerformedThisFrame()`**: Returns `true` if the action was performed (pressed) during the current frame. Especially used for buttons.

In your component:
```c++
// 1. Fetch action reference (ideally during Start())
InputAction* attackAction = AppContext::instance()->input_manager()->findAction("Attack");
InputAction* moveAction = AppContext::instance()->input_manager()->findAction("Move");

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

```c++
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
   ```c++
   anim->setParam("moving", true);
   anim->setParam("isGrounded", false);
   ```

2. **`Trigger`**:
   - Represents a one-shot action event (e.g., attack swing, receiving damage, jumping).
   - Passed to `setParam` as a boolean (`true`).
   - **Auto-Reset Mechanism**: When an outgoing transition condition evaluates a parameter of type `Trigger` via `Parameter::getValue()`, the engine automatically resets its value back to `false`. This guarantees that the transition is triggered exactly once without requiring the developer to manually reset the trigger in gameplay code.
   ```c++
   // Triggers transition to "Slash" state; automatically resets to false once evaluated
   anim->setParam("attack", true);
   ```

3. **`Float`**:
   - Represents a continuous numerical value.
   - Evaluated against condition thresholds in transitions using comparison operators (`Equals`, `Less`, `Greater`).
   - Ideal for blend trees or multi-directional movement speeds (e.g., walk vs. sprint).
   ```c++
   anim->setParam("speed", 320.0f);      // can trigger transitions based on speed thresholds
   anim->setParam("forwardWalk", 1.0f);  // walks forward
   anim->setParam("forwardWalk", -1.0f); // walks backward
   ```

---

#### 2. Frame Synchronization with `registerAnimationEvent` (Animation Callbacks)

Appplay systems often need to synchronize logic (such as spawning a damage hitbox, triggering sound effects, or initiating entity destruction) with precise animation frames. The `registerAnimationEvent` method registers a callback function to be executed when an animation state hits a specific frame:

```c++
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
```c++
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

    // 3. Death sequence: Destroy the AppObject when the death animation finishes
    anim->registerAnimationEvent("Death", -1, [this]() {
        this->gameObject->destroySelf();
    });
}
```

---

## Scene Transitions & Entity Lifecycle

### Loading a New Scene
Scene changes should be triggered through `SceneManager::requestLoading`. The engine defers loading until the end of the current frame update, ensuring no objects are destroyed while iterating:

```c++
void ExitPortal::onPlayerEnter() {
    AppContext::instance()->scene_manager()->requestLoading("resources/scenes/level2.xml");
}
```

### Destroying AppObjects
To safely remove an entity (e.g., a defeated enemy or expired projectile) without dangling pointer risks:

```c++
// Flags the AppObject for deferred removal at the end of the update cycle
gameObject->destroySelf();
```
