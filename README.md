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

### ESP32-S2 UART Driver

**Purpose:** Establish a reliable, bidirectional serial communication
interface between the Flipper Zero and ESP32-S2 using the ESP-IDF
hardware abstraction layer.

#### Communication Protocol

| Parameter | Configuration |
| --- | --- |
| Protocol | UART |
| Baud Rate | 115200 |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |
| Flow Control | None |
| Encoding | ASCII |
| Message Delimiter | CRLF (`\r\n`) |
| Request | `PING\r\n` |
| Response | `PONG\r\n` |
| Response Timeout | 3000 ms |
| Logic Level | 3.3V |

#### Hardware Pin Mapping

| ESP32-S2 | Flipper Zero | Direction |
| --- | --- | --- |
| GPIO 43 (TX) | Pin 14 (RX) | ESP32 → Flipper |
| GPIO 44 (RX) | Pin 13 (TX) | Flipper → ESP32 |
| GND | GND | Common ground |

**Hardware Considerations:**

- TX and RX connections are crossed between devices.
- Both devices must share a common ground.
- Both devices use 3.3V logic levels.
- Power off hardware before modifying GPIO connections.
- The official Wi-Fi Developer Board provides integrated UART connections.

#### Architecture

```mermaid
%%{init: {"theme": "neutral"}}%%
flowchart TD
    A[Application] --> B[Diagnostics]
    B <--> C[UART Manager]
    C <--> D[ESP-IDF UART Driver]
    D <--> E[Physical UART Interface]
    E <--> F[Flipper Zero]
```

#### Module Responsibilities

| Module | Responsibility |
| --- | --- |
| `main.c` | Application initialization and orchestration |
| `uart_manager.h` | Public UART interface |
| `uart_manager.c` | UART configuration, transmission, reception, and cleanup |
| `diagnostics.h` | Public diagnostic interface |
| `diagnostics.c` | Message parsing and diagnostic responses |
| `sdkconfig.defaults` | Default firmware configuration |
| `CMakeLists.txt` | Build configuration and component dependencies |

#### Driver Configuration

| Parameter | Configuration |
| --- | --- |
| UART Peripheral | `UART_NUM_1` |
| TX GPIO | `43` |
| RX GPIO | `44` |
| RX Buffer | 1024 bytes |
| Clock Source | `UART_SCLK_DEFAULT` |
| Driver Dependency | `esp_driver_uart` |
| Logging Interface | USB CDC |
| Log Level | INFO |

#### Public Interface

| Function | Responsibility |
| --- | --- |
| `uart_manager_init()` | Configure and initialize UART |
| `uart_manager_send()` | Transmit serial data |
| `uart_manager_receive()` | Receive serial data with a configurable timeout |
| `uart_manager_deinit()` | Release UART driver resources |

#### Architecture Decisions

- **Hardware Abstraction:** Utilize the native ESP-IDF UART driver
  rather than implementing low-level peripheral communication.
- **Modularity:** Separate transport management from diagnostic
  message processing.
- **Encapsulation:** Keep hardware-specific configurations private
  to the UART manager.
- **Reusability:** Design a protocol-independent communication layer
  that supports future authentication workflows.
- **Observability:** Separate runtime logging from UART protocol
  traffic using USB CDC.
- **Defensive Programming:** Propagate initialization errors and
  provide explicit resource cleanup.
- **Reproducibility:** Maintain a version-pinned SDK and
  project-specific build configuration.

#### Communication Sequence

```mermaid
%%{init: {"theme": "neutral"}}%%
sequenceDiagram
    participant F as Flipper Zero
    participant U as ESP32-S2 UART Manager
    participant D as Diagnostics

    F->>U: PING
    U->>D: Process message
    D->>U: PONG
    U->>F: PONG
    Note over F: LINK VERIFIED
```

#### Engineering Concepts

| Concept | Implementation |
| --- | --- |
| Hardware Abstraction | ESP-IDF UART driver |
| Encapsulation | Private peripheral configuration |
| Interface Contracts | C header files |
| Separation of Concerns | Transport and diagnostic layers |
| Error Propagation | `esp_err_t` |
| Defensive Programming | `ESP_RETURN_ON_ERROR` |
| Resource Management | Driver installation and deletion |
| Observability | `ESP_LOGI` |
| GPIO Matrix | Peripheral-to-pin routing |
| Buffered Communication | UART RX ring buffer |
| Dependency Management | CMake component dependencies |

#### Build & Validation

```bash
source ~/esp/esp-idf/export.sh
cd firmware/esp32
idf.py set-target esp32s2
idf.py build
```

### ESP32-S2 Diagnostic Responder

**Purpose:** Establish a lightweight request-response protocol to validate
bidirectional UART communication between the Flipper Zero and ESP32-S2
before introducing authentication and network communication.

#### Implementation

- Continuous UART message reception and processing.
- PING/PONG request-response protocol.
- Byte-by-byte message parsing and framing.
- Fixed-size buffers with bounds checking.
- Fragmented and consecutive message handling.
- Invalid character and oversized message rejection.
- Error recovery and runtime diagnostic logging.

#### Message Processing Configuration

| Parameter | Configuration |
| --- | --- |
| Read Buffer | 128 bytes |
| Message Buffer | 64 bytes |
| Maximum Message Length | 63 characters |
| Read Timeout | 100 ms |
| Encoding | ASCII |
| Message Framing | Newline-delimited (LF or CRLF) |
| Request | `PING\r\n` |
| Response | `PONG\r\n` |
| Execution Model | Continuous processing loop |
| Logging Interface | USB CDC |

#### Validation Summary
The ESP32-S2 UART driver and diagnostic responder have successfully
compiled, validating source code compatibility, component dependencies,
and build configuration.

Runtime behavior, USB CDC logging, and physical UART communication
remain pending hardware validation.

The PING/PONG protocol establishes connectivity only and does not
provide authentication or cryptographic verification.