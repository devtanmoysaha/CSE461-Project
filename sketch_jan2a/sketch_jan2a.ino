#include <WiFi.h>
#include <HTTPClient.h>

// ESP32 SoftAP credentials
const char* ssid     = "ESP32";
const char* password = "123456789";

// PC (classifier host) reachable when connected to the ESP32 AP
const char* classifierHost = "192.168.4.2";  // PC IP from ipconfig
const uint16_t classifierPort = 8000;          // Adjust if you choose another port
const char* classifierPath = "/classify";     // Endpoint that returns 0 or 1

// Ultrasonic Sensor (pins on ESP32)
const int trigPin = 5;
const int echoPin = 18;

// IR Motion Sensor
const int irPin = 19;

// Distance thresholds (in cm) - object must be within this range to trigger classification
const float MIN_DISTANCE = 5.0;
const float MAX_DISTANCE = 50.0;

// LED pins
const int LED_BIO = 23;       // D4 for biodegradable
const int LED_NON_BIO = 32;   // D2 for non-biodegradable

// Expected response values (adjust if your server uses the opposite mapping)
const int BIO_RESPONSE_VALUE = 1;      // 1 => biodegradable
const int NON_BIO_RESPONSE_VALUE = 0;  // 0 => non-biodegradable

// Poll interval for asking the PC to classify
const unsigned long POLL_INTERVAL_MS = 8000;

unsigned long lastPoll = 0;
unsigned long lastClassificationTime = 0;

// Sensor helper: measure distance from ultrasonic sensor
float getUltrasonicDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Measure echo with 30ms timeout
  long duration = pulseIn(echoPin, HIGH, 30000);
  
  // Distance = (duration * speed_of_sound) / 2
  // Speed of sound = 0.0343 cm/microsecond
  float distanceCm = (duration * 0.0343) / 2;
  return distanceCm;
}

// Check IR motion sensor and verify object is in detection range
bool checkMotionAndDistance(float &distanceOut) {
  int irState = digitalRead(irPin);
  
  if (irState == LOW) {  // LOW = motion detected
    float distance = getUltrasonicDistance();
    distanceOut = distance;
    
    Serial.print("Motion detected! Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
    
    // Verify object is within acceptable range for waste classification
    if (distance >= MIN_DISTANCE && distance <= MAX_DISTANCE) {
      Serial.println("Distance within range - will trigger classification");
      return true;
    } else {
      Serial.print("Distance out of range [");
      Serial.print(MIN_DISTANCE);
      Serial.print("-");
      Serial.print(MAX_DISTANCE);
      Serial.println(" cm]");
      return false;
    }
  }
  
  return false;
}

void blinkLed(int pin, int times = 3, int onMs = 300, int offMs = 300) {
  for (int i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(onMs);
    digitalWrite(pin, LOW);
    delay(offMs);
  }
}

void blinkError() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_BIO, HIGH);
    digitalWrite(LED_NON_BIO, HIGH);
    delay(150);
    digitalWrite(LED_BIO, LOW);
    digitalWrite(LED_NON_BIO, LOW);
    delay(150);
  }
}

bool fetchClassification(int &valueOut) {
  WiFiClient client;
  HTTPClient http;

  // Allow slower responses while the Python model loads/runs
  http.setTimeout(20000);
  http.setReuse(false);

  String url = String("http://") + classifierHost + ":" + classifierPort + classifierPath;
  if (!http.begin(client, url)) {
    Serial.println("HTTP begin failed");
    return false;
  }

  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    Serial.print("HTTP GET failed, code: ");
    Serial.println(code);
    http.end();
    return false;
  }

  String payload = http.getString();
  http.end();
  payload.trim();

  Serial.print("Classifier response: ");
  Serial.println(payload);

  if (payload == String(BIO_RESPONSE_VALUE)) {
    valueOut = BIO_RESPONSE_VALUE;
    return true;
  }

  if (payload == String(NON_BIO_RESPONSE_VALUE)) {
    valueOut = NON_BIO_RESPONSE_VALUE;
    return true;
  }

  Serial.println("Unexpected payload, expected 0/1");
  return false;
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_BIO, OUTPUT);
  pinMode(LED_NON_BIO, OUTPUT);
  digitalWrite(LED_BIO, LOW);
  digitalWrite(LED_NON_BIO, LOW);

  // Setup ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Setup IR motion sensor pin
  pinMode(irPin, INPUT);

  Serial.println("Setting AP (Access Point)...");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  Serial.println("Waiting for motion detection...");
}

void loop() {
  // Step 1: Check IR motion sensor and measure distance
  float measuredDistance = 0;
  bool conditionsMet = checkMotionAndDistance(measuredDistance);
  
  // Step 2: Only classify if motion detected AND distance is in range AND debounce time passed
  unsigned long now = millis();
  if (!conditionsMet || (now - lastClassificationTime < POLL_INTERVAL_MS)) {
    delay(100);  // Lightweight idle while waiting
    return;
  }
  
  // Step 3: Conditions met - trigger classification
  lastClassificationTime = now;
  lastPoll = now;  // Also update poll timer to avoid immediate re-poll
  
  Serial.println("=== Triggering classification ===");
  
  int classification = -1;
  bool ok = fetchClassification(classification);

  if (!ok) {
    Serial.println("Classification fetch failed!");
    blinkError();
    return;
  }

  // Step 4: Process classification result and blink appropriate LED
  if (classification == NON_BIO_RESPONSE_VALUE) {
    Serial.println("Non-biodegradable detected -> blink D2 (GPIO32)");
    blinkLed(LED_NON_BIO);
  } else if (classification == BIO_RESPONSE_VALUE) {
    Serial.println("Biodegradable detected -> blink D4 (GPIO23)");
    blinkLed(LED_BIO);
  }
  
  Serial.println("=== Classification cycle complete ===");
}
