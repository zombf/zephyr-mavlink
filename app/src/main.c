#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <common/mavlink.h>

//#define CAM_SWITCH DT_GPIO_CTLR_BY_IDX(DT_NODELABEL(cam_switch), gpios, 1); //method 1
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); //method 2 -->kell alias


#define LED_R 

/*bare-metal application*/
int main(){
    /* Setup */
    if(!gpio_is_ready_dt(&led)){
        return -1;
    }    
    gpio_pin_toggle_dt(&led);


    /* Loop */
    while (1) {
        gpio_pin_toggle_dt(&led);
        k_msleep(100U);
    }
}