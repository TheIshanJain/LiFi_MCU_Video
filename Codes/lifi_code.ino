
//this project is made by Ishan Jain visit https://theishanjain.com/index.php/home/ for more cool projects 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
#define ldr 8

int val;
int val2;
String duration;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(ldr, INPUT_PULLUP);
  lcd.begin(16,2);
  lcd.backlight();
  lcd.setBacklight(HIGH);


  lcd.clear();
  lcd.print("______LiFi______");
  delay(3000);
  lcd.clear();
  lcd.print("Send any message");
  lcd.setCursor(0,1);
  lcd.print("TheIshanJain.Com");
  
}

void loop() {
  // put your main code here, to run repeatedly:
  int val = digitalRead(ldr);
  while(val == 0)
  {
    int val2 = digitalRead(ldr);
    duration += val2;
    if(duration == "001")
    {
      Serial.println("Received message: hi");
      lcd.clear();
      lcd.print("hi");
      delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");

    }
    if(duration == "0001")
    {
      Serial.println("Received message: hello");
      lcd.clear();
      lcd.print("hello");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "00001")
    {
      Serial.println("Received message: how are you?");
      lcd.clear();
      lcd.print("How Are You?");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "000001")
    {
      Serial.println("Received message: I am fine");
      lcd.clear();
      lcd.print("I'm Fine");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "0000001")
    {
      Serial.println("Received message: ok");
      lcd.clear();
      lcd.print("OK");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "00000001")
    {
      Serial.println("Received message: good morning");
      lcd.clear();
      lcd.print("Good Morning");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "000000001")
    {
      Serial.println("Received message: good afternoon");
      lcd.clear();
      lcd.print("Good Afternoon");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "0000000001")
    {
      Serial.println("Received message: good evening");
      lcd.clear();
      lcd.print("Good Evening");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "00000000001")
    {
      Serial.println("Received message: thank you");
      lcd.clear();
      lcd.print("Thank You");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(duration == "000000000001")
    {
      Serial.println("Received message: sorry");
      lcd.clear();
      lcd.print("Sorry");
       delay(1000);
      lcd.clear();
     lcd.print("TheIshanJain.Com");
    }
    if(val2 == 1)
    {
      duration = "";
      break;
    }
    delay(200);
  }
}
