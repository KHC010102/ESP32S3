// #include <stdio.h>

// void app_main(void)
// {

// }


#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"driver/gpio.h"

#define LED_PIN GPIO_NUM_4
#define BUTTON_PIN GPIO_NUM_5

void app_main(void)
{
    int pre_state=1;
    int curr_state;
    int led_state=0;

        gpio_reset_pin(LED_PIN);
        gpio_set_direction(LED_PIN,GPIO_MODE_OUTPUT);

        gpio_reset_pin(BUTTON_PIN);
        gpio_set_direction(BUTTON_PIN,GPIO_MODE_INPUT);
        gpio_set_pull_mode(BUTTON_PIN,GPIO_PULLUP_ONLY);

    while(1)
    {
        curr_state=gpio_get_level(BUTTON_PIN);
        if(curr_state==0 && pre_state==1)
        {
            vTaskDelay(pdMS_TO_TICKS(50));

            if(gpio_get_level(BUTTON_PIN)==0)
            {
                led_state=!led_state;
                gpio_set_level(LED_PIN,led_state);
                if(led_state==1)
                {
                    printf("LED-ON\n");
                }
                else
                {
                    printf("LED-OFF\n");
                }
                while(gpio_get_level(BUTTON_PIN)==0)
                {
                    vTaskDelay(pdMS_TO_TICKS(10));
                }
                vTaskDelay(pdMS_TO_TICKS(50));
            }
        }
       
        pre_state=curr_state;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}