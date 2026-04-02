/**
 * The given template is a guideline for your coursework only.
 * You are free to edit/create any functions and variables.
 * You can add extra C files if required.
 */

#include "includes/morse_code.h"

#include <stdio.h>
#include <string.h>

#include "buzzer.c"
#include "includes/buzzer.h"
#include "includes/potentiometer.h"
#include "includes/rgb.h"
#include "includes/seven_segment.h"
#include "pico/stdlib.h"
#include "potentiometer.c"
#include "rgb.c"

#define BUTTON_PIN 16    // Pin 21 (GPIO 16)
#define BUTTON_PIN_2 17  //

#define DOT_DASH_THRESHOLD 150
#define INTER_SIGNAL_DELAY 300
#define INTER_LETTER_DELAY 700
#define MAX_BUTTON_PRESS_LENGTH 700

// declare global variables e.g., the time when the button is pressed
int letterTime;
int pressed;
unsigned int completeSong[] = {D3, D3, D4, A3, G3S, G3, F3, D3};
int songlength = sizeof(completeSong) / sizeof(completeSong[0]);

int getLetter();

void buzzerTest();

bool continueCheck();

void waitForRelease();

void playSong();

int main() {
    // INITALISATIONS
    timer_hw->dbgpause = 0;
    stdio_init_all();

    // Initialise the seven segment display.
    seven_segment_init();
    seven_segment_off();

    // initalise the buzzer
    buzzer_init();

    // initalise the potentiometer
    potentiometer_init();

    // initalise the RGB
    setup_rgb();
    show_rgb(0, 0, 0);

    // Initialise the button's GPIO pin.
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_down(BUTTON_PIN);  // Pull the button pin towards ground (with an
                                 // internal pull-down resistor).

    // Initalise the second buttons's GPIO pin.
    gpio_init(BUTTON_PIN_2);
    gpio_set_dir(BUTTON_PIN_2, GPIO_IN);
    gpio_pull_down(BUTTON_PIN_2);  // Pull the button pin towards ground (with
                                   // an internal pull-down resistor).

    // END OF INITALISATIONS

    // displays welcome message and flashes the seven segment display on for .5
    // seconds
    printf("\n\nWelcome to Morse Code Decoder!\n");
    seven_segment_show(8);
    sleep_ms(1000);
    seven_segment_off();

    printf("time limit for letter input:  ");
    while (!gpio_get(BUTTON_PIN)) {
        printf("\b%d", potentiometer_read(8) + 1);
    }

    letterTime = (potentiometer_read(8) + 1) * 1000;
    waitForRelease(BUTTON_PIN);
    printf("\n\n");


    int lastLetter = 0;
    char message[5];
    int index = 0;

    while (true) {
        if (gpio_get(BUTTON_PIN)) {
            show_rgb(0, 0, 255);
            lastLetter = getLetter();

            if (lastLetter != -1) {
                message[index] = value_to_letter(lastLetter);
                index++;

                show_rgb(0, 255, 0);

            } else {
                show_rgb(255, 0, 0);

                int errorSong[] = {C3, C3, C3};
                playSong(errorSong, 3, 50, 50);
            }

            if (index >= 4) {
                printf("Message: %s\n\n", message);
                index = 0;

                playSong(completeSong, songlength, 250, 50);

                if (!continueCheck()) {
                    break;
                }
                seven_segment_off();
                show_rgb(0, 0, 0);
            }
        }
    }
    printf("bye bye now!\n");

    seven_segment_off();

    sleep_ms(2000);

    show_rgb(0, 0, 0);
    // turn off everything
}

/*
tests the seven segment display for all the
*/
void testSevenSeg() {
    for (size_t i = 0; i <= 36; i++) {
        seven_segment_show(i);
    }
    seven_segment_off();
}

/*
is called to ask the user if they would
like to carry on or end the program?
*/
bool continueCheck() {
    // TODO play short tune

    printf("do you want to proceed (left for yes, right for no)?\n");
    while (!gpio_get(BUTTON_PIN) && !gpio_get(BUTTON_PIN_2)) {
    }
    if (gpio_get(BUTTON_PIN)) {
        show_rgb(0, 255, 0);
        waitForRelease(BUTTON_PIN);
        return true;

    } else {
        show_rgb(255, 0, 0);
        waitForRelease(BUTTON_PIN_2);

        return false;
    }
}

void playSong(int song[], int length, int noteLength, int gapLength) {
    for (int i = 0; i < length; i++) {
        buzzer_enable(song[i]);
        sleep_ms(noteLength);
        buzzer_disable();
        sleep_ms(gapLength);
    }
}

/*
halts program untill GPIO pin passed goes high
*/
void waitForPress(int pin) {
    while (!gpio_get(pin)) {
    }
}

/*
halts program untill GPIO pin passed goes low
*/
void waitForRelease(int pin) {
    while (gpio_get(pin)) {
    }
}

/*
records how long the GPIO pin passed is held high, has a maximum time it waits
for returns [int]: ms of time recorded
*/
int getPressLength(int pin, int maxLength) {
    int counter = 0;
    while (gpio_get(pin)) {
        counter++;
        sleep_ms(1);
        if (counter > maxLength) {
            break;
        }
    }
    return counter;
}

/*
records how long the GPIO pin passed is low, has a maximum time it waits for
return [int]: ms of time recorded
*/
int getNonPressedLength(int pin, int maxLength) {
    int counter = 0;
    while (!gpio_get(pin)) {
        counter++;
        sleep_ms(1);
        if (counter > maxLength) {
            break;
        }
    }
    return counter;
}

/*
takes a length of a press and compares it with the constants to check weather
the button press is a dot or a dash
returns [char]: '.' | '-'
error returns [char]: '!'
*/
char lengthToChar(int length) {
    if (length > MAX_BUTTON_PRESS_LENGTH) {
        return '!';
    } else if (length < DOT_DASH_THRESHOLD) {
        return '.';
    } else {
        return '-';
    }
}

int getBuzzerLength(int length) {
    if (length < DOT_DASH_THRESHOLD) {
        return 100;
    } else {
        return 200;
    }
}

/**
 * this function takes the input from
 */
int getLetter() {
    char input[6] = "";
    int letterIndex = 0;
    int totalTime = 0;
    int pressTime = 0;

    while (true) {
        pressTime = getPressLength(BUTTON_PIN, MAX_BUTTON_PRESS_LENGTH);
        totalTime += pressTime;

        input[letterIndex] = lengthToChar(pressTime);

        if (input[letterIndex] == '!') {
            printf("Button held too long!\n");
            seven_segment_show(8);
            show_rgb(255, 0, 0);
            waitForRelease(BUTTON_PIN);
            break;
        }
        letterIndex++;

        buzzer_enable(C3);
        sleep_ms(getBuzzerLength(pressTime));
        buzzer_disable();

        if (letterIndex == 5) {
            break;
        }

        totalTime += getNonPressedLength(BUTTON_PIN, letterTime - totalTime);

        if (totalTime > letterTime) {
            break;
        }
    }

    printf(" %s	| %c\n", input, value_to_letter(morse_to_value(input)));
    seven_segment_show(morse_to_value(input));
    return morse_to_value(input);
}
