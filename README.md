![2048 demo](assets/demo.gif)
# wong-kar-wai

A terminal-based 2048 game written in C with ncurses.

## Features

- Classic 4x4 2048 gameplay with sliding and merging tiles.
- Colored tiles and ASCII art title screens.
- Main menu, win screen, lose screen, and restart support.
- Terminal resize handling with automatic redraw.
- Small terminal detection with an on-screen warning.
- Non-blocking input in menus and blocking input during gameplay.
- Custom `libft` library included in the repository.

## Requirements

- A C compiler (`cc`)
- `make`
- ncurses development library (`libncurses`)

On Ubuntu/Debian, install ncurses with:

```bash
sudo apt install libncurses-dev
```

## Build

```bash
make
```

Other useful targets:

```bash
make re      # Clean and rebuild
make clean   # Remove object files
make fclean  # Remove object files and the binary
```

## Run

```bash
./wong-kar-wai
```

The game must be run in a terminal. A minimum terminal size of 50 columns by 25 rows is required for the board area.

## Controls

| Key | Action |
| --- | --- |
| Arrow keys | Move tiles |
| `R` | Restart the game |
| `ESC` | Return to menu or quit |
| `SPACE` | Start or continue |

## Project Structure

```text
.
├── Makefile
├── README.md
├── inc/
│   ├── draw.h
│   ├── game.h
│   ├── game_status.h
│   ├── init.h
│   ├── input.h
│   ├── move_board.h
│   ├── move_horizontal.h
│   ├── move_vertical.h
│   ├── reset_board.h
│   └── spawn_tile.h
├── libft/
└── src/
    ├── draw.c
    ├── draw_art.c
    ├── game_status.c
    ├── init.c
    ├── input.c
    ├── main.c
    ├── move_board.c
    ├── move_horizontal.c
    ├── move_vertical.c
    ├── reset_board.c
    └── spawn_tile.c
```

## Input and Resize Behavior

The menu uses non-blocking input (`timeout(0)`) because the title animation polls for keys continuously. Gameplay uses blocking input (`timeout(-1)`) so the game waits for the next valid key. Resize events are drained in a short burst and the screen is redrawn once afterward.

If the terminal becomes too small, the board is not drawn and the following warning is displayed:

```text
Terminal scale is unsupported
```

## Notes

- The win target is defined by `WIN_VALUE` in `inc/game.h`.
- Game logic lives in the `move_*`, `game_status`, and `spawn_tile` modules and is kept separate from rendering code.
- Rendering code lives in `draw.c` and `draw_art.c`.
- Input, timeout, and resize handling are centralized in `input.c`.
