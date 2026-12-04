#include<Wire.h>
#include<LCD-I2C.h>
#include "HX711.h"  
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"  

LCD_I2C lcd(0x27, 16, 2);

HX711 scale;
SoftwareSerial mySerial(10, 11);  
DFRobotDFPlayerMini player;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  scale.begin(A3, A2);

  Wire.begin();
  lcd.begin(&Wire);
  lcd.display();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Loading sistem..");

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer error");

    lcd.setCursor(0, 1);
    lcd.print(" READY TO USE ");
    while (true);

  }
  Serial.println("DFPlayer Mini online.");

  lcd.setCursor(0, 1);
  lcd.print("Digital scale");
  player.volume(30);
  delay(2000);
  lcd.clear();

  Serial.println("HX711 Demo");
  Serial.println("Before setting up the scale:");
  Serial.print("read: \t\t");
  Serial.println(scale.read());  

  Serial.print("read average: \t\t");
  Serial.println(scale.read_average(20));  

  Serial.print("get value: \t\t");
  Serial.println(scale.get_value(5));  

  Serial.print("get units: \t\t");
  Serial.println(scale.get_units(5), 1);  


  scale.set_scale(611.4);  
  scale.tare(); 

  Serial.println("After setting up the scale:");

  Serial.print("read: \t\t");
  Serial.println(scale.read()); 

  Serial.print("read average: \t\t");
  Serial.println(scale.read_average(20)); 

  Serial.print("get value: \t\t");
  Serial.println(scale.get_value(5)); 

  Serial.print("get units: \t\t");
  Serial.println(scale.get_units(5), 1); 

  Serial.println("Load Cell Online.");
  scale.tare();

  lcd.setCursor(0, 0);
  lcd.print("scales ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  
  float weight = scale.get_units(10);
  Serial.println(String(weight, 1) + " g");

  lcd.setCursor(0, 0);
  lcd.print("scales ready ");
  lcd.setCursor(0, 1);
  lcd.print(" weight: ");
  lcd.print(weight, 1);
  lcd.print(" g      ");

  delay(1000);
  
  if (weight > 1.0) {
    speakWeight(weight);
    delay(5000);
  }
}

void play(int file) {
  player.play(file);
  delay(1000);
}

void speakWeight(float w) {
  int intPart = (int)w;
  int decimal = (int)((w - intPart) * 11);
  play(22); 
  speakNumber(intPart);
  play(20); 
  
  if (decimal == 10) {
    play(10);
  }
  if (decimal < 10) {
    play(decimal + 1);
  }
  play(21);  // "gram"
}

void speakNumber(int num) {
  if (num >= 100) {
    play((num / 100) + 1);
    play(19);
    num %= 100;
  }
  if (num >= 20) {
    int tens = (num / 10) * 10;
    if (tens == 20) {
      play(11);
    }
    if (tens == 30) {
      play(12);
    }
    if (tens == 40) {
      play(13);
    }
    if (tens == 50) {
      play(14);
    }
    if (tens == 60) {
      play(15);
    }
    if (tens == 70) {
      play(16);
    }
    if (tens == 80) {
      play(17);
    }
    if (tens == 90) {
      play(18);
    }
    num %= 10;
  }
  if (0 < num && num < 10) {
    play(num + 1);
    num %= 10;
  }

  if (num == 19) {
    play(32);
  }

  if (num == 18) {
    play(31);
  }

  if (num == 17) {
    play(30);
  }

  if (num == 16) {
    play(29);
  }

  if (num == 15) {
    play(28);
  }

  if (num == 14) {
    play(27);
  }

  if (num == 13) {
    play(26);
  }

  if (num == 12) {
    play(25);
  }

  if (num == 11) {
    play(24);
  }

  if (num == 10) {
    play(23);
  }
}
