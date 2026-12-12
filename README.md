![Me in GTA6](/assets/img-gta6-me.png)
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

![Hardware](/assets/img-hardware.jpg)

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

### Hardware Validation & Diagnostics

**Purpose:** Validate hardware functionality and establish reliable 
communication between the Flipper Zero and ESP32-S2.

**Objective:** Independently validate hardware components, isolate 
communication failures, and establish a reliable foundation for 
system integration.

| Feature | Purpose |
| --- | --- |
| UART Initialization | Verify peripheral availability |
| TX Counter | Track transmitted messages |
| RX Counter | Track received bytes |
| Last TX Message | Inspect outgoing data |
| Last RX Message | Inspect incoming data |
| PING/PONG Handshake | Verify bidirectional communication |
| Response Timeout | Detect unresponsive devices |
| Reset Counters | Repeat diagnostic experiments |
| Debug Logging | Track application events |

**Implementation:** Extended the Flipper Zero application with an 
onboard diagnostic interface to support:

- UART initialization and availability
- TX/RX monitoring and message inspection
- PING/PONG handshake verification
- Response timeout detection
- Runtime debug logging

#### Independent Application Validation

| ID | Test Case | Status |
| --- | --- | --- |
| TC-01 | Application Launch | Passed |
| TC-02 | UART Initialization Display | Passed |
| TC-03 | Initial State | Passed |
| TC-04 | UART Transmission Request | Passed |
| TC-05 | State Transition | Passed |
| TC-06 | Response Timeout | Passed |
| TC-07 | Repeated Transmission | Passed |
| TC-08 | State Reset | Passed |
| TC-09 | Application Exit | Passed |
| TC-10 | Application Relaunch | Passed |

**Result:** 10/10 tests passed.

**Conclusion:** Independent application behavior, state management,
input handling, timeout detection, and application lifecycle
successfully validated.

https://github.com/user-attachments/assets/ee4fef65-a779-4472-9342-d90a9e2a304e

#### Runtime Debug Log Validation

| ID | Event | Log Level | Status |
| --- | --- | --- | --- |
| LOG-01 | UART Initialization | INFO | Passed |
| LOG-02 | PING Transmission | INFO | Passed |
| LOG-03 | Response Timeout | WARN | Passed |
| LOG-04 | Diagnostics Reset | INFO | Passed |
| LOG-05 | Application Closure | INFO | Passed |

![Runtime Debug Log Validation](/assets/img-runtimeLogValidation.png)

**Result:** 5/5 tests passed.

**Conclusion:** Runtime observability, diagnostic event reporting,
and application lifecycle logging successfully validated.

#### ESP32-S2 Development Environment Validation

| Component | Version | Status |
| --- | --- | --- |
| Git | 2.39.5 | Passed |
| Python | 3.12.16 | Installed |
| CMake | 4.5.1 | Passed |
| Ninja | 1.13.2 | Passed |
| dfu-util | 0.11 | Installed |
| ccache | 4.14.4 | Installed |
| ESP-IDF | v5.5.3 | Passed |
| Target | ESP32-S2 | Passed |
| Toolchain | Xtensa | Passed |
| Example Firmware | Hello World | Passed |

**Result:** Official ESP-IDF example firmware compiled successfully.

**Conclusion:** ESP32-S2 development environment, target configuration,
and firmware compilation successfully validated independently of
physical hardware.