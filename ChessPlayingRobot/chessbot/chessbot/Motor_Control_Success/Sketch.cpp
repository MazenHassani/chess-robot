/*Begining of Auto generated code by Atmel studio */
#include <Arduino.h>
#include <avr/interrupt.h>
#include <util/delay.h>


#define TWI_FREQ 37390L  // reduce communication rate of I2C bus to 38.4 khz 
#include <Wire.h>
//Beginning of Auto generated function prototypes by Atmel Studio
int getManufacturer(char s);
int getSensorType(char s);
int getVersionNumber(char s);
int motor1(int percent);
int motor1Pos(int percent);
int motor2(int percent);
int motor1and2(int pwr1, int pwr2);
void stop(void );
void turnLeft(int pwr, long t);
void turnRight(int pwr, long t);
void straight(int pwr, long t);
void reverse(int pwr, long t);
void straightTest(void );
void turnRightTest(void );
void turnLeftTest(void );
void exampleRun(void );


//***************************************************************************************************************************
class Motor
{
private:

static const uint8_t REG_MANUFACTURER;
static const uint8_t REG_VERSION;
static const uint8_t REG_SENSOR_TYPE;
static const uint8_t NUM_BYTES;
static const uint8_t POWER[2];
static const uint8_t MODE[2];
static  const uint8_t TARGET[2];
static const  uint8_t CURRENT[2];

uint8_t channelAddress, motorNumber;
bool busy = false;
bool panic;
public:

enum modeType{ powerControlOnly = 0, constantSpeed = 1, runToPostion = 2};
	

Motor(const uint8_t channel, const uint8_t mNumber)
{
	if(channel >= 1 && channel <= 4)
		channelAddress = channel;
	else
		channelAddress = 1;	
		
	if(mNumber >= 1 && mNumber <= 2)
		motorNumber = mNumber - 1;
	else
		motorNumber = 0;	
		
	panic = false;	
}

bool move(modeType mode, uint8_t power, int32_t target)
{
	
	//if(panic || (mode != powerControlOnly && mode != constantSpeed && mode != runToPostion && (power != -128 && power > 100 && power < -100)) )
	//	return 0;
		
	Wire.beginTransmission(channelAddress);	
		
	if(mode == powerControlOnly || mode == constantSpeed )
	{
		
		Wire.write(MODE[motorNumber]);
	}
	else if(mode == runToPostion)
	{
			Wire.write(TARGET[motorNumber]);
			abs(power);
			target *= 4;
			uint8_t values[4];
			for(int i=0; i<4; ++i)
				values[3-i] = target >> i*8;

			Wire.write(values, 4);
			 
	}
	Wire.write(mode);
	Wire.write(power);
	Wire.endTransmission(0);
	return true;
}

void resetEncoder()
{
	Wire.beginTransmission(channelAddress);
	Wire.write(MODE[motorNumber]);
	Wire.write(3); // reset encoder value
	Wire.endTransmission(0);
	delay(250);	
}

int32_t getCurrentEncoder()
{
	Wire.beginTransmission(channelAddress);
	Wire.write(CURRENT[motorNumber]);
	Wire.endTransmission(1);

	Wire.requestFrom(channelAddress, 4);
	int32_t currentEncoder = 0;
	uint8_t i = 0;
	while (Wire.available())
	{
		currentEncoder |= Wire.read();
		++i;
		if(i<4)
		currentEncoder = currentEncoder<<8;
	}
	return currentEncoder;
}

int32_t getTargetEncoder()
{
	Wire.beginTransmission(channelAddress);
	Wire.write(TARGET[motorNumber]);
	Wire.endTransmission(1);

	Wire.requestFrom(channelAddress, 4);
	int32_t TargetEncoder = 0;
	uint8_t i = 0;
	while (Wire.available()) // while available,
	{
		TargetEncoder |= Wire.read();
		++i;
		if(i<4)
		TargetEncoder = TargetEncoder<<8;
	}
	return TargetEncoder;
}

void timeOut(bool status)
{
	uint8_t intStatus = (uint8_t) 1-status;
	uint8_t mode = 0xff - 0x10;
	mode |= (intStatus << 4);
	Wire.beginTransmission(channelAddress); 
	Wire.write(MODE[motorNumber]);
	Wire.write(mode);
	Wire.write(MODE[motorNumber]);
	Wire.write(mode);
	Wire.endTransmission(0);
	delay(10);
}

void initializeEncoder()
{
	const int loopCount = 1000;
	const int countsThreshold = 15;
	int oldEncoder = 0;
	int counter = 0;
	//resetEncoder();
	move(powerControlOnly,-5, 0);
	for(int i=0; i<loopCount; ++i)
	{
		int currentEncoder = getCurrentEncoder();
		if(currentEncoder == oldEncoder)
		{
			counter++;
			if(counter >= countsThreshold)
			{
				resetEncoder();
				move(powerControlOnly,0, 0);
				Serial.println("done init");
				break;
			}

		}
		else
		{
			oldEncoder = currentEncoder;
			counter = 0;
		}
		delay(50);
	}
	move(powerControlOnly,0, 0);
}

/*void criticalStop()
{
	move(powerControlOnly, 0, 0);
	panic = true;
}
*/
};
const uint8_t Motor::REG_VERSION = 0x00;
const uint8_t Motor::REG_MANUFACTURER = 0x08;
const uint8_t Motor::REG_SENSOR_TYPE = 0x10;
const uint8_t Motor::NUM_BYTES = 8;
const uint8_t Motor::POWER[2] = {0x45 ,0x46};
const uint8_t Motor::MODE[2] = {0x44 ,0x47};
const uint8_t Motor::CURRENT[2] = {0x4C ,0x50};
const uint8_t Motor::TARGET[2] = {0x40 ,0x48};
	
	
#define DEVICE_ADDRESS 0x01
#define REG_MANUFACTURER 0x08
#define REG_VERSION 0x00
#define REG_SENSOR_TYPE 0x10
#define NUM_BYTES 8
#define M1_POWER 0x45
#define M2_POWER 0x46
#define M1_MODE 0x44
#define M2_MODE 0x47
#define M1_TARGET 0x40
#define M1_CURRENT 0x4C

