#include "button_gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "iot_button.h"
#include "led_strip.h"

#define LED_GPIO 13
#define LED_COUNT 35
#define LED_BRIGHTNESS 0x02
#define BUTTON_A_GPIO 0
#define BUTTON_B_GPIO 4

static const char *TAG = "main";

static void move_led(TaskHandle_t display_task, int step) {
    // Button callbacks run on the same timer task. Send the absolute position so
    // presses still accumulate if another arrives before the display task wakes.
    static int selected_led = 0;
    selected_led = (selected_led + step + LED_COUNT) % LED_COUNT;
    xTaskNotify(display_task, selected_led, eSetValueWithOverwrite);
}

static void button_a_cb(void *arg, void *usr_data) {
    ESP_LOGI(TAG, "BUTTON A CLICKED");
    move_led(usr_data, -1);
}

static void button_b_cb(void *arg, void *usr_data) {
    ESP_LOGI(TAG, "BUTTON B CLICKED");
    move_led(usr_data, 1);
}

static void register_button(int gpio, button_cb_t callback, TaskHandle_t display_task) {
    const button_config_t config = {0};
    const button_gpio_config_t gpio_config = {.gpio_num = gpio, .active_level = 0};
    button_handle_t button;
    ESP_ERROR_CHECK(iot_button_new_gpio_device(&config, &gpio_config, &button));
    ESP_ERROR_CHECK(
        iot_button_register_cb(button, BUTTON_PRESS_DOWN, NULL, callback, display_task));
}

void app_main(void) {
    const led_strip_config_t strip_config = {
        .strip_gpio_num = LED_GPIO,
        .max_leds = LED_COUNT,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
    };
    const led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10000000,
    };
    led_strip_handle_t strip;
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &strip));

    TaskHandle_t display_task = xTaskGetCurrentTaskHandle();
    register_button(BUTTON_A_GPIO, button_a_cb, display_task);
    register_button(BUTTON_B_GPIO, button_b_cb, display_task);

    uint32_t pixel = 0;
    while (1) {
        ESP_ERROR_CHECK(
            led_strip_set_pixel(strip, pixel, LED_BRIGHTNESS, LED_BRIGHTNESS, LED_BRIGHTNESS));
        ESP_ERROR_CHECK(led_strip_refresh(strip));
        ESP_ERROR_CHECK(led_strip_set_pixel(strip, pixel, 0, 0, 0));
        xTaskNotifyWait(0, UINT32_MAX, &pixel, portMAX_DELAY);
    }
}
