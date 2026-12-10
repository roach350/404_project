/*
 * ELE404 LED Matrix Thing Orientation Demo
 */

#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>
#include <Temperature_LM75_Derived.h>
#include <Adafruit_ADXL343.h>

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
Generic_LM75 temp_sensor;
Adafruit_ADXL343 accel = Adafruit_ADXL343(12345);

sensors_event_t accel_event;


float temperature;

//display stuff
uint8_t display_cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};

unsigned long display_scan_time;
uint8_t display_col_sel;

// orientation demo
uint8_t level_x, level_y;
bool orient_disp_buffer[64];


void display_set_col(uint8_t col){


  for (uint8_t i = 0; i < 8; i++){
    digitalWrite(display_cols[i], LOW);
  }

  digitalWrite(display_cols[col], HIGH);
}

void display_buffer_write(Adafruit_PWMServoDriver *led_driver, uint8_t col, bool *buffer){
  // column scanning is done externally
  // set rows according to what col is seleced

  // get row values based on col
  uint8_t rows[8];
  rows[0] = buffer[col];
  rows[1] = buffer[col + 8];
  rows[2] = buffer[col + 16];
  rows[3] = buffer[col + 24];
  rows[4] = buffer[col + 32];
  rows[5] = buffer[col + 40];
  rows[6] = buffer[col + 48];
  rows[7] = buffer[col + 56];

  

  for (uint8_t i = 0; i < 8; i++){

    uint16_t row_val = 2048 * rows[i]; // 4096/2 = 2048 (half intensity)

    led_driver->setPWM(i, 0, row_val);


  }
 
}
void buffer_clr(bool* buffer){

  memset(buffer, false, 64);
}

void buffer_pixel_write(bool* buffer, uint8_t x, uint8_t y){

  buffer[8 * y + x] = true;
}



void setup() {

  //display setup
  for (uint8_t i = 0; i < 8; i++){
    pinMode(display_cols[i], OUTPUT);
  }

  led_driver.begin();
  led_driver.setOscillatorFrequency(27000000);
  led_driver.setPWMFreq(1600);
  //Wire.setClock(400000); //400 khz i2c

  display_scan_time = micros();
  display_col_sel = 1;
  display_set_col(display_col_sel);

  //orientation setup
  level_x = 4;
  level_y = 4;
  
  accel.begin();
  accel.setRange(ADXL343_RANGE_16_G);

//Serial.begin(9600);

  
}

void loop() {

  //get accel data
  accel.getEvent(&accel_event);


  if (micros() - display_scan_time > DISPLAY_SCAN_INTERVAL){
    display_scan_time = micros();
    if (display_col_sel < 7){
      display_col_sel++;
    }else{
      display_col_sel = 0;

    }   
    display_set_col(display_col_sel);
    
  }

  //orientation x mapping
  switch ((int8_t) floor(accel_event.acceleration.y)){
    case -9:
      level_x = 0;
      break;
    case -8:
      level_x = 0;
      break;
    case -7:
      level_x = 0;
      break;
    case -6:
      level_x = 1;
      break;
    case -5:
      level_x = 1;
      break;
    case -4:
      level_x = 1;
      break;
    case -3:
      level_x = 2;
      break;
    case -2:
      level_x = 2;
      break;            
    case -1:
      level_x = 3;
      break;
    case 0:
      level_x = 3;
      break;
    case 1:
      level_x = 3;
      break;
    case 2:
      level_x = 4;
      break;   
    case 3:
      level_x = 4;
      break;   
    case 4:
      level_x = 5;
      break;   
    case 5:
      level_x = 5;
      break;   
    case 6:
      level_x = 6;
      break;   
    case 7:
      level_x = 6;
      break;   
    case 8:
      level_x = 7;
      break;   
    case 9:
      level_x = 7;
      break;                   
  }

  //orientation y mapping
  switch ((int8_t) floor(-1 * accel_event.acceleration.x)){
    case -9:
      level_y = 0;
      break;
    case -8:
      level_y = 0;
      break;
    case -7:
      level_y = 0;
      break;
    case -6:
      level_y = 1;
      break;
    case -5:
      level_y = 1;
      break;
    case -4:
      level_y = 1;
      break;
    case -3:
      level_y = 2;
      break;
    case -2:
      level_y = 2;
      break;            
    case -1:
      level_y = 3;
      break;
    case 0:
      level_y = 3;
      break;
    case 1:
      level_y = 3;
      break;
    case 2:
      level_y = 4;
      break;   
    case 3:
      level_y = 4;
      break;   
    case 4:
      level_y = 5;
      break;   
    case 5:
      level_y = 5;
      break;   
    case 6:
      level_y = 6;
      break;   
    case 7:
      level_y = 6;
      break;   
    case 8:
      level_y = 7;
      break;   
    case 9:
      level_y = 7;
      break;                   
  }
  
  /*
  Serial.print(level_x);
      Serial.print("  ");

  Serial.print(accel_event.acceleration.x);
    Serial.print("  ");
  Serial.print(accel_event.acceleration.y);
    Serial.print("  ");
  Serial.println(accel_event.acceleration.z);
  
*/
  
  buffer_clr(orient_disp_buffer);
  buffer_pixel_write(orient_disp_buffer, level_x, level_y);
  display_buffer_write(&led_driver, display_col_sel, orient_disp_buffer);

  
}
