// // CubeSat IoT Telemetry System - Extended Transmitter Firmware.
// Assumed ESP32, DHT11, MQ135 module and three digital IR modules.
// Verify all transmitter pins and sensor model before connecting hardware.
#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_MPU6050.h>
#include <TinyGPSPlus.h>
Adafruit_BMP280 bmp; Adafruit_MPU6050 mpu; TinyGPSPlus gps;
bool bmpOK=false, mpuOK=false;
constexpr int LM35_PIN=35;
void gpsPoll(unsigned long ms) { unsigned long start=millis(); while(millis()-start<ms) { while(Serial2.available()) gps.encode(Serial2.read()); delay(1); } }
constexpr int SS=5, RST=14, DIO0=2;
constexpr int DHT_PIN=4, MQ_PIN=34, IR_L=25, IR_R=26, IR_F=27;
constexpr int IR_ACTIVE=LOW;
DHT dht(DHT_PIN, DHT11);
unsigned long packet=0;
// -1 is an explicit unavailable-reading sentinel, NOT a measured concentration.
String reading(float v, int decimals=1) { return isnan(v) ? String("-1") : String(v,decimals); }
void sendPacket(const String &s) {
  if(s.length()>255) { Serial.println("Packet too long"); return; }
  LoRa.beginPacket(); LoRa.print(s); LoRa.endPacket(); Serial.println(s);
}
void setup() {
  Serial.begin(115200);
  Wire.begin(21,22); Serial2.begin(9600,SERIAL_8N1,16,17);
  bmpOK=bmp.begin(0x76); if(!bmpOK) bmpOK=bmp.begin(0x77);
  mpuOK=mpu.begin();
  pinMode(IR_L,INPUT); pinMode(IR_R,INPUT); pinMode(IR_F,INPUT);
  analogReadResolution(12); dht.begin();
  SPI.begin(18,19,23,SS); LoRa.setPins(SS,RST,DIO0);
  if(!LoRa.begin(433E6)) { Serial.println("LoRa init failed"); while(true) delay(1000); }
  LoRa.setSpreadingFactor(7); LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5); LoRa.setSyncWord(0xF3);
}
void loop() {
  float tc=dht.readTemperature(), hum=dht.readHumidity();
  float tf=tc*1.8f+32, hic=dht.computeHeatIndex(tc,hum,false), hif=hic*1.8f+32;
  bool l=digitalRead(IR_L)==IR_ACTIVE, r=digitalRead(IR_R)==IR_ACTIVE, f=digitalRead(IR_F)==IR_ACTIVE;
  const char* alert=f?"FRONT_BLOCKED":l&&r?"BOTH_SIDES":l?"LEFT_BLOCKED":r?"RIGHT_BLOCKED":"ALL_CLEAR";
  int raw=analogRead(MQ_PIN); float volt=analogReadMilliVolts(MQ_PIN)/1000.0f;
  String p="PKT:"+String(++packet);
  p+=",TC:"+reading(tc)+",TF:"+reading(tf)+",HUM:"+reading(hum);
  p+=",HIC:"+reading(hic)+",HIF:"+reading(hif);
  p+=",IRL:"+String(l?"DETECTED":"CLEAR")+",IRR:"+String(r?"DETECTED":"CLEAR")+",IRF:"+String(f?"DETECTED":"CLEAR");
  p+=",IRA:"+String(alert)+",IRC:"+String(int(l)+int(r)+int(f));
  p+=",RAW:"+String(raw)+",VOLT:"+String(volt,2);
  p+=",CO2:-1,CO:-1,AQI:-1,AQIC:UNAVAILABLE";
  sendPacket(p); delay(150);
  sendPacket("PKT2:NH3:-1,NOX:-1,O3:-1,ALC:-1,TOL:-1,ACE:-1,O2:-1,AIR:UNAVAILABLE");
  gpsPoll(150);
  String ext="PKT3:"+String(packet);
  ext+=",LAT:"+(gps.location.isValid() && gps.location.age()<5000 ? String(gps.location.lat(),6):String("NA"));
  ext+=",LON:"+(gps.location.isValid() && gps.location.age()<5000 ? String(gps.location.lng(),6):String("NA"));
  ext+=",ALT:"+(gps.altitude.isValid() && gps.altitude.age()<5000 ? String(gps.altitude.meters(),1):String("NA"));
  ext+=",PRESS:"+(bmpOK?String(bmp.readPressure()/100.0f,2):String("NA"));
  ext+=",BT:"+(bmpOK?String(bmp.readTemperature(),1):String("NA"));
  ext+=",LM:"+String(analogReadMilliVolts(LM35_PIN)/10.0f,1);
  if(mpuOK) { sensors_event_t a,g,t; mpu.getEvent(&a,&g,&t);
    ext+=",AX:"+String(a.acceleration.x,2)+",AY:"+String(a.acceleration.y,2)+",AZ:"+String(a.acceleration.z,2);
    ext+=",GX:"+String(g.gyro.x,2)+",GY:"+String(g.gyro.y,2)+",GZ:"+String(g.gyro.z,2);
  }
  sendPacket(ext); gpsPoll(3000);
}
