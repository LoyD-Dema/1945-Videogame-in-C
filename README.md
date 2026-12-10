<div align="center">

# 1945

### A top-down shoot 'em up written in **C** with **raylib**

![Language](https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white)
![Library](https://img.shields.io/badge/library-raylib-black)
![Genre](https://img.shields.io/badge/genre-Shoot%20'em%20up-red)
![School](https://img.shields.io/badge/school-AIV-orange)

</div>

---

## Table of Contents

- [About the Project](#about-the-project)
- [Gameplay Video](#gameplay-video)
- [Game Description](#game-description)
- [Controls](#controls)
- [Screenshots](#screenshots)
- [Build and Run](#build-and-run)
- [About the C Language Usage](#about-the-c-language-usage)
- [Credits](#credits)

---

## About the Project

**1945** is an exam project developed at **Accademia Italiana Videogiochi (AIV)**.

The goal of the project is to **explore and demonstrate the use of the C programming language** in the context of game development, using the [raylib](https://www.raylib.com/) library for graphics, input and audio.

| | |
|---|---|
| **Author** | _Lorenzo De Martino_ |
| **School** | Accademia Italiana Videogiochi (AIV) |
| **Course** | _Videogame Programming_ |
| **Academic year** | _2026/2027_ |

---

## Gameplay Video

> 🎬 **Watch the full gameplay on YouTube**

[![1945 Gameplay Video](docs/images/video_thumbnail.png)](https://youtu.be/7DAge9pqFK4)

**Link:** https://youtu.be/7DAge9pqFK4

---

## Game Description

**1945** is a classic **top-down shoot 'em up**.

Enemy helicopters swarm the screen and open fire on you. Your job is to **shoot them down** to earn points: the more enemies you destroy, the **higher your score**.

Occasionally a **boss fight** appears.

### Features

- Fast-paced top-down shooting
- Enemy helicopters that attack the player
- Score system
- **Boss Fight**
- Audio with mute/unmute option
- Main menu
- Game over

---

## Controls

| Action | Key |
|:--|:--:|
| **MOVE** | `W` `A` `S` `D` |
| **SHOOT** | `SPACE` |
| **MUTE / UNMUTE AUDIO** | `P` |
| **SELECT** | `ENTER` |

---

## Screenshots

| Main Menu | Gameplay |
|:--:|:--:|
| ![Main Menu](docs/images/main_menu.png) | ![Gameplay](docs/images/game.png) |

| Boss Fight | Game Over |
|:--:|:--:|
| ![Boss Fight](docs/images/boss.png) | ![Game Over](docs/images/game_over.png) |

---

## Build and Run

### Quick Start (no build required)

The easiest way to play is to download the **ready-to-run version** of the game. You do **not** need to clone the repository or compile anything.

1. Go to the [**Releases**](https://github.com/LoyD-Dema/1945-Videogame-in-C/releases) page of this repository.
2. In the latest release, open the **Assets** section and click on the game file: **`1945.zip`**. The download starts right away.
3. Extract the `.zip` anywhere on your computer (Windows).
4. Open the extracted folder and run **`1945-App.exe`**.

> **Important:** do **not** use the green **Code → Download ZIP** button, nor the **Source code (zip)** files listed in Assets: they contain only the source code, not the playable game.

> **Important:** `1945-App.exe` needs **`raylib.dll`**, **`vcruntime140.dll`** and the **`resources`** folder to stay in the **same folder**. Do not move or delete them.

### Build from Source

If you prefer to compile the game yourself, follow the steps below.

#### Requirements

- A **C compiler**
- [**CMake**](https://cmake.org/) (version **4.0** or newer)

#### Build
Click the Build button in VS Code or use the command:
```bash
cmake -B build
```

#### Run
Click the Run button in VS Code or use the command:
```bash
cd build
cd Debug
1945-App.exe
```
---

## About the C Language Usage

This project was built to **examine the usage of the C language by developing a videogame**.

raylib provides graphics, input and audio. On top of it, the project includes several **core systems written in C**, which together work as a small custom **"engine"**. The main ones are summarized below.

| System | Purpose |
|:--|:--|
| **Custom collections library** | Generic `Vector` and `Queue` data structures |
| **Collision system** | Detects and handles collisions between game objects |
| **Sprite drawing system** | Handles how sprites are drawn on screen |
| **Animation system** | Handles sprite animations |

### Custom Collections Library (`Vector` and `Queue`)

**File:** `include/utilities/my_collection.h`

A **custom library** for collections, implemented as a **single header file (`.h`)**, containing:

- **`VectorList`**: a dynamic array
- **`Queue`**: a FIFO (first in, first out) queue

Both collections are **generic**: the size of the items is given at creation (`itemSize`) and the items are handled as `void*`, so they can store any type of data.

They are mostly used inside **`Game`**, **`Player`** and **`Enemy`**.

Memory is managed explicitly: every collection is initialized with a `Create` function and released with a `Destroy` function.

| | `Queue` | `VectorList` |
|:--|:--|:--|
| **Create** | `myCol_CreateQueue` | `myCol_CreateVectorList` |
| **Add** | `myCol_Enqueue` | `myCol_AddToVectorList` |
| **Get / Remove** | `myCol_Dequeue` | `myCol_GetItemFromVectorList`, `myCol_RemoveItemAtVectorList`, `myCol_RemoveItemFromVectorList` |
| **Info** | `myCol_QueueCount`, `myCol_QueueCapacity` | `myCol_VectorListCount`, `myCol_VectorListCapacity` |
| **Destroy** | `myCol_DestroyQueue` | `myCol_DestroyVectorList` |

`myCol_RemoveItemFromVectorList` receives a **comparator function pointer**, so the caller decides how items are compared.

### Collision System

**File:** `include/engine/physic.h`

A dedicated system that **manages collisions** between the objects of the game.

Each game object that can collide has a **`BoxCollider_t`**, which contains:

- a **`Rectangle`** (the collider itself) and an **`offset`** used to position it
- a **`layer`** and a **`mask`**, to organize which objects can collide
- an **`onHit` callback**, called when a collision happens, which receives the two colliders involved
- an **`owner`** pointer (`void*`) to the object the collider belongs to
- an **`isActive`** flag

The available layers are **`Player`**, **`Enemy`**, **`PlayerBullet`** and **`EnemyBullet`**, defined as an `enum` of bit flags.

Colliders are registered with `AddCollider`, removed with `RemoveCollider`, and `CheckCollision` checks them all. The `SET_COLLIDER_POS` macro moves a collider according to the position of its object.

### Sprite Drawing System

**File:** `include/engine/spriteHandler.h`

A dedicated system that **manages how sprites are drawn**.

A **`Sprite_t`** describes a region of a texture atlas (`x`, `y`, `width`, `height`) together with a **pivot**. Ready-to-use pivot macros are provided, such as `CENTERED_PIVOT` and `TOP_LEFT_PIVOT`.

The system provides a few functions to draw a sprite in different ways:

- **`DrawSprite`**: draws a sprite
- **`DrawSpriteScaled`**: draws a sprite with a custom scale
- **`DrawSpriteTiled`**: draws a sprite repeated over an area
- **`ChangeScale`** / **`GetScale`**: change and read the scale

### Animation System

**File:** `include/engine/animation.h`

A dedicated system that **manages sprite animations**.

Each game object has its **own `Anim_t`**, so every object can be animated **independently** from the others.

An animation is set with `InitAnimation` (looping or not, number of frames, time per frame) and advanced with `UpdateAnimation`. It also supports an **`onFinish` callback**, called when the animation ends, and an `owner` pointer (`void*`) to the object that owns it.

### C Techniques Used

Some techniques of the C language appear across all these systems:

- **`void*` for generic code**: collections and `owner` pointers
- **Function pointers as callbacks**: `onHit`, `onFinish` and the comparator of the collections
- **Explicit memory management**: `Create` / `Destroy` pairs
- **`enum` with bit flags**: collision layers
- **Macros**: pivots and collider positioning
- **Header files with include guards**: one interface per system

---

## Credits

- **raylib** by Ramon Santamaria (@raysan5) — https://www.raylib.com/
- **Accademia Italiana Videogiochi (AIV)**

---
<div align="center">

[![AIV](docs/images/aiv_logo.png)](https://www.aiv01.it)

Developed in **C** at **Accademia Italiana Videogiochi (AIV)**

</div>
