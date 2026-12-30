## Build & Run (Ubuntu / Linux)

Requires `raylib` and `gcc` installed.

```bash
git clone [https://github.com/Vasilis-007/minesweeper-c.git](https://github.com/Vasilis-007/minesweeper-c.git)
cd minesweeper-c
gcc main.c -o minesweeper -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./minesweeper
```