int getManufacturer(char *s) // return length of s
{
  int i = 0; // declare variable i which represents the index into the array; arrays begin at 0 which is why we set i=0
  // Read from device
  Wire.beginTransmission(DEVICE_ADDRESS); //begin transmission at DEVICE_ADDRESS (connect to device 0x05
  Wire.write(REG_MANUFACTURER); // write to the internal register you want to read; the manufacturer
  Wire.endTransmission(1); // send stop sequence (true(1)); master will release I2C bus

  Wire.requestFrom(DEVICE_ADDRESS, NUM_BYTES); // request 8 bytes from DEVICE_ADDRESS
  while (Wire.available()) // while available,
  {
    s[i++] = Wire.read(); // i++ increments i so we can store the new data in a sequential space on the array
  }
  s[i] = '\0'; // all strings in C are terminated with a zero (null character); need zero because zeros terminate strings and tells the print ln when to stop.
  return i; // length of the string contained in variable i 
}

uint8_t motor1getModeValue() // return length of s
{
  Wire.beginTransmission(DEVICE_ADDRESS); 
  Wire.write(M1_MODE); 
  Wire.endTransmission(1); 
  Wire.requestFrom(DEVICE_ADDRESS, 1); // request 8 bytes from DEVICE_ADDRESS
  char ch;
  while (Wire.available()) // while available,
    ch = Wire.read(); // i++ increments i so we can store the new data in a sequential space on the array
  return ch;
}

uint8_t motor2getModeValue() // return length of s
{
	Wire.beginTransmission(DEVICE_ADDRESS);
	Wire.write(M2_MODE);
	Wire.endTransmission(1);
	Wire.requestFrom(DEVICE_ADDRESS, 1); // request 8 bytes from DEVICE_ADDRESS
	char ch;
	while (Wire.available()) // while available,
	ch = Wire.read(); // i++ increments i so we can store the new data in a sequential space on the array
	return ch;
}

