#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "esp_adc/adc_oneshot.h"
#include "driver/adc.h"


//Delay function declaration
void delay_ms(int t);


#define D_WEIGHT_SWITCH GPIO_NUM_5 //Switch for Driver Weight Sensor
#define D_SEATBELT_SWITCH GPIO_NUM_9 //Switch for Driver Seatbelt Sensor
#define P_WEIGHT_SWITCH GPIO_NUM_8 //Switch for Passenger Weight Sensor
#define P_SEATBELT_SWITCH GPIO_NUM_3 //Switch for Passenger Seatbelt Sensor
#define IGNITION_SWITCH GPIO_NUM_17 // Switch for the ignition
#define LIGHT_SENSOR ADC_CHANNEL_9 // channel for the light sensor
#define HEADLIGHT_SELECTOR ADC1_CHANNEL_1 // channel for the potentiometer reading
#define ADC_ATTEN ADC_ATTEN_DB_11
#define ADC_WIDTH ADC_WIDTH_BIT_12  

#define GREEN_LED GPIO_NUM_7
#define RED_LED GPIO_NUM_38
#define BUZZER GPIO_NUM_4
#define HEADLIGHT_LEDS GPIO_NUM_18

void app_main(void)
{
    //congifures adc pins
   adc1_config_width(ADC_WIDTH);
   adc1_config_channel_atten(LIGHT_SENSOR, ADC_ATTEN);
   adc1_config_channel_atten(HEADLIGHT_SELECTOR, ADC_ATTEN);

   //setup for pins as outputs
   gpio_reset_pin(GREEN_LED);
   gpio_set_direction(GREEN_LED, GPIO_MODE_OUTPUT);
   gpio_set_level(GREEN_LED, 0);
   gpio_reset_pin(RED_LED);
   gpio_set_direction(RED_LED, GPIO_MODE_OUTPUT);
   gpio_set_level(RED_LED, 0);
   gpio_reset_pin(BUZZER);
   gpio_set_direction(BUZZER, GPIO_MODE_OUTPUT);
   gpio_set_level(BUZZER, 0);
   gpio_reset_pin(HEADLIGHT_LEDS);
   gpio_set_direction(HEADLIGHT_LEDS, GPIO_MODE_OUTPUT);

   //setup for pins as inputs
   gpio_reset_pin(D_WEIGHT_SWITCH);
   gpio_set_direction(D_WEIGHT_SWITCH,GPIO_MODE_INPUT);
   gpio_pulldown_en(D_WEIGHT_SWITCH);
   gpio_reset_pin(D_SEATBELT_SWITCH);
   gpio_set_direction(D_SEATBELT_SWITCH,GPIO_MODE_INPUT);
   gpio_pulldown_en(D_SEATBELT_SWITCH);
   gpio_reset_pin(P_WEIGHT_SWITCH);
   gpio_set_direction(P_WEIGHT_SWITCH,GPIO_MODE_INPUT);
   gpio_pulldown_en(P_WEIGHT_SWITCH);
   gpio_reset_pin(P_SEATBELT_SWITCH);
   gpio_set_direction(P_SEATBELT_SWITCH,GPIO_MODE_INPUT);
   gpio_pulldown_en(P_SEATBELT_SWITCH);
   gpio_reset_pin(IGNITION_SWITCH);
   gpio_set_direction(IGNITION_SWITCH, GPIO_MODE_INPUT);
   gpio_pulldown_en(IGNITION_SWITCH);
   gpio_reset_pin(LIGHT_SENSOR);
   gpio_set_direction(LIGHT_SENSOR,GPIO_MODE_INPUT);
   gpio_pulldown_en(LIGHT_SENSOR);

   //variables to keep track of the green light, the ignition, the text, and the headlights
   bool green_led_ready = true;
   bool green_led_on = false;
   bool ignition_failed = false;
   bool ignition_sucessful = false;
   bool welcome_txt = false;
   bool ignition_sucess_txt = false;
   bool ignition_fail_txt = false;
   bool problems_txt = false;
   bool light = false;
   bool headlights = false;
   int light_count = 0;
   int headlight_mode = 0;



   //main body loop
   while(1)
   {
        // when ignition is switched off
        if(!gpio_get_level(IGNITION_SWITCH))
        {
        gpio_set_level(BUZZER, 0);
        gpio_set_level(RED_LED, 0);
        green_led_ready = true;
        if(ignition_failed || ignition_sucessful) //resets if ignition has been tried
        {
        welcome_txt = false;
        ignition_sucess_txt = false;
        ignition_fail_txt = false;
        problems_txt = false;
        ignition_failed = false;
        ignition_sucessful = false;
        }
        }
    

       if (gpio_get_level(D_WEIGHT_SWITCH) && welcome_txt==false) //senses when driver sits down and welcome him/her to the system
       {
           printf("Welcome to enhanced alarm system model 218-W26\n");
           welcome_txt=true;
       }


       if (green_led_ready && ((gpio_get_level(D_WEIGHT_SWITCH) && gpio_get_level(D_SEATBELT_SWITCH)) &&
       (gpio_get_level(P_WEIGHT_SWITCH) && gpio_get_level(P_SEATBELT_SWITCH))))// senses if all conditions are met for ignition
       {
           gpio_set_level(GREEN_LED, 1);
           green_led_on = true;
       }
       else
       {
           green_led_on = false;
           gpio_set_level(GREEN_LED, 0);
       }

       if(gpio_get_level(IGNITION_SWITCH))
       {
       if (green_led_on && !ignition_sucessful)//ignition started and everything ready
       {
           ignition_sucessful = true;
           gpio_set_level(RED_LED, 1);
           if(!ignition_sucess_txt)
           {
            printf("Engine Started\n");
            ignition_sucess_txt = true;
           }
           green_led_ready = false;
           gpio_set_level(GREEN_LED, 0);  
       }
       else if(!green_led_on && !ignition_failed && !ignition_sucessful)//ignition started and not everything ready
       {
           green_led_ready = false;
           ignition_failed = true;
           gpio_set_level(BUZZER, 1);
           if(!ignition_fail_txt)
           {
           printf("Ignition Prohibited\n");
           ignition_fail_txt = true;
           }

           if(!problems_txt)
           {
           if(!gpio_get_level(D_WEIGHT_SWITCH))
           {
               printf("driver seat not occupied\n");
           }
           if(!gpio_get_level(D_SEATBELT_SWITCH))
           {
               printf("driver seatbelt not on\n");
           }
           if(!gpio_get_level(P_WEIGHT_SWITCH))
           {
               printf("passenger seat not occupied\n");
           }
           if(!gpio_get_level(P_SEATBELT_SWITCH))
           {
               printf("passenger seatbelt not on\n");
           }
           problems_txt = true;
        }
        }
       }

   if(ignition_sucessful)// code to controll headlights when the ignition is on
   {
    int adc_reading = adc1_get_raw(HEADLIGHT_SELECTOR);
    if(adc_reading <= 1000)
    {
        headlight_mode = 0;
    }
    else if( 1000 < adc_reading && adc_reading <= 3800)
    {
        headlight_mode = 1;
    }
    else if (adc_reading > 3800)
    {
        headlight_mode = 2;
    }
    
    if (headlight_mode == 0)
    {
        gpio_set_level(HEADLIGHT_LEDS, 0);
    }
    else if (headlight_mode == 1)
    {
        int light_reading = adc1_get_raw(LIGHT_SENSOR); 
        light = (light_reading > 1500);
        if(light == headlights)
        {
            light_count += 1;
            if(light_count >= 49 && !headlights)
            {
                light_count = 0;
                headlights = true;
                gpio_set_level(HEADLIGHT_LEDS, 1);
            }
            else if (light_count >= 98)
            {
                light_count = 0;
                headlights = false;
                gpio_set_level(HEADLIGHT_LEDS, 0);
            }
        }
        else
        {
        light_count = 0;
        }
    }
    else
    {
        gpio_set_level(HEADLIGHT_LEDS, 1);
    }

    }
    delay_ms(20);
}
}
//A function to specify delays in milliseconds
void delay_ms(int t) {
   vTaskDelay(t /portTICK_PERIOD_MS);
}
