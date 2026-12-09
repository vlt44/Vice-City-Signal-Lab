![Me in GTA6](./docs/img-gta6-me.png)
Welcome to Vice City, where the streets are hot and the signals never sleep. Armed with a Flipper Zero, an ESP32-S2, and a questionable amount of curiosity. I'm your go-to girl for unconventional jobs and complicated technology. Got a technical problem nobody else can figure out? You know who to call.

An unofficial GTA VI-inspired project. ** For educational purposes only **


## Hardware & Development Environment

### Hardware

| Component | Specification |
|---|---|
| Device | Flipper Zero |
| Developer Board | Official Wi-Fi Developer Board v1 |
| Microcontroller | ESP32-S2 |
| Communication | UART / Wi-Fi |
| Operating System | macOS |

### Firmware

- Flipper Zero firmware: 1.5.1
- Flipper Zero firmware version: 1.5.1
- Flipper Zero radio stack: 1.20.0
- ESP32-S2 firmware version: Black Magic Debug

### Development Tools

| Tool | Version |
|---|---|
| Node.js | 26.14.0 |
| npm | 12.2.3 |
| Python | 3.9.6 |
| Git | 2.39.5 (Apple Git-154) |
| Homebrew | 7.0.20 |
| uFBT | 0.2.6 (Flipper SDK 1.5.1) |
| ESP-IDF | TBD |
| qFlipper | 1.3.3 |

![Hardware](./docs/img-hardware.jpg)

## UART Implementation
### Header files

| Header | Responsibility |
| --- | --- |
| `furi.h` | Core operating system services |
| `furi_hal.h` | Hardware abstraction layer |
| `gui/gui.h` | Graphical user interface |
| `gui/view_port.h` | Screen rendering and input callbacks |
| `input/input.h` | Physical button events |

### Rendering the user interface

| Function or macro | Purpose |
| --- | --- |
| `canvas_clear()` | Clears the display canvas |
| `canvas_set_font()` | Selects the font |
| `canvas_draw_str()` | Draws text at pixel coordinates |
| `UNUSED()` | Suppresses unused parameter warnings |

### Application entry point

| Syntax | Meaning |
| --- | --- |
| `int32_t` | Signed 32-bit integer return type |
| `signal_lab_app` | Application entry point |
| `void* p` | Generic pointer to optional application data |
| `UNUSED(p)` | Marks the parameter as intentionally unused |

### UART baud rate

Baud rate is the number of signal symbols transmitted per second. Conventional binary UART sends one bit per symbol, so 115,200 baud corresponds to 115,200 bits per second, including framing bits.

### Allocating the message queue

*The message queue can store up to eight input events.

| Value or variable | Purpose |
| --- | --- |
| `8` | Maximum number of queued events |
| `sizeof(InputEvent)` | Size of each event in bytes |
| `queue` | Pointer to the allocated message queue |

### Setting up the viewport

| Operation | Purpose |
| --- | --- |
| `view_port_alloc()` | Allocates a viewport |
| `view_port_draw_callback_set()` | Registers the rendering callback |
| `view_port_input_callback_set()` | Registers the input callback |
| `furi_record_open()` | Obtains access to the system GUI service |
| `gui_add_view_port()` | Registers the viewport with the GUI |

### Application event loop

| Syntax | Meaning |
| --- | --- |
| `running` | Controls whether the application loop continues |
| `InputEvent event` | Stores the next input event |
| `&event` | Address where the retrieved event is written |
| `FuriWaitForever` | Waits indefinitely for an event |
| `FuriStatusOk` | Indicates that an event was retrieved successfully |

### Transmitting the UART message

| Message component | Meaning |
| --- | --- |
| `PING` | Application message |
| `\r` | Carriage return |
| `\n` | Newline |
| `\0` | C string terminator in memory |

### Exiting the application and releasing resources

| Operation | Purpose |
| --- | --- |
| `serial_tx_wait_complete()` | Waits for pending transmission to finish |
| `serial_deinit()` | Deinitializes UART |
| `serial_control_release()` | Releases ownership of UART |
| `gui_remove_view_port()` | Removes the viewport from the GUI |
| `view_port_free()` | Releases viewport memory |
| `furi_record_close()` | Releases access to the GUI service |
| `message_queue_free()` | Releases queue memory |
| `return 0` | Indicates successful application termination |

### Manifest
| Property |	Purpose |
| --- | --- |
| `appid`	| Unique application identifier |
| `name`	| Application display name |
| `apptype`	| External Flipper application |
| `entry_point`	| C function called when launched |
| `requires`	| Application dependencies |
| `stack_size`	| Allocates 2 KB of stack memory |
| `fap_category`	| Application menu category |