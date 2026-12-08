#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <gui/view_port.h>
#include <input/input.h>

// Rendering the user interface
static void draw_callback(Canvas* canvas, void* context) {
    UNUSED(context);

    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 4, 15, "VICE CITY SIGNAL LAB");

    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 4, 35, "OK: Send PING");
    canvas_draw_str(canvas, 4, 50, "BACK: Exit");
}

// Handling user input
static void input_callback(InputEvent* event, void* context) {
    FuriMessageQueue* queue = context;
    furi_message_queue_put(queue, event, 0);
}

// Application entry point
int32_t signal_lab_app(void* p) {
    UNUSED(p);

    // Initialize UART
    FuriHalSerialHandle* serial =
        furi_hal_serial_control_acquire(
            FuriHalSerialIdUsart
        );

    if(!serial) return -1;

    furi_hal_serial_init(serial, 115200);

    // Initialize input queue
    FuriMessageQueue* queue =
        furi_message_queue_alloc(8, sizeof(InputEvent));

    // Initialize display
    ViewPort* viewport = view_port_alloc();

    view_port_draw_callback_set(
        viewport, draw_callback, NULL
    );

    view_port_input_callback_set(
        viewport, input_callback, queue
    );

    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, viewport, GuiLayerFullscreen);

    // Application event loop
    bool running = true;
    InputEvent event;

    while(running) {
        if(furi_message_queue_get(
            queue, &event, FuriWaitForever
        ) == FuriStatusOk) {

            if(event.type == InputTypeShort) {
                if(event.key == InputKeyOk) {
                    const uint8_t message[] = "PING\r\n";

                    furi_hal_serial_tx(
                        serial,
                        message,
                        sizeof(message) - 1
                    );
                }

                if(event.key == InputKeyBack) {
                    running = false;
                }
            }
        }
    }

    // Release resources
    furi_hal_serial_tx_wait_complete(serial);
    furi_hal_serial_deinit(serial);
    furi_hal_serial_control_release(serial);

    // Clean up GUI and message queue
    gui_remove_view_port(gui, viewport);
    view_port_free(viewport);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(queue);

    return 0;
}