#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <common/mavlink.h>
#include <mavlink_helpers.h>

//#define CAM_SWITCH DT_GPIO_CTLR_BY_IDX(DT_NODELABEL(cam_switch), gpios, 1); //method 1
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); //method 2 -->kell alias
static const struct device *wifilink = DEVICE_DT_GET(DT_NODELABEL(usart1));

uint8_t buffer[MAVLINK_MAX_PACKET_LEN];

void send_mavlink_packet(const struct device *dev, const uint8_t *data, int len){
    for (int i = 0; i<len; i++) {
        uart_poll_out(dev, data[i]);
    }
}

/*bare-metal application*/
int main(){
    /* Setup */
    if(!gpio_is_ready_dt(&led)){
        return -1;
    }    
    gpio_pin_toggle_dt(&led);
        
    mavlink_message_t msg = {0};
    //pacekage mavlink heartbeat message
    mavlink_msg_heartbeat_pack(1, 1, &msg, MAV_TYPE_GENERIC, MAV_AUTOPILOT_INVALID, 0x0, 0x0, MAV_STATE_ACTIVE);
    uint16_t len = mavlink_msg_to_send_buffer(buffer, &msg);
    
     send_mavlink_packet(wifilink, buffer, len);

    /* Loop */
    while (1) {


        //uart_fifo_fill(uart_dev, buffer, len);
        gpio_pin_toggle_dt(&led);
        k_msleep(100U);
    }
}