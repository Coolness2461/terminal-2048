# Terminal Based 2048 Game

A simple version of 2048 that runs within the terminal.
Swipe blocks in a 4 x 4 grid and combine like numbers to reach the highest score. 
Try your best to reach a block of 2048!

## Features
- Interactive terminal gameplay
- Randomized tile generation
- Tile merging and movement mechanics
- Win and loss detection
- Input validation

## Game

Blocks of values 2 or 4 will spawn on the 4 x 4 grid; your job is to move the board in any of the
four directions (up, down, left, right) and get blocks to combine. When the board moves, any
blocks currently on the board will move as far in that direction as possible, stopping only when
reaching the border or an unidentical block. Any two blocks will combine if:
- The blocks share the same value (i.e. 2 and 2) and
- The blocks “run into” each other from the board movement

Blocks will then add together to create a block with a value equal to double the original value (so
when 2 and 2 combine they make a single 4 block). When 2 blocks are combined, their sum is
added to the total score. Each time the board is moved, a value of 2 or 4 is added to the board. If
there are no possible moves (board full and no combinations left), the game will end. Keep
merging blocks to create higher scores and make sure not to run out of moves.

## Controls

w = "up"

a = “left”

s = “down”

d = “right”

q = Quit Game

## Compilation

Self Compile:
- Open terminal and locate the game folder directory
- Run `gcc -o game2048 game2048.c utility.c`
- Play game with: `./game2048`

Quick-Compile:
- Open terminal and locate the game folder directory
- Run `make`
- Play game with: `./game2048`
- Use `make clean` to clear files when finished

## Extra Information

High score is saved to “High_Score_2048.txt” \
If you wish to change the spacing of the numbers:
- Locate and open `utility.c`
- Find function `print_board`
- Change value 6 in `printf("%-6s", ".")` and `printf("%-6d", board[i][j]);` to your desired values

## Author

Tyler Beattie
