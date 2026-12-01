# Advent of Code 2026

## Usage

```
$ make DAY=day01 new
Created new day directory: day01
```

`DAY` is required for everything except `new` (which defaults to today's day).

```
$ make DAY=day01 test    # build and run with input-test.txt
$ make DAY=day01 run     # build and run with input.txt
$ make DAY=day01 debug   # build with sanitizers (ASan + UBSan), run with input-test.txt
$ make clean             # remove all compiled a.out files
$ make help
```

Builds use `-std=c++17 -Wall -Wextra -O2`. Override with e.g. `make CXXFLAGS=-O0 DAY=day01 run`.

## Days (SPOILER ALERT!)

### --- Day 1: Dusty Shed ---

Searching for common/uncommon IDs in a list of ints

