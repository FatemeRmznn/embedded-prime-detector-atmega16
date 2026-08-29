# ATmega16-Based Embedded System for Real-Time Prime Detection

![Proteus](https://img.shields.io/badge/Proteus-8.0-orange)
![Language](https://img.shields.io/badge/Language-C-blue)
![MCU](https://img.shields.io/badge/MCU-ATmega16-green)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

---

📌 Project Overview

This project implements a prime number detection and display system using an ATmega16 microcontroller. It displays numbers 1 to 100 on an LCD and lights up an LED whenever the displayed number is prime.

Note: This project was originally implemented on real hardware during the Microprocessor Lab course using ATmega16, C, and LCD. It was later re-implemented as a Proteus simulation as requested by the instructor.

---

🎯 Functional Requirements

   - Display numbers 1 to 100 sequentially on the LCD.
   - For each number, check if it is prime.
   - If the number is prime, turn on the LED for 1 second.
   - Continue the loop indefinitely.

---

🧠  Implementation Logic

1. LCD Display
   - An array `num[100]` stores the formatted string for display.
   - `sprintf()` converts each integer to a string.
   - `lcd_puts()` displays the string on the LCD.
   - 
2. Prime Number Detection

   - A nested loop checks divisibility of `i` by all numbers from 1 to i.
   - A counter `sh` increments whenever `i % j == 0`.
   - If `sh == 2` (only divisible by 1 and itself), the number is prime.

3. LED Control

   - When a prime is detected, PORTB.1 is set to 1 (LED on), waits 1 second, then turns it off (`PORTB.1 = 0`).

4. Timing and Loop

   - After each number, the LCD clears after a 1-second delay.
   - The process runs continuously in an infinite while(1) loop.

---

📂 Project Structure

```
prime_lcd_project/
│
├── README.md                     # Project documentation
│
├── src/
│   └── main.c                    # Main C code for ATmega16
│
├── proteus/
│   └── prime_lcd.pdsprj          # Proteus simulation file
│
├── docs/
│   └── report.pdf                # Original Persian report (for reference)
│
└── media/
    └── demo.mp4                  # Simulation demo video
```

---

🖥️ Source Code (main.c)

```c
#include <mega16.h>
#include <delay.h>
#include <lcd.h>
#include <stdio.h>

#asm
.equ __lcd_port = 0x1B;   // LCD connected to PORT A
#endasm

char num[100];
int i, j, sh;

void main(void)
{
    lcd_init(16);          // Initialize LCD (16 characters)
    DDRB = 0xFF;           // Set PORT B as output (for LED)

    while (1)
    {
        for (i = 1; i <= 100; i++)
        {
            sh = 0;

            // Check if i is prime
            for (j = 1; j <= i; j++)
            {
                if (i % j == 0)
                    sh++;
            }

            // Display number on LCD
            sprintf(num, "%d ", i);
            lcd_puts(num);

            // If prime, turn LED on for 1 second
            if (sh == 2)
            {
                PORTB.1 = 1;
                delay_ms(1000);
                PORTB.1 = 0;
            }

            delay_ms(1000);
            lcd_clear();
        }
    }
}
```

---

⚙️ Hardware Configuration

Component Pin Mapping
LCD PORTA (data + control)
LED PORTB.1 (output)

The LCD is configured using the built-in LCD library for CodeVisionAVR.
The `__lcd_port = 0x1B` directive maps the LCD to PORTA.

---

🖥️ Simulation (Proteus)

The project was simulated using Proteus 8 Professional to verify:

   - Correct LCD display output
   - Prime detection logic
   - LED timing and control

Components used in simulation:

   - ATmega16 microcontroller
   - LM016L (16×2 LCD)
   - Resistor + LED (for prime indication)
   - Clock source and power supply

---

▶️ Getting Started

Prerequisites

   - Proteus 8 Professional (or newer)
   - CodeVisionAVR or any AVR compiler (for simulation)
   - AVR GCC (for compiling the C code)

Steps to Run the Simulation

1. Open proteus/proteus.pdsprj in Proteus.
2. Double click the ATmega16 model and load `src\Debug\Exe\main.hex` as the source file.
3. Start VSM Debugging (Debug →  Start VSM Debugging) to compile the code.
4. Run the simulation (F12 or click the Play button).
5. Observe the LCD displaying numbers 1 to 100 and the LED lighting up for prime numbers.

Expected Behavior

   - LCD shows numbers from 1 to 100 sequentially.
   - LED turns on for 1 second when a prime number (2, 3, 5, 7, 11, ...) is displayed.
   - The cycle repeats indefinitely.

---

🔧 Challenges & Learnings

Challenge 1: Efficient Prime Detection

   - Problem: Checking primality for each number up to 100 required a nested loop.
   - Solution: Used a simple divisor counting method (`sh counter`) to detect primes without complex optimizations.

Challenge 2: LCD String Formatting

   - Problem: Converting integers to strings for LCD display.
   - Solution: Used `sprintf()` to format the number and `lcd_puts()` to display it.

Key Takeaways

   - Understanding prime number logic in embedded C.
   - Interfacing an LCD with ATmega16 using the built-in library.
   - Using ports for both output (LED) and LCD communication.
   - Simulating a complete embedded system in Proteus.

---

🚀 Future Improvements

Improvement Description
Faster Detection Use the square‑root optimization for primality checks.
Interactive Control Add a button to start/stop or reset the sequence.
Display Enhancement Show `"Prime!"` message on the LCD when a prime appears.
Hardware Implementation Deploy the code on actual ATmega16 hardware with an LCD and LED.

---

📞 Contact

**Name:** Fatemeh Ramazanian  
**Email:** fatemeheramazanian.ceg@gmail.com  
**LinkedIn:** [linkedin.com/in/fatemeh-ramazanian-351732231](https://www.linkedin.com/in/fatemeh-ramazanian-351732231/)  
**GitHub:** [github.com/FatemeRmznn](https://github.com/FatemeRmznn)  

---

📜 License

This project is for educational and portfolio purposes only. All rights reserved.

---

⭐ If you find this project useful, please consider giving it a star!

---

"This project is part of my portfolio for graduate studies applications in Embedded Systems and Computer Architecture."
