#include <SPI.h>
#include <MFRC522.h>
 
#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN, RST_PIN);

#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
SoftwareSerial softwareSerial(6,7);
DFRobotDFPlayerMini player;

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,20,4);

void setup() 
{
  Serial.begin(9600);  
  softwareSerial.begin(9600);

  lcd.init();
  lcd.backlight();
  
  SPI.begin();     
  mfrc522.PCD_Init();   

  Serial.println("Approximate your card to the reader...");

  if (!player.begin(softwareSerial)) 
  {
    Serial.println("Connecting to DFPlayer Mini failed!");
    
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("  CHECKING MODULES  ");
    lcd.setCursor(0,2);
    lcd.print("    RTC MODULE OK   ");
    lcd.setCursor(0,3);
    lcd.print("  DF PLAYER FAILED  ");
    
    while(1)
      delay(100);
  } 
  else 
  {
    Serial.println("OK");
    player.volume(30);
  }
}

void loop() 
{
  if (!mfrc522.PICC_IsNewCardPresent()) 
    return;

  if (!mfrc522.PICC_ReadCardSerial()) 
    return;

  Serial.print("UID tag :");
  String content= "";

  for (byte i = 0; i < mfrc522.uid.size; i++) 
  {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);

    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  Serial.println();
  content.toUpperCase();

  Serial.print("Message : ");

  if (content.substring(1) == "BD 31 15 2B")
  {
    Serial.println("Authorized access - Card 1");
    player.play(1);
    delay(2000);
  }
  else if (content.substring(1) == "AA BB CC DD")   // 🔁 CHANGE THIS TO ANOTHER CARD UID
  {
    Serial.println("Authorized access - Card 2");
    player.play(2);
    delay(2000);
  }
  else
  {
    Serial.println("Access denied");
    delay(500);
  }
}