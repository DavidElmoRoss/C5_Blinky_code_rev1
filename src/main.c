/*
Title:  RGB Blinky Program for ESP32-C5 - version 1
Date:   Monday May 1st, 2026
Author: David Elmo Ross
Description: This program will use led_strip_set_pixel_hsv to change 
             LED colours as showm below:
                                            Hue,Color
                                             0 , Red
                                            60 , Yellow
                                           120 , Green
                                           180 , Cyan
                                           240 , Blue
                                           300 , Magenta
                                           360 , Red
*/

// INCLUDE SECTION

#include "freertos/FreeRTOS.h"              // uses free RTOS
#include "freertos/task.h"                  // and freeRTOS task management
#include "esp_log.h"                        // allows for error loggin
#include "led_strip.h"                      // uses dependency espressif/led_strip: "^2.4.1"

#define LED_GPIO 27                         // GPIO Pin is set to 27
#define LED_COUNT 2                         // LED_COUNT is set to 1

/*
    led_strip is the official ESP-IDF component for driving RGB strips

    led_strip_set_pixel() - sets the RGB colour for a specific LED(index)
                          - values are from 0x00-0xff or 0-255
    led_strip_refresh()   - sends the current buffered colour to the LED
                          - must be called after changing pixels
    led_strip_clear()     - turns OFF all leds
    led_strip_set_pixel_hsv() - Low brightness blue
                                led_strip_set_pixel_hsv(led_strip, 2, 240, 255, 80);
                                                        led_strip,index,hue,saturation,value
                                                        (value controls brightness)
*/
static led_strip_handle_t led_strip;        
static void configure_led(void) 
{
    led_strip_config_t strip_config = 
    {
        .strip_gpio_num = LED_GPIO,
        .max_leds = LED_COUNT,
        .led_pixel_format = LED_PIXEL_FORMAT_GRB, // or LED_PIXEL_FORMAT_RGB
        .led_model = LED_MODEL_WS2812,
        .flags.invert_out = false,
    };
    led_strip_rmt_config_t rmt_config = 
    {
        .resolution_hz = 10 * 1000 * 1000,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    led_strip_clear(led_strip);
}

void app_main(void) 
{
    volatile short i=0;                     // used to vary hue
    configure_led();                        // set up led configuration as shown above
    while (1)                               // infinite loop
    {
        i=0;                                // set first colour to red
        while(i<360)                        // while hue is less than red
        {                                   // show colours with full saturation with brightness 50
            led_strip_set_pixel_hsv(led_strip,0,i,255,50);
            led_strip_refresh(led_strip);
            vTaskDelay(pdMS_TO_TICKS(1500));
            i=i+60;                         // add 60 to hue to move to next colour
        }
        i=240;                              // reset colour to magenta
        while(i>=0)                         // while colour is not less than or equal to red
        {                                   // show colours with full saturation with brighness 50                            
            led_strip_set_pixel_hsv(led_strip,0,i,255,50);
            led_strip_refresh(led_strip);
            vTaskDelay(pdMS_TO_TICKS(1500));
            i=i-60;                         // subtract 60 to go to previous colour
        }
        led_strip_clear(led_strip);         // clear led strip
        vTaskDelay(pdMS_TO_TICKS(1500));    // wait 1.5 seconds
    }
}   









