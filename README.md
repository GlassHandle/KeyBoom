# KeyBoom

Make every keystroke go **boom**.

KeyBoom is a small C program for Linux that listens directly to keyboard input events and plays a sound whenever a key is pressed.

Because apparently normal typing wasn't dramatic enough.

## How it works

~~~text
keypress
    ↓
Linux input event
    ↓
KeyBoom detects it
    ↓
fork()
    ├── parent → keeps listening
    └── child  → plays sound 
~~~

KeyBoom reads keyboard events from the Linux input subsystem and uses SDL2 for audio playback.

## Features

- Direct Linux keyboard input handling
- Plays a sound on every keypress
- Non-blocking playback using `fork()`
- Linux support
- Makes your keyboard unnecessarily dramatic

## Dependencies

- GCC
- SDL2

### Arch Linux

~~~bash
sudo pacman -S sdl2
~~~

## Build

~~~bash
git clone https://github.com/glassHandle/KeyBoom.git
cd KeyBoom
make
~~~

## Run

~~~bash
sudo ./keyboom
~~~

> Root permissions are currently required because KeyBoom reads directly from `/dev/input`.
## Why?

Mechanical keyboard enthusiasts:

> "These switches have a deep, creamy thock." 

Meanwhile KeyBoom:

> **Every keypress is a shotgun.**

## License

MIT