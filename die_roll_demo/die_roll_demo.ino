#include <Adafruit_ADXL343.h>
#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_ADXL343 accel = Adafruit_ADXL343(12345);


#define BUZZER_PIN A0
#define DISP_COL_0 2
#define DISP_COL_1 3
#define DISP_COL_2 4
#define DISP_COL_3 5
#define DISP_COL_4 6
#define DISP_COL_5 7
#define DISP_COL_6 8
#define DISP_COL_7 9

#define PCA9685_ADDR 0b1000110
#define PWM_FREQ 200
#define DISPLAY_SCAN_INTERVAL 1000 //us

#define BNO085_INT A3
#define BNO085_NRST A2

//devices
Adafruit_PWMServoDriver led_driver(PCA9685_ADDR);

enum Diestate {
  STANDBY,
  ROLLING,
  DISPLAYING
};

enum Diestate die_state;
unsigned long timestamp;
bool tone_state;

float temperature;

//display stuff
uint8_t display_cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};

unsigned long display_scan_time;
uint8_t display_col_sel;
uint8_t die_index;

void display_set_col(uint8_t col){


  for (uint8_t i = 0; i < 8; i++){
    digitalWrite(display_cols[i], LOW);
  }

  digitalWrite(display_cols[col], HIGH);
}

void display_buffer_write(Adafruit_PWMServoDriver *led_driver, uint8_t columbine, bool *buffer){
  // column scanning is done externally
  // set rows according to what col is seleced

  // get row values based on col
  uint8_t rows[8];
  rows[0] = buffer[columbine];
  rows[1] = buffer[columbine + 8];
  rows[2] = buffer[columbine + 16];
  rows[3] = buffer[columbine + 24];
  rows[4] = buffer[columbine + 32];
  rows[5] = buffer[columbine + 40];
  rows[6] = buffer[columbine + 48];
  rows[7] = buffer[columbine + 56];

  

  for (uint8_t i = 0; i < 8; i++){

    uint16_t row_val = 2048 * rows[i]; // 4096/2 = 2048 (half intensity)

    led_driver->setPWM(i, 0, row_val);


  }
 
}


// temp graphics

bool die1[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
};

bool die2[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0

};

bool die3[64] = {  
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
};

bool die4[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
};

bool die5[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
};

bool die6[64] = {  
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0,
        0, 1, 0, 0, 0, 1, 0, 0
};

bool rollpattern[64] = {  
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1
};

bool dieEmpty[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
};

bool *dies[8] = {
  die1,
  die2,
  die3,
  die4,
  die5,
  die6,
  rollpattern,
  dieEmpty
};

void setup() {

  //display setup
  for (uint8_t i = 0; i < 8; i++){
    pinMode(display_cols[i], OUTPUT);
  }

  led_driver.begin();
  led_driver.setOscillatorFrequency(27000000);
  led_driver.setPWMFreq(1600);

  display_scan_time = micros();
  display_col_sel = 1;
  display_set_col(display_col_sel);

  accel.begin();
  timestamp = millis();
  die_state = STANDBY;
  Serial.begin(9600);
  die_index = 7;
  tone_state = false;
}



void loop() {

  if (micros() - display_scan_time > DISPLAY_SCAN_INTERVAL){
    display_scan_time = micros();
    if (display_col_sel < 7){
      display_col_sel++;
    }else{
      display_col_sel = 0;

    }   
    display_set_col(display_col_sel);
    
  }
  sensors_event_t event;
  accel.getEvent(&event);
  //Serial.println(event.acceleration.y);
  switch (die_state) {
    case STANDBY:
      if ((11 < event.acceleration.y) && millis() - timestamp > 500) {
        die_state = ROLLING;
        timestamp = millis();
        tone(BUZZER_PIN, 123);
      }
      break;
    case ROLLING:
      die_index = 6;
      if (((millis() - timestamp) % 200) == 0) {
        if (tone_state) {
          tone(BUZZER_PIN, 110);
          tone_state = true;
        } else {
          tone(BUZZER_PIN, 123);
          tone_state = false;
        }
      }
      if (millis() - timestamp > 1500) {
        die_state = DISPLAYING;
        die_index = (uint8_t)random(1, 6);
        timestamp = millis();
        noTone(BUZZER_PIN);
        tone(BUZZER_PIN, 454, 200);
      }
      break;
    case DISPLAYING:
      if (millis() - timestamp > 100) {
        die_state = STANDBY;
        timestamp = millis();
      }
      break;
  }
  display_buffer_write(&led_driver, display_col_sel, dies[die_index]);
}
