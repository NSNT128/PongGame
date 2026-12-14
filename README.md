# Pong in C on RISC-V (DTEK-V)

Two player Pong running on a DTEK-V board, drawing straight into VGA memory,
with a menu, scoring and physical controllers over GPIO.
Mini project in IS1500 at KTH.

<p align="center">
  <img src="docs/pong-gameplay.gif" width="400" alt="Two player Pong running on the DTEK-V board, played with buttons on a breadboard">
</p>

<p align="center">
  <img src="docs/pong-setup.jpg" width="400" alt="The setup: start menu on the screen, DTEK-V board and breadboard buttons">
</p>

## Credits

Built together with [Plumberboy25](https://github.com/Plumberboy25).

- My parts include `ball.c`, `menu.c` and `score.c`.
- Plumberboy25's parts include `arena.c`, `paddles.c`, `vga.c` and `csrread.c`.
- Course-provided support files are covered by the license in `COPYING`.
- The font in `font8x8_basic.h` is by Daniel Hepper (public domain).

This is a copy of our shared repository, published as a single commit.

## Build and run

See `README.txt`.
