#include <Wire.h> 
#include <LiquidCrystal_I2C.h> // LCD 라이브러리
#include "LowPower.h" // 태양광 모듈 라이브러리

LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display


int redLed = 9;          // r핀 설정
int greenLed = 10;       // g핀 설정
int blueLed = 11;        // b핀 설정

int LED = 13;            // 우노 LED핀 설정


void setup()
{
    // No setup is required for this library
    
    Serial.begin(9600);   // 시리얼 통신속도
    
    pinMode(redLed,OUTPUT);    // RGB 출력으로 설정
    pinMode(greenLed,OUTPUT);
    pinMode(blueLed,OUTPUT);
    pinMode(LED,OUTPUT);
    
    digitalWrite(redLed,LOW);
    digitalWrite(greenLed,LOW);
    digitalWrite(blueLed,LOW);
    
    lcd.init();                      // initialize the lcd 
    //lcd.backlight();
    //lcd.print("Hello, world!");
}

void loop() 
{
    digitalWrite(LED,LOW);
    
    //Serial.println("hello");
    //Serial.flush(); //시리얼이 모두 전송될때까지 기다린다
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("solar volt:");
    
    float solarVolt = (float)analogRead(A0) * (5.0 / 1024.0);
    
    lcd.print(solarVolt);
    lcd.setCursor(0, 1);
    lcd.print("batt volt:");
    
    float batVolt = (float)analogRead(A1) * (5.0 / 1024.0);
    
    lcd.print(batVolt);

    //솔라셀
    if(solarVolt > 4.5 )  
    {
        lcd.backlight(); //4.5V 이상일때 백라이트 전원을 깜빡인다
        delay(100);
        
        lcd.noBacklight();
    }
    else lcd.noBacklight();

    //배터리
    if(batVolt >= 4.0)  //충분할때
    {
        digitalWrite(redLed,LOW);
        digitalWrite(greenLed,HIGH);
        digitalWrite(blueLed,LOW);
        delay(50);
        
        digitalWrite(redLed,LOW);
        digitalWrite(greenLed,LOW);
        digitalWrite(blueLed,LOW);
    }
    
    else if(batVolt > 3.5 && batVolt < 4.0 )  //보통일때
    {
        digitalWrite(redLed,LOW);
        digitalWrite(greenLed,LOW);
        digitalWrite(blueLed,HIGH);
        delay(50);
        
        digitalWrite(redLed,LOW);
        digitalWrite(greenLed,LOW);
        digitalWrite(blueLed,LOW);
    }
    
    else //배터리 부족일때
    {
        digitalWrite(redLed,HIGH);
        digitalWrite(greenLed,LOW);
        digitalWrite(blueLed,LOW);
        delay(50);
        
        digitalWrite(redLed,LOW);
        digitalWrite(greenLed,LOW);
        digitalWrite(blueLed,LOW);
    }

    // Enter power down state for 8 s with ADC and BOD module disabled
   // LowPower.powerDown(SLEEP_1S, ADC_OFF, BOD_OFF);  //테스트 코드 1초마다
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);  //실제 코드 8초마다
}
