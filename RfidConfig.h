#ifndef RFID_CONFIG_H
#define RFID_CONFIG_H

#include <MFRC522.h>
#include <SPI.h>

#define RST_PIN 21
#define SS_PIN 5

extern MFRC522 mfrc522;

String getUID();

#endif