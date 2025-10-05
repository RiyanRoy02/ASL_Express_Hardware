#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ----------- LCD Setup -----------
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16x2 LCD

// ----------- Pin Definitions -----------
const int trigPin = 18;
const int echoPin = 5;
const int greenLED = 15;
const int yellowLED = 2;
const int buzzer = 4;

// ----------- Variables -----------
long duration;
int distance;

void setup() {
  Serial.begin(115200);

  // Ultrasonic
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // LEDs & buzzer
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  // pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.print("System Ready");

  // Initial LED state
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(buzzer, LOW);
}

bool sequenceRunning = false;

void loop() {

  lcd.clear();
  lcd.print("Welcome...");
  Serial.println("Welcome...");

  // ---------- Logic ----------
 distance = readUltrasonic();
  
  if (distance > 0 && distance < 20 && !sequenceRunning) {
    sequenceRunning = true;
    objectDetected();
    sequenceRunning = false; // allow next detection
  } 
  
}

int readUltrasonic() {
  long duration;
  int distance;

  // Trigger the sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo
  duration = pulseIn(echoPin, HIGH);

  // Convert to distance in cm
  distance = duration * 0.034 / 2;
  return distance;
}


// ---------- Functions ----------
void objectDetected() {
  // ---------- Stage 0: Car Arrived ----------
  lcd.clear();
  lcd.print("Welcome...");
  Serial.println("Welcome...");
  delay(2000);  // give system time to load

  // ---------- Stage 1: Ready to Order ----------
  digitalWrite(greenLED, HIGH);
  digitalWrite(buzzer, HIGH);
  lcd.clear();
  lcd.print("Start Ordering...");
  Serial.println("Start Ordering...");

  // Trigger backend (here we simulate it)
  // In real system: send a serial/Wi-Fi message to laptop to start ASL recognition
  Serial.println("TRIGGER_BACKEND");    // debug USB
  delay(500);                            // small pause
  digitalWrite(buzzer, LOW);             // turn buzzer off


  // ---------- Stage 2: ASL Detection ----------
  // lcd.clear();
  // lcd.print("Waiting Order...");

  String detectedASL = "";

  while (detectedASL == "") {
     digitalWrite(greenLED, HIGH);
     digitalWrite(yellowLED, LOW);
    lcd.clear();
    lcd.print("Waiting Order...");

    if (Serial.available()) {
      String input = Serial.readStringUntil('\n');
      input.trim();

      String item = "";
      String message = "";

      // if (input == "1") detectedASL = "Burger";
      // else if (input == "2") detectedASL = "Pizza";
      // else if (input == "3") detectedASL = "Hotdog";
      // else detectedASL = "Unknown";
      if (input.startsWith("A")) item = "Burger";
      else if (input.startsWith("B")) item = "Fries";
      else if (input.startsWith("C")) item = "Drink";
      else if (input.startsWith("D")) item = "Done";
      else item = "Unknown";

      if (item == "Done") {
      digitalWrite(greenLED, LOW);
      digitalWrite(yellowLED, HIGH);
      lcd.clear();
      lcd.print("Processing...");
      Serial.println("Processing Order...");
      delay(2000);
      lcd.clear();
      lcd.print("Order Confirmed!");
      Serial.println("Order Confirmed!");
      digitalWrite(greenLED, HIGH);
      digitalWrite(yellowLED, LOW);

      digitalWrite(buzzer, HIGH);
      delay(200);
      digitalWrite(buzzer, LOW);
      delay(100);
      digitalWrite(buzzer, HIGH);
      delay(200);
      digitalWrite(buzzer, LOW);
      delay(100);
      digitalWrite(buzzer, HIGH);
      delay(400);
      digitalWrite(buzzer, LOW);
      break;  // Exit loop once done
    }

    // Get quantity (if any)
    String qty = "";
    if (input.length() > 1) qty = input.substring(1);
    else qty = "1";

    // Display on LCD
    message = item + " x" + qty;
    lcd.clear();
    lcd.print("Order: " + item);
    lcd.setCursor(0, 1);
    lcd.print("Qty: " + qty);

    Serial.println("Received Order: " + message);

    // Short feedback
    digitalWrite(greenLED, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(500);
    digitalWrite(greenLED, LOW);
    digitalWrite(buzzer, LOW);


    // ---------- Stage 3: Processing / Adding to Cart ----------
    delay(3000);
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    lcd.clear();
    lcd.print("Adding to Cart...");
    Serial.println("Adding to Cart...");
    delay(2000); // simulate processing time
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    
    }
  }
}





