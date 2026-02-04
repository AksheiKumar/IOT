#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

const char* ssid = "Redmi Note 9S";
const char* password = "0987654321";

// Motor Pins
#define M1_IN1 26
#define M1_IN2 27
#define M2_IN1 14
#define M2_IN2 12
#define M3_IN1 33
#define M3_IN2 32
#define M4_IN1 25
#define M4_IN2 13

AsyncWebServer server(80);

void moveForward() {
  Serial.println("Command: moveForward");
  digitalWrite(M1_IN1, HIGH); digitalWrite(M1_IN2, LOW);
  digitalWrite(M2_IN1, HIGH); digitalWrite(M2_IN2, LOW);
  digitalWrite(M3_IN1, HIGH); digitalWrite(M3_IN2, LOW);
  digitalWrite(M4_IN1, HIGH); digitalWrite(M4_IN2, LOW);
}

void moveBackward() {
  Serial.println("Command: moveBackward");
  digitalWrite(M1_IN1, LOW); digitalWrite(M1_IN2, HIGH);
  digitalWrite(M2_IN1, LOW); digitalWrite(M2_IN2, HIGH);
  digitalWrite(M3_IN1, LOW); digitalWrite(M3_IN2, HIGH);
  digitalWrite(M4_IN1, LOW); digitalWrite(M4_IN2, HIGH);
}

void moveLeft() {
  Serial.println("Command: moveLeft");
  digitalWrite(M1_IN1, LOW); digitalWrite(M1_IN2, HIGH);
  digitalWrite(M2_IN1, HIGH); digitalWrite(M2_IN2, LOW);
  digitalWrite(M3_IN1, LOW); digitalWrite(M3_IN2, HIGH);
  digitalWrite(M4_IN1, HIGH); digitalWrite(M4_IN2, LOW);
}

void moveRight() {
  Serial.println("Command: moveRight");
  digitalWrite(M1_IN1, HIGH); digitalWrite(M1_IN2, LOW);
  digitalWrite(M2_IN1, LOW); digitalWrite(M2_IN2, HIGH);
  digitalWrite(M3_IN1, HIGH); digitalWrite(M3_IN2, LOW);
  digitalWrite(M4_IN1, LOW); digitalWrite(M4_IN2, HIGH);
}


void moveForwardLeft() {
  Serial.println("Command: moveForwardLeft");
  digitalWrite(M1_IN1, LOW); digitalWrite(M1_IN2, LOW);  // stop
  digitalWrite(M2_IN1, HIGH);  digitalWrite(M2_IN2, LOW);  // forward
  digitalWrite(M3_IN1, LOW);  digitalWrite(M3_IN2, LOW);  // stop
  digitalWrite(M4_IN1, HIGH); digitalWrite(M4_IN2, LOW);  // forward
}

void moveForwardRight() {
   Serial.println("Command: moveForwardRight");
  digitalWrite(M1_IN1, HIGH);  digitalWrite(M1_IN2, LOW);  // forward
  digitalWrite(M2_IN1, LOW); digitalWrite(M2_IN2, LOW);  // stop
  digitalWrite(M3_IN1, HIGH); digitalWrite(M3_IN2, LOW);  // forward
  digitalWrite(M4_IN1, LOW);  digitalWrite(M4_IN2, LOW); //stop
}

void moveBackwardLeft() {
  Serial.println("Command: moveBackwardLeft");
  digitalWrite(M1_IN1, LOW);  digitalWrite(M1_IN2, HIGH); // backward
  digitalWrite(M2_IN1, LOW);  digitalWrite(M2_IN2, LOW);  // stop
  digitalWrite(M3_IN1, LOW);  digitalWrite(M3_IN2, HIGH);  // stop
  digitalWrite(M4_IN1, LOW);  digitalWrite(M4_IN2, LOW); // backward
}

