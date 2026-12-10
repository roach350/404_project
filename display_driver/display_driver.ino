#include <Adafruit_PWMServoDriver.h>

//#include <PCA9685_LED_DRIVER.h>
#include <Wire.h>
#include <Arduino.h>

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
#define DISPLAY_SCAN_INTERVAL 10000 //us

#define BNO085_INT A3
#define BNO085_NRST A2

#define BOUNCE_INTERVAL 500

unsigned long display_scan_time, bounce_time;
uint8_t display_col_sel;

uint8_t row_buffer[8];
Adafruit_PWMServoDriver led_driver(PCA9685_ADDR);
bool working;


uint8_t display_cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};



uint8_t test_graphic[64] = {	
        1, 1, 1, 1, 1, 1, 1, 1,
				1, 0, 0, 0, 0, 0, 0, 1,
				1, 0, 1, 1, 1, 1, 0, 1,
				1, 0, 1, 0, 0, 1, 0, 1,
				1, 0, 1, 0, 0, 1, 0, 1,
				1, 0, 1, 1, 1, 1, 0, 1,
				1, 0, 0, 0, 0, 0, 0, 1,
				1, 1, 1, 1, 1, 1, 1, 1
};

uint8_t test_graphic1[64] = {  
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        0, 1, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0
};



uint8_t test_graphic2[64] = {  
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0
};


uint8_t die_roll[64] = {  
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 1, 1, 0, 0, 1, 1, 0
};

uint8_t die_roll5[64] = {  
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 1, 1, 0, 0, 0,
        0, 0, 0, 1, 1, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 1, 0, 0, 1, 1, 0,
        0, 1, 1, 0, 0, 1, 1, 0
};


uint8_t bounce_buffer[64];

uint8_t bounce_x, bounce_y;
int8_t bounce_dx, bounce_dy;


void single_test(uint8_t col, uint8_t row){



	digitalWrite(display_cols[col], HIGH);
	//led_driver.setPWM(row, PWM_FREQ);
	//led_driver.update();


}


void display_set_col(uint8_t col){


	for (uint8_t i = 0; i < 8; i++){
		digitalWrite(display_cols[i], LOW);
	}

	digitalWrite(display_cols[col], HIGH);
}

void buffer_clr(uint8_t* buffer){

	memset(buffer, 0, 64);
}

void buffer_pixel_write(uint8_t* buffer, uint8_t x, uint8_t y){

	buffer[8 * y + x] = 1;
}


void bounce(uint8_t *buffer, uint8_t &x, uint8_t &y, int8_t &dx, int8_t &dy){

  buffer_clr(buffer);

  if (x > 6){
      dx *=-1;
        tone(BUZZER_PIN, 454, 100);

      
  }
   if (y > 6){
      dy *=-1;
        tone(BUZZER_PIN, 454, 100);

      
  }

  if (x < 1){
      dx *=-1;
        tone(BUZZER_PIN, 454, 100);


  }

  if (y < 1){
    dy *=-1;
      tone(BUZZER_PIN, 454, 100);

  }

  x += dx;
  y += dy;

  buffer_pixel_write(buffer, x, y);

  
}






void display_buffer_write(Adafruit_PWMServoDriver *led_driver, uint8_t columbine, uint8_t *buffer){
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

void fill_row_buffer(uint8_t *rows, uint8_t *buffer, uint8_t columbine){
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

  }

  
}

void display_buffer_write_fast(Adafruit_PWMServoDriver *led_driver, uint8_t *rows){
  led_driver->setPWM(0, 0, 2048 * rows[0]);
  led_driver->setPWM(1, 0, 2048 * rows[1]);
  led_driver->setPWM(2, 0, 2048 * rows[2]);
   led_driver->setPWM(3, 0, 2048 * rows[3]);
  led_driver->setPWM(4, 0, 2048 * rows[4]);
   led_driver->setPWM(5, 0, 2048 * rows[5]);
  led_driver->setPWM(6, 0, 2048 * rows[6]);
  led_driver->setPWM(7, 0, 2048 * rows[7]);

}



void setup() {
	// put your setup code here, to run once:

	//set cols as output
	uint8_t cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};

	for (uint8_t i = 0; i < 8; i++){
		pinMode(cols[i], OUTPUT);
	}


	//led driver setup
	working = led_driver.begin();
	led_driver.setOscillatorFrequency(27000000);
	led_driver.setPWMFreq(1600);
  Wire.setClock(400000); //400 khz i2c
  //Wire.setClock(1000000); //1000 khz i2c

	// zero out


	/*
	   for (uint8_t i = 0; i < 8; i++){
	   led_driver.setPWM(i, 999);

	   }


	   led_driver.update();	
	 */

	display_scan_time = micros();
	display_col_sel = 1;

	//Serial.begin(9600);
	//single_test(0, 0);



	pinMode(BNO085_NRST, OUTPUT);
	pinMode(BNO085_INT, INPUT);


	//digitalWrite(DISP_COL_0, HIGH);
	digitalWrite(BNO085_NRST, HIGH);

  /*

	//enable all rows for testing
	for (uint8_t pwmnum=0; pwmnum < 8; pwmnum++) {
		led_driver.setPWM(pwmnum, 0, 4096/2);
	}
*/

    display_set_col(display_col_sel);

  //set up bounce
  randomSeed(millis());
  bounce_x = random(1, 7);
  bounce_y = random(1, 7);
  bounce_dx = 1;
  bounce_dy = 1;
  bounce_time = millis();


}




void loop() {
	//display col advance


	if (micros() - display_scan_time > DISPLAY_SCAN_INTERVAL){
		display_scan_time = micros();
		if (display_col_sel < 7){
			display_col_sel++;
		}else{
			display_col_sel = 0;

		}   
		display_set_col(display_col_sel);
		
	}


  //display_set_col(bounce_x);

  
  if (millis() - bounce_time > BOUNCE_INTERVAL){
    bounce(bounce_buffer, bounce_x, bounce_y, bounce_dx, bounce_dy);
    bounce_time = millis();
  }
  

display_buffer_write(&led_driver, display_col_sel, bounce_buffer);

//display_buffer_write(&led_driver, display_col_sel, die_roll5);


//fill_row_buffer(row_buffer, test_graphic, display_col_sel);
//display_buffer_write_fast(&led_driver, row_buffer);

	//Serial.println(display_col_sel);

}
