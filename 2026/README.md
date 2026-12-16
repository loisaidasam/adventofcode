# Advent of Code 2026

## Usage

`DAY` defaults to today's day of the month (e.g. `day01` on Dec 1), so on the day itself you can leave it off. Pass `DAY=dayXX` to work on a different day.

```
$ make new               # create today's day directory
Created new day directory: day01
$ make test              # build and run with input-test.txt
$ make run               # build and run with input.txt
$ make debug             # build with sanitizers (ASan + UBSan), run with input-test.txt
$ make DAY=day05 run     # explicit day
$ make clean             # remove all compiled a.out files
$ make help
```

Builds use `-std=c++17 -Wall -Wextra -O2`. Override with e.g. `make CXXFLAGS=-O0 DAY=day01 run`.

## Days (SPOILER ALERT!)

### --- Day 1: Dusty Shed ---

Searching for common/uncommon IDs in a list of ints

### --- Day 2: Fulminating Farmland ---

Prob overcomplicating (for fun), but a stateful machine, optimization via greedy method

### --- Day 3: Foggy Forest ---

2D forests - looking for grid-aligned squares, and then ... rotation?

```
#...#
.....
.....
.....
#...#
```

### --- Day 4: Perilous Pier ---

Barcode instructions

```
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
```

### --- Day 5: Rhythmic Factory ---

Button pressing, state machine, combinations.

```
[9] [*9] [/2] [1->9] [oct] [bksp]
```

### --- Day 6: Obscured Airfield ---

Adjacency matrices, grid traversal, BFS

Unoptimized solution for part 1 takes ~17s:

```
:) chewbacca:~/Source/adventofcode/2026$ time make DAY=day06 run
c++ -std=c++17 -Wall -Wextra -O2 -o day06/a.out day06/solution.cpp
./day06/a.out < day06/input.txt
4 corners: 1537 368 1181 42 
1591

real	0m16.937s
user	0m14.176s
sys	0m0.437s
```

### --- Day 7: Lava Flows ---

Dependency resolution, trees.

### --- Day 8: Word Pass ---

Iterative string manipulation.

Part 2 will require actually finding a pattern, 10^14 is too long for a real string lol.
