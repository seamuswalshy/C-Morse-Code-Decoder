Morse Code Decoder

A real-time Morse code decoder built in C for the Raspberry Pi Pico, featuring physical button input, live LED and buzzer feedback, a seven-segment display, and an adjustable letter-timeout via potentiometer.


Overview

Users input Morse code through a tactile button — short presses for dots, long presses for dashes. The system decodes each letter in real time, displays it on a seven-segment display, and provides audio-visual feedback throughout. Messages are composed letter by letter (up to 4 characters), after which the full message is printed to the serial monitor and a completion tune plays.

How It Works

Timing Constants

| Constant                | Value    | Purpose                                          |
|-------------------------|----------|--------------------------------------------------|
| `DOT_DASH_THRESHOLD`    | 150 ms   | Press shorter than this → dot; longer → dash     |
| `MAX_BUTTON_PRESS_LENGTH` | 700 ms | Press longer than this → invalid input           |
| `INTER_SIGNAL_DELAY`    | 300 ms   | Max gap between signals within a letter          |
| `INTER_LETTER_DELAY`    | 700 ms   | Gap that signals end of a letter                 |

Team

Developed as a group coursework project.

