#include <Wire.h>
#include <Adafruit_RGBLCDShield.h>
#include <utility/Adafruit_MCP23017.h>

Adafruit_RGBLCDShield lcd = Adafruit_RGBLCDShield();

enum state {
  sync = 0, 
  main = 1
} currentState = main;

struct message {
  String operation;
  int employeeID;
  int payGrade;
  String jobTitle;
};

struct employee {
  int employeeID;
  int payGrade;
  String jobTitle;
  String penStatus;
};

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.setBacklight(3);
}

void loop() {
  static String data;
  static employee currentEmployees[10];
  static int currentIDs[10];
  static int tailPtr = 0;
  message currentMessage;
  switch (currentState) {
    case 0:
      Serial.write("R");
      delay(2000);
      data = Serial.readString();
      if (data == "BEGIN") {
        currentState = main;
        Serial.print("BASIC");
      }
      break;
    case 1:
      lcd.setBacklight(7);
      data = Serial.readString();
      String slice;
      bool opReceived = 0;
      bool messageReceived = 0;
      int expectedOps = 0;
      int opNum = 1;
      for (char& x: data) {
        if (x != 45) {
          slice += x;
        }
        else if (!opReceived) {
          opReceived = 1;
          if (slice == "ADD") {
            currentMessage.operation = "ADD";
            expectedOps = 3;
          }
          else if (slice == "PST") {
            currentMessage.operation = "PST";
            expectedOps = 2;
          }
          slice = "";
        }
        else if (opNum <= expectedOps && opReceived) {
          if (currentMessage.operation == "ADD") {
            if (slice.length() == 7 && opNum == 1) {
              bool duplicate = 0;
              Serial.print(duplicate);
              for (auto& y: currentIDs) {
                if (y == slice) {
                  duplicate = 1;
                  break;
                }
              }
              if (!duplicate) {
                currentMessage.employeeID = slice;
                opNum++;
              }
              else {
                Serial.println("Employee already exists");
              }
            }
            else if (slice.length() == 1 && opNum == 2) {
              currentMessage.payGrade = slice;
              opNum++;
            }
            else if (slice.length() >= 3 && slice.length() <= 17 && opNum == 3) {
              currentMessage.jobTitle = slice;
              opNum++;
              messageReceived = 1;
            }
            else {
              if (currentMessage.employeeID.length() != 7) {
                Serial.println("EmployeeID length should be 7 characters");
              }
              if (currentMessage.payGrade.length() != 1) {
                Serial.println("Pay grade should be one character");
              }
              if (currentMessage.jobTitle.length() < 3 || currentMessage.jobTitle.length() > 17) {
                Serial.println("Job title should be between 3 and 17 characters");
              }
            }
          }
          else if (currentMessage.operation == "PST") {

          }
          slice = "";
        }
      }
      Serial.print(messageReceived);
      if (messageReceived) {
        if (currentMessage.operation == "ADD") {
          currentEmployees[tailPtr] = {currentMessage.employeeID, currentMessage.payGrade, currentMessage.jobTitle, String("PEN")};
          currentIDs[tailPtr] = currentMessage.employeeID;
          tailPtr++;
        }
      }
      for (auto& x: currentEmployees) {
        Serial.print(String(x).employeeID + x.jobTitle + String(x.payGrade) + x.penStatus);
      }
      break;
    default:
      break;
  }
}
