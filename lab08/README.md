# Lab 08: Modular device database (RobotArm)

Variant 7: robotic manipulators. A console program that stores manipulator records in a binary file, loads them, filters by payload, calculates the share of calibration errors, modifies a single record in place and finds the manipulator whose rotation angle is closest to the average.

## Project tree

```
lab08/
├── include/
│   ├── config.h      constants, LOG_DEBUG, language profile
│   ├── robot_arm.h   RobotArm type, IN_RANGE, in_range
│   ├── storage.h     binary file interface
│   └── analysis.h    filtering and analysis interface
├── src/
│   ├── main.c        console menu
│   ├── robot_arm.c   input and table output of one record
│   ├── storage.c     fwrite / fread / fseek based storage
│   └── analysis.c    payload filter, error count, average angle
├── experiments/
│   └── macro_pitfalls.c
├── Makefile
├── README.md
└── Report_Lab08.pdf
```

## Build

```
make
make debug
make clean
```

Manual build:

```
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -o devicedb
```

## Compile-time flags

| Flag | Effect |
|------|--------|
| `-DDEBUG` | enables `LOG_DEBUG` messages on stderr |
| `-DLANG_EN` | table headers, menu items and messages are shown in English (Ukrainian by default) |

Example:

```
gcc -std=c11 -Wall -Wextra -Iinclude -DLANG_EN src/*.c -o devicedb
```

## Example output

```
No   Serial   Vendor           Angle Payload,kg  CalibErr
------------------------------------------------------------
0    50001    FANUC            45.00      25.00         0
1    50002    KUKA            120.50      12.00         1
```

## Memory ownership

`storage_load` returns a heap buffer. The caller owns it and must release it with `free`.
