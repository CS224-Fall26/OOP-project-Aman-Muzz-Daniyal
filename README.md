# Teen Talwar

A 2D story game written in C++ with the SFML library. You pick a hero, read through a story, play a minigame, spend your gold in a shop, and fight a boss. Do that three times, and the last boss is the Shadow Lord.

Made by Aman, Muzz and Daniyal as our OOP course project.

---

## The story in one paragraph

The Crystal of Light has been shattered. The Shadow Lord split it into three shards and hid them. You travel through three chapters, win a shard from the boss at the end of each one, and finally face the Shadow Lord himself.

---

## How the game plays

Every chapter follows the same loop:

1. **Story**: you read dialogue scenes and sometimes pick a reply. Some replies give you gold.
2. **Minigame**: a different one each chapter. Win it to earn gold.
3. **Shop**: spend your gold on weapons, armour and trinkets that boost your stats.
4. **Boss fight**: beat the boss to finish the chapter.
5. **Auto-save**: the game saves after each chapter, so you can pick it up later with Continue.

| Chapter | Minigame | Boss |
|---|---|---|
| 1 | Devil's Deep: grab coins, avoid the Evil Aarijs | Forest Guardian |
| 2 | Knightrunners: run and jump over obstacles | Frost Giant |
| 3 | Alchemist: catch the right potions, dodge the nafays | The Shadow Lord |

### The three heroes

| Hero | Special move | Style |
|---|---|---|
| Knight | Shield Bash | Strong and tough |
| Mage | Fireball | Ranged magic damage |
| Rogue | Dash Strike | Fast and agile |

Every hero has four stats: **strength** (hit harder), **defence** (take less damage), **agility** (speed and some special moves) and **vitality** (more health). Items from the shop add to these.

### Controls

| Where | Keys |
|---|---|
| Anywhere | `Esc` pauses and unpauses |
| Menus and story | Mouse clicks on buttons |
| Boss fight | `A`/`D` or arrows to move, `W` or Up to jump, Space or Enter to attack, `Q` for your special move |
| Devil's Deep | `WASD` or arrows |
| Knightrunners | Space to jump |
| Alchemist | Move the mouse |
| Starting a minigame | Click Start or press Enter |

---

## How to run it

### On Windows (easiest)

Double-click `run.bat`. It looks for SFML 2.6 and the g++ compiler on your computer, downloads them if they're missing, compiles the game, and starts it.

### With CMake

You need SFML 2.5 or newer installed, then:

```
mkdir build
cd build
cmake ..
cmake --build .
```

The game must be run from a folder that contains the `assets` folder, because it loads fonts, story text and sprites using relative paths.

### Optional sound

Put `theme.ogg` (background music) and `click.wav` (click sound) in `assets/audio/`. If they're not there, the game just runs silently.

---

## How the code is organised

The code lives in two folders: `include/` has the headers (`.hpp`, the "what this class can do" summaries) and `src/` has the implementations (`.cpp`, the actual code).

### The big idea: the game is a stack of screens

The game is always showing exactly one **screen**: the menu, a story scene, a minigame, the shop, or a boss fight. Each screen is its own class, and they all inherit from one parent called `GameState`. This is called the **state pattern**.

`GameState` is an **abstract class** (a parent class you can't create directly, which forces every child to fill in certain functions). Every screen must provide:

- `handleInput`: react to a key press or click
- `update`: move things forward by a small slice of time
- `draw`: paint the screen

The `Game` class owns the window and holds a pointer to the current screen. Every frame it runs the **game loop** (a loop that repeats about 60 times a second): read input, update, draw. When a screen wants to switch, it calls something like `game->startShop()`, and `Game` swaps in the new screen safely at the end of the frame.

### The screens

| Class | What it is |
|---|---|
| `MenuState` | Title menu: New Game, Continue, Instructions, Exit |
| `HeroSelectState` | Pick Knight, Mage or Rogue |
| `StoryState` | Shows dialogue and choices |
| `MinigameState` | Wraps whichever minigame is active |
| `ShopState` | Buy items with gold |
| `BossState` | The fight (the biggest file) |

### The characters (inheritance)

**Inheritance** means a child class gets everything from its parent and adds its own bits. Here is the family tree:

```
Character               (name, stats, health, position, sprite)
├── Hero                (level, gold, inventory)
│   ├── Knight
│   ├── Mage
│   └── Rogue
├── Enemy               (rewards, picks an action)
│   └── MiniBoss        (has a special attack every few turns)
│       └── FinalBoss   (the Shadow Lord)
└── NPC                 (story characters like Elder Rowan and Mira)
```

`Character` has a function that every child must override, such as `getTitle()`. Heroes also have `useSpecial()`, and the Knight, Mage and Rogue each do something different when it is called. Calling the same function and getting different behaviour depending on the real object is **polymorphism**.

Supporting classes: `Stats` (the four numbers, with `+` overloaded so you can add two sets of stats), `Item` and `Inventory` (what you own and what bonuses it gives), and `CharacterSprite` (loads and draws the picture).

### The minigames

`Minigame` is an abstract parent class. `DevilsDeep`, `Knightrunners` and `Alchemist` inherit from it. `MinigameFactory` is a **factory** (one function that decides which object to build): you give it the chapter number and it hands back the right minigame.

### The story system

The story is not written in C++. It lives in plain text files in `assets/story/` (`chapter1.txt`, `chapter2.txt`, `chapter3.txt`), using simple commands:

- `TITLE`: the chapter name
- `NPC`: introduces a character
- `SCENE`: starts a new scene
- `LINE`: someone speaks
- `CHOICE`: a reply the player can pick, with the response and a gold reward

`StoryManager` reads those files and builds `StoryScene`, `DialogueLine` and `Choice` objects. `StoryState` then displays them. To change the story, you only edit the text files.

### Everything else

| Class | Job |
|---|---|
| `Game` | Owns the window, runs the loop, switches screens, tracks the chapter |
| `SaveManager` | Writes and reads `save.txt` |
| `SoundManager` | Plays music and sounds. It's a **singleton** (only one can exist, reached through `getInstance()`) |
| `Button` | A clickable button used by many screens |

---

## Where to start reading the code

1. `main.cpp`: it's only a few lines.
2. `Game.hpp` and `Game.cpp`: the loop and the chapter flow.
3. `GameState.hpp`: the parent of every screen.
4. `MenuState`, then `HeroSelectState`: simple screens to get comfortable.
5. `assets/story/chapter1.txt`, then `StoryManager` and `StoryState`.
6. `Character`, `Hero`, `Knight`, then `Enemy` and `MiniBoss`.
7. `Minigame`, `MinigameFactory`, then one minigame.
8. `ShopState` and `BossState` last, since they use everything above.

Tip: open the `.hpp` file before the `.cpp` for each class.

---

## Quick glossary

- **Abstract class**: a parent class that can't be created on its own and requires its children to fill in certain functions.
- **Inheritance**: a child class reuses everything from its parent.
- **Polymorphism**: calling the same function on different objects and getting the right behaviour for each.
- **Pointer**: a variable that holds the memory address of an object instead of the object itself. Used when the real type isn't known until the game runs.
- **Game loop**: the loop that reads input, updates, and draws, over and over.
- **Delta time (`dt`)**: the seconds since the last frame, used so things move at the same speed on any computer.
- **Factory**: a function that builds and returns the right kind of object for you.
- **Singleton**: a class that only ever has one instance.
- **SFML**: the library that gives us the window, drawing, keyboard and mouse input, and sound.
