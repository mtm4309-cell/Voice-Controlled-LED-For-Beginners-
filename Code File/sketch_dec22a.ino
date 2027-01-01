
const int soundPin = 2;
const int redLED = 8;

int soundCount = 0;
int previousState = HIGH;

bool ledState = false;

unsigned long startTime = 0;
unsigned long lastDetection = 0;

const unsigned long timeWindow = 2000;
const unsigned long cooldown = 250;

void setup() {
  Serial.begin(9600);

  pinMode(soundPin, INPUT);
  pinMode(redLED, OUTPUT);

  digitalWrite(redLED, LOW);

  startTime = millis();

  Serial.println("SOUND SENSOR SYSTEM STARTED");
  Serial.println("LED: OFF");
}

void loop() {

  int currentState = digitalRead(soundPin);

  // Detect new sound
  if (currentState == LOW &&
      previousState == HIGH &&
      millis() - lastDetection >= cooldown) {

    soundCount++;
    lastDetection = millis();

    Serial.print("Sound detected! Count: ");
    Serial.println(soundCount);
  }

  previousState = currentState;

  // Evaluate after 2 seconds
  if (millis() - startTime >= timeWindow) {

    Serial.print("Final sound count: ");
    Serial.println(soundCount);

    if (soundCount == 1) {
      ledState = true;
      Serial.println("ONE SOUND: LED ON");
    }

    else if (soundCount >= 2) {
      ledState = false;
      Serial.println("TWO OR MORE SOUNDS: LED OFF");
    }

    else {
      Serial.println("NO SOUND: LED STATE UNCHANGED");
    }

    digitalWrite(redLED, ledState ? HIGH : LOW);

    Serial.print("CURRENT LED STATE: ");
    Serial.println(ledState ? "ON" : "OFF");

    Serial.println("--------------------");

    // Reset counter, NOT LED state
    soundCount = 0;
    startTime = millis();
  }
}
