/* Piezo-electric buzzer */

// --------------------------------------------------------------------
#pragma once

// --------------------------------------------------------------------

#define BUZZER_PIN     15      // Pin 29 (GPIO 22)

#define A1              55
#define A1S             58
#define B1              62
#define C2              65
#define C2S             69
#define D2              73
#define D2S             78
#define E2              82
#define F2              87
#define F2S             93
#define G2              98
#define G2S             104
#define A2              110
#define A2S             117
#define B2              123
#define C3              131
#define C3S             139
#define D3              147
#define D3S             156
#define E3              165
#define F3              175
#define F3S             185
#define G3              196
#define G3S             208
#define A3              220     // A3
#define A3S             233
#define B3              247     // B3
#define C4              262
#define C4S             277
#define D4              294
#define D4S             311
#define E4              330
#define F4              349
#define F4S             370
#define G4              392
#define A4              440     // (Next octave)
#define B4              494
   

// --------------------------------------------------------------------

/**
 * Compute (and set) PWM (pulse-width modulation) frequency and duty cycle for the specified frequency.
 * The return value is the computed PWM wrap value (which needn't necessarily be used).
 */
unsigned int pwm_set_freq_duty(
    /** The PWM generator "slice" to output the requested frequency on. */
    unsigned int slice,

    /** The PWM generator channel to output the requested frequency on. */
    unsigned int channel,

    /** The desired frequency. */
    unsigned int frequency,

    /**
     * The duty cycle (expressed as a percentage - e.g., 0.5 for 50% duty cycle)
     * For a buzzer, the duty cycle affects only the volume (from 0%, silence, up to 50%, max volume).
     * (50% to 100% is the same as 0% to 50%).
     */
    double duty
);

// --------------------------------------------------------------------

/**
 * Called once at the start of the program to initialize all of the GPIO
 * pins responsible for the buzzer.
 */
void buzzer_init();

/**
 * Disable the buzzer.
 */
void buzzer_disable();

/**
 * Enable the buzzer at the specified frequency.
 */
void buzzer_enable(unsigned int frequency);