void moveBackwardRight() {
  Serial.println("Command: moveBackwardRight");
  digitalWrite(M1_IN1, LOW);  digitalWrite(M1_IN2, LOW);  // stop
  digitalWrite(M2_IN1, LOW);  digitalWrite(M2_IN2, HIGH); // backward
  digitalWrite(M3_IN1, LOW);  digitalWrite(M3_IN2, LOW); // backward
  digitalWrite(M4_IN1, LOW);  digitalWrite(M4_IN2, HIGH);  // stop
}


void rotateLeft() {
  Serial.println("Command: rotateLeft");
  digitalWrite(M1_IN1, LOW);  digitalWrite(M1_IN2, HIGH); // backward
  digitalWrite(M2_IN1, HIGH); digitalWrite(M2_IN2, LOW);  // forward
  digitalWrite(M3_IN1, HIGH);  digitalWrite(M3_IN2, LOW); // forward
  digitalWrite(M4_IN1, LOW); digitalWrite(M4_IN2, HIGH);  // backward
}

void rotateRight() {
  Serial.println("Command: rotateRight");
  digitalWrite(M1_IN1, HIGH); digitalWrite(M1_IN2, LOW);  // forward
  digitalWrite(M2_IN1, LOW);  digitalWrite(M2_IN2, HIGH); // backward
  digitalWrite(M3_IN1, LOW); digitalWrite(M3_IN2, HIGH);  // BACKWARD
  digitalWrite(M4_IN1, HIGH);  digitalWrite(M4_IN2, LOW); // FORWARD
}

void stopAll() {
  Serial.println("Command: stopAll");
  digitalWrite(M1_IN1, LOW); digitalWrite(M1_IN2, LOW);
  digitalWrite(M2_IN1, LOW); digitalWrite(M2_IN2, LOW);
  digitalWrite(M3_IN1, LOW); digitalWrite(M3_IN2, LOW);
  digitalWrite(M4_IN1, LOW); digitalWrite(M4_IN2, LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(M1_IN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN1, OUTPUT); pinMode(M2_IN2, OUTPUT);
  pinMode(M3_IN1, OUTPUT); pinMode(M3_IN2, OUTPUT);
  pinMode(M4_IN1, OUTPUT); pinMode(M4_IN2, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  Serial.println(WiFi.localIP());

  server.on("/robot/move/forward", HTTP_GET, [](AsyncWebServerRequest *request){
    moveForward(); request->send(200, "text/plain", "Forward");
  });

  server.on("/robot/move/backward", HTTP_GET, [](AsyncWebServerRequest *request){
    moveBackward(); request->send(200, "text/plain", "Backward");
  });

  server.on("/robot/move/left", HTTP_GET, [](AsyncWebServerRequest *request){
    moveLeft(); request->send(200, "text/plain", "Left");
  });

  server.on("/robot/move/right", HTTP_GET, [](AsyncWebServerRequest *request){
    moveRight(); request->send(200, "text/plain", "Right");
  });


  server.on("/robot/move/forward-left", HTTP_GET, [](AsyncWebServerRequest *request){
    moveForwardLeft(); request->send(200, "text/plain", "Forward Left");
  });

  server.on("/robot/move/forward-right", HTTP_GET, [](AsyncWebServerRequest *request){
    moveForwardRight(); request->send(200, "text/plain", "Forward Right");
  });

  server.on("/robot/move/backward-left", HTTP_GET, [](AsyncWebServerRequest *request){
    moveBackwardLeft(); request->send(200, "text/plain", "Backward Left");
  });

  server.on("/robot/move/backward-right", HTTP_GET, [](AsyncWebServerRequest *request){
    moveBackwardRight(); request->send(200, "text/plain", "Backward Right");
  });


  server.on("/robot/rotate/left", HTTP_GET, [](AsyncWebServerRequest *request){
    rotateLeft(); request->send(200, "text/plain", "Rotate Left");
  });

  server.on("/robot/rotate/right", HTTP_GET, [](AsyncWebServerRequest *request){
    rotateRight(); request->send(200, "text/plain", "Rotate Right");
  });

  server.on("/robot/stop", HTTP_GET, [](AsyncWebServerRequest *request){
    stopAll(); request->send(200, "text/plain", "Stop");
  });

  server.begin();
}

void loop() {
  // Nothing here
}