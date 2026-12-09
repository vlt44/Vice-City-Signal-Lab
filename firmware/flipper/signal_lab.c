
#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <gui/view_port.h>
#include <input/input.h>
#include <stdio.h>
#include <string.h>

#define TAG "SignalLab"
#define BAUD_RATE 115200
#define RESPONSE_TIMEOUT 3000
#define RX_BUFFER_SIZE 128

// Application state
typedef struct {
    uint32_t tx_count;
    uint32_t rx_count;
    uint32_t sent_at;

    bool waiting;

    char last_tx[16];
    char last_rx[16];
    char status[24];

    FuriMutex* mutex;
    FuriStreamBuffer* rx_buffer;
} DiagnosticState;

// Render diagnostic interface
static void draw_callback(Canvas* canvas, void* context) {
    DiagnosticState* state = context;
    char text[32];

    furi_mutex_acquire(state->mutex, FuriWaitForever);

    canvas_clear(canvas);
    canvas_set_font(canvas, FontSecondary);

    canvas_draw_str(canvas, 2, 8, "VICE CITY | UART LAB");
    canvas_draw_line(canvas, 0, 10, 127, 10);

    canvas_draw_str(canvas, 2, 19, "UART: READY | 115200");

    snprintf(
        text, sizeof(text),
        "TX:%lu RX:%lu",
        (unsigned long)state->tx_count,
        (unsigned long)state->rx_count
    );

    canvas_draw_str(canvas, 2, 28, text);

    snprintf(text, sizeof(text), "TX: %s", state->last_tx);
    canvas_draw_str(canvas, 2, 37, text);

    snprintf(text, sizeof(text), "RX: %s", state->last_rx);
    canvas_draw_str(canvas, 2, 46, text);

    canvas_draw_str(canvas, 2, 55, state->status);
    canvas_draw_str(canvas, 2, 64, "OK:Ping LEFT:Reset");

    furi_mutex_release(state->mutex);
}

// Capture physical button events
static void input_callback(InputEvent* event, void* context) {
    FuriMessageQueue* queue = context;
    furi_message_queue_put(queue, event, 0);
}

// Capture incoming UART bytes
static void uart_rx_callback(
    FuriHalSerialHandle* serial,
    FuriHalSerialRxEvent event,
    void* context
) {
    DiagnosticState* state = context;

    if(event & FuriHalSerialRxEventData) {
        uint8_t byte = furi_hal_serial_async_rx(serial);

        furi_stream_buffer_send(
            state->rx_buffer,
            &byte,
            1,
            0
        );
    }
}

// Transmit diagnostic message
static void send_ping(
    FuriHalSerialHandle* serial,
    DiagnosticState* state
) {
    const uint8_t message[] = "PING\r\n";

    furi_hal_serial_tx(
        serial,
        message,
        sizeof(message) - 1
    );

    furi_hal_serial_tx_wait_complete(serial);

    state->tx_count++;
    state->sent_at = furi_get_tick();
    state->waiting = true;

    strcpy(state->last_tx, "PING");
    strcpy(state->status, "WAITING FOR PONG");

    FURI_LOG_I(TAG, "PING transmitted");
}

// Reset diagnostic state
static void reset_diagnostics(DiagnosticState* state) {
    state->tx_count = 0;
    state->rx_count = 0;
    state->waiting = false;

    strcpy(state->last_tx, "--");
    strcpy(state->last_rx, "--");
    strcpy(state->status, "IDLE");

    FURI_LOG_I(TAG, "Diagnostics reset");
}

// Application entry point
int32_t signal_lab_app(void* p) {
    UNUSED(p);

    DiagnosticState state = {0};

    state.mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    state.rx_buffer = furi_stream_buffer_alloc(
        RX_BUFFER_SIZE,
        1
    );

    reset_diagnostics(&state);

    // Acquire UART peripheral
    FuriHalSerialHandle* serial =
        furi_hal_serial_control_acquire(
            FuriHalSerialIdUsart
        );

    if(!serial) {
        FURI_LOG_E(TAG, "UART unavailable");

        furi_stream_buffer_free(state.rx_buffer);
        furi_mutex_free(state.mutex);

        return -1;
    }

    furi_hal_serial_init(serial, BAUD_RATE);

    furi_hal_serial_async_rx_start(
        serial,
        uart_rx_callback,
        &state,
        false
    );

    FURI_LOG_I(TAG, "UART initialized");

    // Initialize input queue
    FuriMessageQueue* queue =
        furi_message_queue_alloc(8, sizeof(InputEvent));

    // Initialize GUI
    ViewPort* viewport = view_port_alloc();

    view_port_draw_callback_set(
        viewport, draw_callback, &state
    );

    view_port_input_callback_set(
        viewport, input_callback, queue
    );

    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, viewport, GuiLayerFullscreen);

    bool running = true;
    InputEvent event;

    char line[16] = {0};
    size_t line_length = 0;
    bool line_overflow = false;

    // Application event loop
    while(running) {
        FuriStatus result = furi_message_queue_get(
            queue,
            &event,
            furi_ms_to_ticks(50)
        );

        furi_mutex_acquire(state.mutex, FuriWaitForever);

        // Process button events
        if(result == FuriStatusOk &&
           event.type == InputTypeShort) {

            switch(event.key) {
                case InputKeyOk:
                    if(!state.waiting) {
                        send_ping(serial, &state);
                    }
                    break;

                case InputKeyLeft:
                    reset_diagnostics(&state);
                    line_length = 0;
                    line_overflow = false;
                    break;

                case InputKeyBack:
                    running = false;
                    break;

                default:
                    break;
            }
        }

        // Process incoming UART bytes
        uint8_t byte;

        while(furi_stream_buffer_receive(
            state.rx_buffer, &byte, 1, 0
        ) == 1) {

            state.rx_count++;

            if(byte == '\r') continue;

            if(byte == '\n') {
                line[line_length] = '\0';

                if(line_overflow) {
                    strcpy(state.status, "RX LINE TOO LONG");
                } else if(line_length > 0) {
                    strcpy(state.last_rx, line);

                    FURI_LOG_I(TAG, "RX: %s", line);

                    if(state.waiting &&
                       strcmp(line, "PONG") == 0) {

                        state.waiting = false;
                        strcpy(state.status, "LINK VERIFIED");

                    } else if(!state.waiting) {
                        strcpy(state.status, "RX RECEIVED");
                    }
                }

                line_length = 0;
                line_overflow = false;

            } else if(line_length < sizeof(line) - 1) {
                line[line_length++] = (char)byte;
            } else {
                line_overflow = true;
            }
        }

        // Detect response timeout
        if(state.waiting &&
           furi_get_tick() - state.sent_at >=
               furi_ms_to_ticks(RESPONSE_TIMEOUT)) {

            state.waiting = false;

            strcpy(state.status, "RESPONSE TIMEOUT");

            FURI_LOG_W(TAG, "PONG timeout");
        }

        furi_mutex_release(state.mutex);

        view_port_update(viewport);
    }

    // Release hardware resources
    furi_hal_serial_async_rx_stop(serial);
    furi_hal_serial_tx_wait_complete(serial);
    furi_hal_serial_deinit(serial);
    furi_hal_serial_control_release(serial);

    // Release GUI resources
    gui_remove_view_port(gui, viewport);
    view_port_free(viewport);
    furi_record_close(RECORD_GUI);

    // Release allocated memory
    furi_message_queue_free(queue);
    furi_stream_buffer_free(state.rx_buffer);
    furi_mutex_free(state.mutex);

    FURI_LOG_I(TAG, "Application closed");

    return 0;
}
