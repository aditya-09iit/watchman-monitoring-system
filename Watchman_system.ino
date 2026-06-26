const int batteryLED = 12;
const int commsLED = 11;
const int depthLED = 10;
const int faultLED = 9;

unsigned long batteryHeartbeat = 0;
unsigned long commsHeartbeat = 0;
unsigned long depthHeartbeat = 0;
unsigned long batteryPrev = 0;
unsigned long commsPrev = 0;
unsigned long depthPrev = 0;

void setup() {
  pinMode(batteryLED, OUTPUT);
  pinMode(commsLED, OUTPUT);
  pinMode(depthLED, OUTPUT);
  pinMode(faultLED, OUTPUT);

  Serial.begin(9600);
}

void batteryTask() {
  if (millis() - batteryPrev >= 500) {
    batteryPrev = millis();
    
      batteryHeartbeat = millis();


    digitalWrite(batteryLED, !digitalRead(batteryLED));

    Serial.println("Battery Task OK");
  }
}

void commsTask() {
  if (millis() - commsPrev >= 1000) {
    commsPrev = millis();
	
     commsHeartbeat = millis();
    
    digitalWrite(commsLED, !digitalRead(commsLED));

    Serial.println("Communication Task OK");
  }
}

void depthTask() {
  if (millis() - depthPrev >= 700) {
    depthPrev = millis();
    
    depthHeartbeat = millis();

    digitalWrite(depthLED, !digitalRead(depthLED));

    Serial.println("Depth Task OK");
  }
}

void watchdogTask() {
  
  digitalWrite(faultLED, LOW);

  if (millis() - batteryHeartbeat > 2000) {
    digitalWrite(faultLED, HIGH);
    Serial.println("BATTERY FAILURE");
  }

  if (millis() - commsHeartbeat > 2000) {
    digitalWrite(faultLED, HIGH);
    Serial.println("COMMS FAILURE");
  }

  if (millis() - depthHeartbeat > 2000) {
    digitalWrite(faultLED, HIGH);
    Serial.println("DEPTH FAILURE");
  }
}

void loop() {
  batteryTask();
  commsTask();
  depthTask();
  watchdogTask();
}