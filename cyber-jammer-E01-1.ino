#include "RF24.h"
#include <SPI.h>
#include "esp_bt.h"
#include "esp_wifi.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <GyverButton.h>
#include "GyverTimer.h"


#define BLUETOOTH_START 2
#define BLUETOOTH_END 80
#define BLUETOOTH_STEP 1

#define BLE_START 2
#define BLE_END 80
#define BLE_STEP 1

#define WIFI_START 12
#define WIFI_END 84
#define WIFI_STEP 20

#define ADVERTISING_START 37
#define ADVERTISING_END 39
#define ADVERTISING_STEP 1

#define MODE_COUNT 11


SPIClass *sp = nullptr;
SPIClass *hp = nullptr;

byte channel1 = 45;
byte channel2 = 45;

// radio(CE, CS)
RF24 radio1(27, 25, 10000000);   //HSPI CAN SET SPI SPEED TO 16000000 BY DEFAULT ITS 10000000
RF24 radio2(27, 5, 10000000);  //VSPI CAN SET SPI SPEED TO 16000000 BY DEFAULT ITS 10000000

GButton buttonScroll(16);

GTimer myTimer(MS); 

byte selectedMode = 1;

void initTwo(){
  sp = new SPIClass(VSPI);
  sp->begin();

  if (radio1.begin(sp)) {
    //Serial.println("radio1 Started !!!------------------------------------------------------------------------");
    radio1.setAutoAck(false);
    radio1.stopListening(); //transmisson mode
    radio1.setRetries(0, 0);
    radio1.setPALevel(RF24_PA_MAX, true);//
    radio1.setDataRate(RF24_2MBPS);
    radio1.setCRCLength(RF24_CRC_DISABLED);
    //radio1.printPrettyDetails();
    radio1.startConstCarrier(RF24_PA_MAX, channel1);
  } else {
    Serial.println("radio1 couldn't start !!!");
  }
  
  if (radio2.begin(sp)) {
    //Serial.println("radio2 Started !!!------------------------------------------------------------------------");
    radio2.setAutoAck(false);
    radio2.stopListening();
    radio2.setRetries(0, 0);
    radio2.setPALevel(RF24_PA_MAX, true);
    radio2.setDataRate(RF24_2MBPS);
    radio2.setCRCLength(RF24_CRC_DISABLED);
    //radio2.printPrettyDetails();
    radio2.startConstCarrier(RF24_PA_MAX, channel2);
  } else {
    Serial.println("radio2 couldn't start !!!");
  }
}

const byte bluetooth_channels[] = {32, 34, 46, 48, 50, 52, 0, 1, 2, 4, 6, 8, 22, 24, 26, 28, 30, 74, 76, 78, 80};
const byte ble_channels[] = {2, 26, 80};
const byte wifi_channels[] = {10, 35, 60};

void jammingWifiExperiment2(){
  int randomIndex1 = random(0, sizeof(wifi_channels) / sizeof(wifi_channels[0]) / 2);
  int randomIndex2 = random(sizeof(wifi_channels) / sizeof(wifi_channels[0]) / 2, sizeof(wifi_channels) / sizeof(wifi_channels[0]));
  channel1 = wifi_channels[randomIndex1];
  channel2 = wifi_channels[randomIndex2]; 
  radio1.setChannel(channel1);
  radio2.setChannel(channel2);
}

void jammingBluetoothExperiment2(){
  int randomIndex1 = random(0, sizeof(bluetooth_channels) / sizeof(bluetooth_channels[0]) / 2);
  int randomIndex2 = random(sizeof(bluetooth_channels) / sizeof(bluetooth_channels[0]) / 2, sizeof(bluetooth_channels) / sizeof(bluetooth_channels[0]));
  channel1 = bluetooth_channels[randomIndex1];
  channel2 = bluetooth_channels[randomIndex2]; 
  radio1.setChannel(channel1);
  radio2.setChannel(channel2);
}

void jammingBLEExperiment2(){
  int randomIndex1 = random(0, sizeof(ble_channels) / sizeof(ble_channels[0]) / 2);
  int randomIndex2 = random(sizeof(ble_channels) / sizeof(ble_channels[0]) / 2, sizeof(ble_channels) / sizeof(ble_channels[0]));
  channel1 = ble_channels[randomIndex1]; 
  channel2 = ble_channels[randomIndex2];
  radio1.setChannel(channel1);
  radio2.setChannel(channel2);
}

void jammingWifiExperiment1(){
  int randomIndex = random(0, sizeof(wifi_channels) / sizeof(wifi_channels[0]));
  byte channel = wifi_channels[randomIndex]; 
  radio1.setChannel(channel);
  radio2.setChannel(channel);
}

void jammingBluetoothExperiment1(){
  int randomIndex = random(0, sizeof(bluetooth_channels) / sizeof(bluetooth_channels[0]));
  byte channel = bluetooth_channels[randomIndex]; 
  radio1.setChannel(channel);
  radio2.setChannel(channel);
}

void jammingBLEExperiment1(){
  int randomIndex = random(0, sizeof(ble_channels) / sizeof(ble_channels[0]));
  byte channel = ble_channels[randomIndex]; 
  radio1.setChannel(channel);
  radio2.setChannel(channel);
}

void jammingBluetooth(){
  for(byte i = BLUETOOTH_START, j = BLUETOOTH_END / 2; i < BLUETOOTH_END / 2; i += BLUETOOTH_STEP, j += BLUETOOTH_STEP){
    radio1.setChannel(i);
    radio2.setChannel(j);
  }
}

void jammingBLE(){
  for(byte i = BLE_START, j = BLE_END / 2; i < BLE_END / 2; i += BLE_STEP, j += BLE_STEP){
    radio1.setChannel(i);
    radio2.setChannel(j);
  }
}

void jammingWifi(){
  for(byte i = WIFI_START, j = WIFI_END / 2; i < WIFI_END / 2; i += WIFI_STEP, j += WIFI_STEP){
    radio1.setChannel(i);
    radio2.setChannel(j);
  }
}

void jammingAdvertisong(){
  for(byte i = ADVERTISING_START; i < ADVERTISING_END; i += ADVERTISING_STEP){
    radio1.setChannel(i);
    radio2.setChannel(ADVERTISING_END - i);
  }
}

void setup() {
  //Serial.begin(115200);

  myTimer.setTimeout(180);

  setCpuFrequencyMhz(240);

  esp_bt_controller_deinit();
  esp_wifi_stop();
  esp_wifi_deinit();
  esp_wifi_disconnect();

  initTwo();

}

void loop() {
  buttonScroll.tick();

  if(buttonScroll.isClick()){
    if(selectedMode < MODE_COUNT){
      selectedMode++;
    }
    else{
      selectedMode = selectedMode % MODE_COUNT + 1;
    }
  }

  switch(selectedMode){
  case 1:
    //Serial.println("Nothing");
    break;
  case 2:
    jammingBluetooth();
    break;
  case 3:
    jammingBLE();
    break;
  case 4:
    jammingWifi();
    break;
  case 5:
    jammingAdvertisong();
    break;
  case 6:
    jammingBluetoothExperiment1();
    break;
  case 7:
    jammingBLEExperiment1();
    break;
  case 8:
    jammingWifiExperiment1();
    break;
  case 9:
    jammingBluetoothExperiment2();
    break;
  case 10:
    jammingBLEExperiment2();
    break;
  case 11:
    jammingWifiExperiment2();
    break;
  }
}
