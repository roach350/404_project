#include <Adafruit_PWMServoDriver.h>

//#include <PCA9685_LED_DRIVER.h>
#include <Wire.h>
#include <Arduino.h>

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
#define DISPLAY_SCAN_INTERVAL 500 //us

#define BNO085_INT A3
#define BNO085_NRST A2



unsigned long display_scan_time;
uint8_t display_col_sel;
Adafruit_PWMServoDriver led_driver(PCA9685_ADDR);
bool working;


  uint8_t display_cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};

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

void display_buffer_clr(uint8_t* buffer){

	memset(buffer, 64, 0);
}

void display_buffer_pixel(uint8_t* buffer, uint8_t x, uint8_t y){

	buffer[8 * y + x] = 1;
}


void display_row_sel(uint8_t* buffer, uint8_t col){

	//enable rows via PCA based on selected col and buffer


}



void setup() {
  // put your setup code here, to run once:

  //set cols as output
  uint8_t cols[8] = {DISP_COL_0, DISP_COL_1, DISP_COL_2, DISP_COL_3, DISP_COL_4, DISP_COL_5, DISP_COL_6, DISP_COL_7};

  for (uint8_t i = 0; i < 8; i++){
      pinMode(i, OUTPUT);
  }


//led driver setup
	 working = led_driver.begin();
led_driver.setOscillatorFrequency(27000000);
  led_driver.setPWMFreq(1600);

	// zero out


  /*
	for (uint8_t i = 0; i < 8; i++){
		led_driver.setPWM(i, 999);

	}

 
	led_driver.update();	
*/

	display_scan_time = millis();
	display_col_sel = 0;

	Serial.begin(9600);
 //single_test(0, 0);



  pinMode(BNO085_NRST, OUTPUT);
  pinMode(BNO085_INT, INPUT);


 digitalWrite(DISP_COL_0, HIGH);
 digitalWrite(BNO085_NRST, HIGH);

  //enable all rows for testing
  for (uint8_t pwmnum=0; pwmnum < 8; pwmnum++) {
      led_driver.setPWM(pwmnum, 0, 4096/2);
    }

 
}




void loop() {
  // put your main code here, to run repeatedly:


	//display col advance
	if (micros() - display_scan_time > DISPLAY_SCAN_INTERVAL){
    display_set_col(display_col_sel);
		display_scan_time = micros();
		if (display_col_sel < 7){
			display_col_sel++;
		}else{
			display_col_sel = 0;

		}		
	}

 
	//Serial.println(display_col_sel);



}
