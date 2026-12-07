#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>
#include <Temperature_LM75_Derived.h>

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

float temperature;

//display stuff
uint8_t display_cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};

unsigned long display_scan_time;
uint8_t display_col_sel;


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

bool temp0[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,

};

bool temp1[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1
};

bool temp2[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1

};

bool temp3[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1
};

bool temp4[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1
};

bool temp5[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1
};

bool temp6[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1
};

bool temp7[64] = {  
        0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1
};


bool temp8[64] = {
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1
};

bool *temps[9] = {
  temp0,
  temp1,
  temp2,
  temp3,
  temp4,
  temp5,
  temp6,
  temp7,
  temp8

};

void setup() {

  //display setup
  for (uint8_t i = 0; i < 8; i++){
    pinMode(display_cols[i], OUTPUT);
  }

  led_driver.begin();
  led_driver.setOscillatorFrequency(27000000);
  led_driver.setPWMFreq(1600);
  Wire.setClock(400000); //400 khz i2c

  display_scan_time = micros();
  display_col_sel = 1;
  display_set_col(display_col_sel);

//Serial.begin(9600);

  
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



temperature = temp_sensor.readTemperatureC();
uint8_t temp_index = (uint8_t) temperature - 25;

tone(BUZZER_PIN, 400 + temp_index*10);
//noTone(BUZZER_PIN);
//analogWrite(BUZZER_PIN, 127);
display_buffer_write(&led_driver, display_col_sel, temps[temp_index]);



  
}
