#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
Adafruit_MPU6050 mpu; 


const char* ssid = "Wokwi-GUEST";
const char* password = "";

WiFiClient client;

const char* SERVER_HOST = "";
const uint16_t SERVER_PORT = 5000;
void setup() {
  pinMode(2, OUTPUT); //triger
  pinMode(10, INPUT);//echo
  Serial.begin(115200);
  Wire.begin(8, 9);
  Serial.println("Hello, ESP32-S2!");
  
  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }  
  {
  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());
   }

}

void loop() {
 digitalWrite(2, LOW);
 delayMicroseconds(2);
 digitalWrite(2, HIGH);
 delayMicroseconds(10);
 digitalWrite(2, LOW);

 long value = pulseIn(10,HIGH);
 long data  = value/58;
 Serial.println(data);

 sensors_event_t a, g, temp;

 mpu.getEvent(&a, &g, &temp);

  float gyroZ = g.gyro.z * 180.0 / PI;

  Serial.print("Gyro Z: ");
  Serial.print(gyroZ);

  if (gyroZ > 5) {
    Serial.println(" | TURN DIRECTION A");
  }
  else if (gyroZ < -5) {
    Serial.println(" | TURN DIRECTION B");
  }
  else {
    Serial.println(" | NO SIGNIFICANT TURN");
  }

  if(!client.connect(SERVER_HOST,SERVER_PORT)){
    Serial.println("connection fail...");
    delay(3000);
    return;
  }
  
  String body = "ultra_data=" + String(data) +
                "&gyro_data=" + String(gyroZ);
   client.println(body);              
  delay(10); // this speeds up the simulation
}
