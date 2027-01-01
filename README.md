# Rhodium

A car drives up a wasteland and dodges rocks, all of it drawn with symbols in a plain black Windows console.

**This is not the original code.** The original was written in 2017, in the first year at university, just after learning C++.
This is a reenactment, rebuilt from memory.

## What is on the screen

- A 64 x 64 road in a double frame, with dust, and shaded streaks and rocks sliding down
- Under it, a small frame with the speed, the distance and the gear stick

## Gears

The stick moves one step at a time along its lines, with `8` up, `2` down, `4` left and `6` right on the numpad:

```
1    3    5
|    |    |
+----N----+
|    |
2    4
```

Sideways moves only work on the neutral line. From neutral, `4` then `8` puts in first gear; `2` takes it out again.

| Gear | N | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Top speed, km/h | 0 | 35 | 65 | 105 | 150 | 210 |

## Other keys

- `A` / `D` or left / right arrows: steer
- `Space`: start again after a crash
- `Esc`: quit

## Build and run

In a "Developer Command Prompt for VS":

```
cl /EHsc /O2 /D_CRT_SECURE_NO_WARNINGS main.cpp user32.lib /Fe:rhodium.exe
```

Then start `run.bat`, which opens the game in the classic console window.

It is one of the early prototypes on the [COLLAPSE MACHINE changelog](https://collapsemachine.dreamingsaints.com/changelog/).