int getSensorType(char *s)// return length of s
{
  int i; // declare variable i which represents the index into the array; arrays begin at 0 which is why we set i=0
  // Read from device
  Wire.beginTransmission(DEVICE_ADDRESS); //begin transmission at DEVICE_ADDRESS (connect to device 0x05
  Wire.write(REG_SENSOR_TYPE); // write to the internal register you want to read; the sensor type
  Wire.endTransmission(1); // send stop sequence (true(1)); master will release I2C bus

  Wire.requestFrom(DEVICE_ADDRESS, NUM_BYTES); // request 8 bytes from DEVICE_ADDRESS
  while (Wire.available()) // while available,
  {
    s[i++] = Wire.read(); // i++ increments i so we can store the new data in a sequential space on the array
  }
  s[i] = '\0'; // all strings in C are terminated with a zero (null character); need zero because zeros terminate strings and tells the print ln when to stop.
  return i; // length of the string contained in variable i 
}

int getVersionNumber(char *s)// return length of s
{
  int i; // declare variable i which represents the index into the array; arrays begin at 0 which is why we set i=0
  // Read from device
  Wire.beginTransmission(DEVICE_ADDRESS); // begin transmission at DEVICE_ADDRESS (connect to device 0x05
  Wire.write(REG_VERSION); // write to the internal register you want to read; the sensor version
  Wire.endTransmission(1); // send stop sequence (true(1)); master will release I2C bus

  Wire.requestFrom(DEVICE_ADDRESS, NUM_BYTES); // request 8 bytes from DEVICE_ADDRESS
  while (Wire.available()) // while available,
  {
    s[i++] = Wire.read(); // i++ increments i so we can store the new data in a sequential space on the array
  }
  s[i] = '\0'; // all strings in C are terminated with a zero (null character); need zero because zeros terminate strings and tells the print ln when to stop.
  return i; // length of the string contained in variable i 
}
//********************************************************************************************************************************
/*
void ADC_init()
{
	ADMUX = 0;
	ADMUX = (1 << REFS0); // Vref = VCC, ADC0, 10bit
	ADCSRA = 0;
	ADCSRA = (1 << ADEN) | (1 << ADIE) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);  // enable ADC, start conversion, enable auto tirgger, enable ADC interrupt, ADC prescaler = 128.
	ADCSRB = 0; // free runing.
}
ISR(ADC_vect)
{
	cli();
	int adcValue = (ADCH << 8 ) | ADCL; 
	ADCH = 0;
	ADCL = 0;
	Serial.println(adcValue);
	_delay_ms(500);
	sei();
	ADCSRA |= (1 << ADSC);
}
*/
#define adcTime 1/0.064 
#define noTimeOut 2000/0.064 
double Ivalue = 0;

#define motorsCount 1
Motor motors[motorsCount] = {Motor(1,1)};

/*double getAveraged(int adcCurrSample)
{
	const int slidingWindowSize = 50;
	static uint16_t adcValues[slidingWindowSize] = {0};
	static int firstSampleIndex = 0;
	static double sum = 0;
	
	sum += adcCurrSample;
	sum -= adcValues[firstSampleIndex];
	adcValues[firstSampleIndex] = adcCurrSample;
	firstSampleIndex++;
	firstSampleIndex = firstSampleIndex % slidingWindowSize;
	
	return sum/slidingWindowSize;
	
}
*/
/*
double getSum(double averagedSample)
{
	const int slidingWindowSize = 10;
	static double averagedValues[slidingWindowSize] = {0};
	static int firstSampleIndex = 0;
	static double sum = 0;
	
	
	sum += averagedSample;
	sum -= averagedValues[firstSampleIndex];
	averagedValues[firstSampleIndex] = averagedSample;
	firstSampleIndex++;
	firstSampleIndex = firstSampleIndex % slidingWindowSize;
	
	double sum1 = sum;
	return sum1;
}
*/

