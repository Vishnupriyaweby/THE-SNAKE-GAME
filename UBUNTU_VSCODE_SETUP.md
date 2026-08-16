# Snake Game on Ubuntu (VS Code Guide)

## 1) Install required packages on Ubuntu

Open Terminal and run:

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-dev
```

## 2) Open the project in VS Code

From the repository root:

```bash
code /home/runner/work/THE-SNAKE-GAME/THE-SNAKE-GAME
```

## 3) Build the game

In the VS Code terminal (or Ubuntu terminal), run:

```bash
cd /home/runner/work/THE-SNAKE-GAME/THE-SNAKE-GAME
gcc snakegame.c -o snakegame $(sdl2-config --cflags --libs)
```

## 4) Run the game

```bash
./snakegame
```

This starts the game in a GUI window.

## 5) Controls

- Arrow keys or `W A S D`: move snake  
- `R`: restart after game over  
- `Esc`: quit
