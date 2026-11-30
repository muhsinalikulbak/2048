# wong-kar-wai

A terminal-based 2048 game written in C with ncurses.

C ve ncurses ile yazılmış terminal tabanlı 2048 oyunu.

## Features / Özellikler

- Classic 4x4 2048 gameplay with sliding and merging tiles.
- Colored tiles and ASCII art title screens.
- Main menu, win screen, lose screen, and restart support.
- Terminal resize handling with automatic redraw.
- Small terminal detection with an on-screen warning.
- Keyboard input that is non-blocking in menus and blocking during gameplay.
- Custom `libft` library included in the repository.

---

- Klasik 4x4 2048 oynanışı: taş kaydırma ve birleştirme.
- Renkli taşlar ve ASCII art başlık ekranları.
- Ana menü, kazanma ekranı, kaybetme ekranı ve yeniden başlatma desteği.
- Terminal boyutu değiştiğinde otomatik yeniden çizim.
- Küçük terminal algılandığında ekranda uyarı gösterimi.
- Menüde non-blocking, oyun sırasında blocking klavye girdisi.
- Depoya dahil edilmiş özel `libft` kütüphanesi.

## Requirements / Gereksinimler

- A C compiler (`cc`)
- `make`
- ncurses development library (`libncurses`)

Ubuntu/Debian üzerinde ncurses kurulumu:

```bash
sudo apt install libncurses-dev
```

## Build / Derleme

```bash
make
```

Other useful targets / Diğer komutlar:

```bash
make re      # Clean and rebuild / Temizleyip yeniden derler
make clean   # Remove object files / Nesne dosyalarını siler
make fclean  # Remove objects and binary / Nesneleri ve binary'yi siler
```

## Run / Çalıştırma

```bash
./wong-kar-wai
```

The game must be run in a terminal. A minimum terminal size of 50 columns by 25 rows is required for the board area.

Oyun bir terminalde çalıştırılmalıdır. Tahta alanı için en az 50 sütun ve 25 satırlık bir terminal boyutu gerekir.

## Controls / Kontroller

| Key / Tuş | Action / İşlem |
| --- | --- |
| Arrow keys / Yön tuşları | Move tiles / Taşları hareket ettirir |
| `R` | Restart the game / Oyunu yeniden başlatır |
| `ESC` | Return to menu or quit / Menüye döner veya çıkar |
| `SPACE` | Start or continue / Başlatır veya devam eder |

## Project Structure / Proje Yapısı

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

## Input and Resize Behavior / Girdi ve Boyutlandırma Davranışı

The menu uses non-blocking input (`timeout(0)`) because the title animation polls for keys continuously. Gameplay uses blocking input (`timeout(-1)`) so the game waits for the next valid key. Resize events are drained in a short burst and the screen is redrawn once afterward.

Menü non-blocking girdi (`timeout(0)`) kullanır çünkü başlık animasyonu sürekli tuş kontrolü yapar. Oyun sırasında blocking girdi (`timeout(-1)`) kullanılır ve oyun bir sonraki geçerli tuşu bekler. Resize olayları kısa bir patlama halinde toplanır ve ardından ekran yalnızca bir kez yeniden çizilir.

If the terminal becomes too small, the board is not drawn and the following warning is displayed:

Terminal çok küçülürse tahta çizilmez ve şu uyarı gösterilir:

```text
Terminal scale is unsupported
```

## Notes / Notlar

- The win target is defined by `WIN_VALUE` in `inc/game.h`.
- Game logic lives in the `move_*`, `game_status`, and `spawn_tile` modules and is kept separate from rendering code.
- Rendering code lives in `draw.c` and `draw_art.c`.
- Input, timeout, and resize handling are centralized in `input.c`.

---

- Kazanma hedefi `inc/game.h` içindeki `WIN_VALUE` ile belirlenir.
- Oyun mantığı `move_*`, `game_status` ve `spawn_tile` modüllerindedir ve çizim kodundan ayrı tutulur.
- Çizim kodu `draw.c` ve `draw_art.c` içindedir.
- Girdi, timeout ve resize yönetimi `input.c` içinde merkezileştirilmiştir.