/*ISR(TIMER1_COMPA_vect, ISR_NOBLOCK) // for adc frequency
{
	OCR1A = TCNT1 + adcTime;
	
	#define adcPin A0
	double currSample = getAveraged(analogRead(adcPin));
	
	#define criticalSum 1500
	static int startConcidering = 0;
	double sum = 0.3333;
	if(startConcidering < 5000)
		startConcidering++;
	else
	{
		sum = getSum(currSample);
		Serial.print("sum = ");
		Serial.println(sum);
		if(abs(sum) >= criticalSum)
		{
			TIMSK1 &= ~(1 << OCIE1A);
			
			//for(int i=0; i<motorsCount; ++i)
			//motors[i].criticalStop();
			
			
			//Serial.println("hello");

			while(1)
			{
				digitalWrite(13, !digitalRead(13));
				_delay_ms(250);
			}
			
		}	
		
		
	}
	


	Ivalue = 5.0*currSample/1024.0;
	Ivalue = (Ivalue - 2.5)/0.160;
	
	static uint16_t printingCounter = 0;
	#define printSamples 5
	printingCounter++;
	if(printingCounter >= printSamples)
	{
		printingCounter = 0;
		Serial.print(Ivalue);
		Serial.print(" ");
		Serial.println(sum);
		
	}
	
}
*/
/*ISR(TIMER1_COMPB_vect, ISR_NOBLOCK) // for no TimeOUt 
{
	//TODO
	OCR1B = TCNT1 + noTimeOut;
	
}
*/
/*void timer1_init()
{
	TCCR1A = 0; // normal mode
	TCCR1B = (1 << CS12) | (0 << CS11) | (1 << CS10); // 1024 prescaler
	TCCR1C = 0;
	TCNT1 = 0;
	OCR1A = adcTime; // adc timer
	OCR1B = noTimeOut; // no time out for HITechnic
	TIMSK1 = (1 << OCIE1B) | (1 << OCIE1A); // enable compare match for A and B
	
}
*/
void setup()
{
  pinMode(13, OUTPUT);
  Serial.begin(115200);
  Wire.begin(); 
  //TWBR=206;
  //TWSR|=(1<<TWPS0);

  //pinMode(A0, INPUT); 
  //timer1_init();	
  
}


void loop()
{
	motors[0].move(motors[0].powerControlOnly,20,0);
	/*	
	while(1)
	{
		motors[0].getCurrentEncoder();	
		_delay_ms(100);
	}
	*/
	/*

	while(1)
	{
		Serial.println();
		delay(100);
	}
	*/
}


/*
void loop()
{
	Serial.println(motor1getModeValue());
	timeOut(false);
	Serial.println(motor1getModeValue());
	motor1ResetEncoder();
	motor1(-10);
	const int loopCount = 1000;
	const int countsThreshold = 15;
	int oldEncoder = 0;
	int counter = 0;
	for(int i=0; i<loopCount; ++i)
	{
		int currentEncoder = getMotor1CurrentEcoder();
		if(currentEncoder == oldEncoder)
		{
			counter++;
			motor1(-5);
			if(counter >= countsThreshold)
			{
				motor1ResetEncoder();
				motor1(0);
				Serial.println("reset done");
				break;
			}

		}
		else
		{
			oldEncoder = currentEncoder;
			counter = 0;
			motor1(-10);
		}
		delay(50);
	}
	
	Serial.println("finished");
	motor1Position(500, 20);
	
	
	counter = 0;
	while(1)
	{
		int currentEncoder = getMotor1CurrentEcoder();
		if(currentEncoder == oldEncoder)
		{
			counter++;
			if(counter >= countsThreshold)
			{
				motor1SetTargetEncoder(currentEncoder, 0);
				Serial.println("no noise");
				break;
			}

		}
		else
		{
			oldEncoder = currentEncoder;
			counter = 0;
		}
		delay(50);
	}
	
	while(1)
	{
		Serial.print(getMotor1CurrentEcoder());
		 Serial.print(" ");
		 Serial.println(getMotor1TargetEcoder());
		delay(100);
		
	}
	
	
	
}


void loop()
{ 
	
	
	
  motor1ResetEncoder();
 
  motor1Position(180, 5);
  delay(80);
  bool busy = false;
  do  
  {
	  Serial.println(getMotor1CurrentEcoder());
	  busy = motor1getModeValue() >> 7; 
	  delay(100); // delay(15) is optimal for busy
  } 
  while(busy);
  digitalWrite(13, !digitalRead(13));
  delay(1000);
  motor1ResetEncoder();
  motor1Position(-180, 5);
  delay(50);
	do
	{
		busy = motor1getModeValue() >> 7;
		delay(15);
	}
	while(busy);
	digitalWrite(13, !digitalRead(13));
  
 while (1);
  
  while(1)
  { 
	    delay(100);
	   Serial.println(getMotor1CurrentEcoder());
	
  }


  
}
*/