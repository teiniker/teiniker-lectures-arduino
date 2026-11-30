// Hardware Abstraction

uint8_t led_pin;
bool led_state;

void led_init(uint8_t pin, bool state = false)
{
    if(pin > 1 && pin < 14)
    led_pin = pin;
    else 
    led_pin = 13; // on-board LED
    
    led_state = state; 
    pinMode(led_pin, OUTPUT); 
}

void led_set_pin(void)
{
    digitalWrite(led_pin, led_state);
}

void led_on(void)
{
    led_state = true;
    led_set_pin();
}

void led_off(void)
{
    led_state = false;
    led_set_pin();
}

void led_toggle(void)
{
    led_state = !led_state;
    led_set_pin();
}

// Application 

void setup() 
{
    led_init(13);
}

void loop() 
{
  led_toggle();  
  delay(2000);                       
}
