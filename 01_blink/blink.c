#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

int main() {
    // 硬件小知识：与初代 Pico 不同，Pico 2 W 的板载 LED 并未直接接在
    // RP2350 的 GPIO 上，而是接在了负责无线通信的 CYW43 芯片上，需要
    // 通过 SPI 总线间接控制。因此必须先初始化 cyw43_arch，再用
    // cyw43_arch_gpio_put() 而非普通的 gpio_put() 来控制它。
    // Hardware quirk: unlike the original Pico, the Pico 2 W's onboard LED
    // is NOT wired to a regular RP2350 GPIO pin -- it's wired to the CYW43
    // wireless chip and controlled indirectly over SPI. That's why we must
    // init cyw43_arch first and use cyw43_arch_gpio_put() instead of the
    // plain gpio_put() used for the external LEDs in the other examples.
    if (cyw43_arch_init()) {
        return -1;
    }

    while (true) {
        // 点亮 LED
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
        sleep_ms(250);
        
        // 熄灭 LED
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        sleep_ms(250);
    }
}
