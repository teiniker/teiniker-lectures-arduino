# From Functions to Arduino Library

An application should not need to know **how** an LED is connected or which
Arduino functions switch it. It should only express **what** it wants:
switch the LED on, off, or toggle it.
A proper **hardware abstraction** hides the hardware details (pin number, pin
mode, current state) behind a small interface. 

**C/C++** offers different **language techniques** to build such an abstraction.

The following versions show the way step by step:

| Version | Technique                     | Files                          |
|:--      |:--                            |:--                             |
| 0       | Global variables and functions| one `.ino` file                |
| 1       | Class                         | one `.ino` file                |
| 2       | Module (header + source)      | `.ino`, `led.h`, `led.cpp`     |
| 3       | Arduino library               | `.ino` + library folder        |

All versions provide the same functionality: an LED on pin 13 is toggled in
`loop()`. Only the blink interval differs (2000, 1000, 500, 250 ms), so we
can see on the board which version is currently running.


## Version 0: Global State and Functions

The LED is described by two **global variables** which store the pin number
and the current state. A set of **functions** with the common prefix `led_`
operates on these variables.

_Example_: [led-version0.ino](led-version0/led-version0.ino)
```C++
// Hardware Abstraction

uint8_t led_pin;
bool led_state;

void led_set_pin(void)
{
    digitalWrite(led_pin, led_state);
}

void led_init(uint8_t pin, bool state = false)
{
    if(pin > 1 && pin < 14)
        led_pin = pin;
    else
        led_pin = 13; // on-board LED

    led_state = state;
    pinMode(led_pin, OUTPUT);
}

void led_toggle(void)
{
    led_state = !led_state;
    led_set_pin();
}
// ...

// Application

void setup()
{
    led_init(13);
}

void loop()
{
  led_toggle();
  delay(2000);
}
```

This is the classic C style of hardware abstraction, and the application
code is already readable. But the approach has some weaknesses:

* **No encapsulation**: `led_pin` and `led_state` are visible in the whole
    program. Any code can change them and bring them out of sync with the
    real pin.

* **Weak grouping**: Only the naming convention `led_` shows that the
    variables and functions belong together. The helper function
    `led_set_pin()` can be called from everywhere, although it is an
    implementation detail.

* **Only one instance**: There is exactly one set of state variables.
    A second LED would require copies of all variables and functions
    (`led2_pin`, `led2_toggle()`, ...).

* **Explicit initialization**: The application must not forget to call
    `led_init()` before any other function is used.

* **No reuse**: The code lives inside the sketch. Another project has to
    copy and paste it.


## Version 1: Class

The global variables and functions are combined into a **class**. The state
becomes private member variables (`_pin`, `_state`), the functions become
public methods, and the helper `_setPin()` becomes a private method.

_Example_: [led-version1.ino](led-version1/led-version1.ino)
```C++
// Hardware Abstraction

class Led
{
    private:
        uint8_t _pin;
        bool _state;

    public:
        Led(uint8_t pin, bool state = false)
        {
            if(pin > 1 && pin < 14)
                _pin = pin;
            else
                _pin = 13; // on-board LED

            _state = state;
            pinMode(_pin, OUTPUT);
        }

        void toggle(void)
        {
            _state = !_state;
            _setPin();
        }
        // ...

    private:
        void _setPin()
        {
            digitalWrite(_pin, _state);
        }
};

// Application

Led led(13);

void setup()
{
}

void loop()
{
  led.toggle();
  delay(1000);
}
```

Compared to version 0:

* **Encapsulation**: The state can only be changed through the public
    methods `on()`, `off()` and `toggle()`.

* **Multiple instances**: Each object has its own state, so a second LED is
    just another object: `Led red(12); Led green(11);`

* **Automatic initialization**: The **constructor** is called when the
    object is created, so the LED is always in a valid state.

The remaining problem: the **class is still part of the sketch** and 
cannot be reused by other projects.


## Version 2: Module

The class is moved into a separate **module** which consists of two files:

* **Header file** [led.h](led-version2/led.h): Contains the class
    declaration, i.e. the interface which is visible to the application.
    An include guard (`#ifndef`, `#define`, `#endif`) prevents multiple
    inclusions.

* **Source file** [led.cpp](led-version2/led.cpp): Contains the
    implementation of the methods using the scope operator (`Led::toggle()`).

_Example_: [led.h](led-version2/led.h)
```C++
#ifndef _LED_H_
#define _LED_H_

#include <stdint.h>

class Led
{
    private:
        uint8_t _pin;
        bool _state;

    public:
        Led(uint8_t pin, bool state = false);

        void on(void);
        void off(void);
        void toggle(void);

    private:
        void _setPin();
};

#endif
```

_Example_: [led.cpp](led-version2/led.cpp)
```C++
#include <Arduino.h>
#include "led.h"

void Led::toggle(void)
{
    _state = !_state;
    _setPin();
}
// ...
```

The sketch only includes the header file. Using double quotes tells the
compiler to search the file in the sketch folder first:

_Example_: [led-version2.ino](led-version2/led-version2.ino)
```C++
#include "led.h"

Led led(13);

void setup()
{
}

void loop()
{
  led.toggle();
  delay(500);
}
```

Now **interface and implementation are separated**. The application only
depends on `led.h`, and `led.cpp` is compiled separately. However, the
module files must still be copied into every sketch folder which uses them.


## Version 3: Arduino Library

Finally, the module is packaged as an **Arduino library**. A library is a
folder named after the library which contains the header and source files
and optionally an `examples` folder with sketches that show its usage.

```
oop-led
├── examples
│   └── blink
│       └── blink.ino
├── led.cpp
└── led.h
```

The library is distributed as a ZIP file
([oop-led.zip](led-version3/lib/oop-led.zip)) and can be installed in the
Arduino IDE via **Sketch > Include Library > Add .ZIP Library...**.
After the installation, the library is stored in the **Arduino/libraries**
folder and is available for every sketch. Its examples appear under
**File > Examples**.

The sketch includes the header file with angle brackets because the
compiler finds it in the library folders:

_Example_: [led-version3.ino](led-version3/led-version3.ino)
```C++
#include <led.h>

Led led(13);

void setup()
{
}

void loop()
{
  led.toggle();
  delay(250);
}
```

The library can now be **reused in any project** without copying source
files, and it can be versioned and shared independently of the
applications that use it.

*Egon Teiniker, 2020-2026, GPL v3.0*
