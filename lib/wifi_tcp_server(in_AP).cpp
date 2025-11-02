#include <Arduino.h>
#include<WiFi.h>
String ssid = "ESP_Server";
String passwd = "123456789";
WiFiServer server(5000);
void setup(){
    Serial.begin(9600);
    Serial.println("...HOSTING SERVER");
    pinMode(0,OUTPUT);
    digitalWrite(0,LOW);
    delay(2000);
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid,passwd,1,0,1);
    server.begin();
    Serial.print("IP = ");
    Serial.println(WiFi.softAPIP());
}
void loop(){
    WiFiClient cli = server.available();
    if(cli){
        Serial.println();
        Serial.println("Connected...");
        while(cli.connected() == 1){
            cli.println("esp sending data...");
            delay(1000);
            // we are adding below section to confirm that client has disconnected ot not by reading data it. in above code
            // we are just writing so after disconnecting client cli.connected() would get know when TCP timeout is 2min approx
            if(cli.available()){  
                String data = cli.readStringUntil('/n');
                Serial.println(data);
            }
            if(WiFi.softAPgetStationNum() == 0){
                break;
            }
        } 
        Serial.println("...DISCONNECTED...");
        cli.stop();
    }else{
        Serial.print(".");
        digitalWrite(0,LOW);
        delay(1000);
        digitalWrite(0,HIGH);
        delay(1000);
    }
}