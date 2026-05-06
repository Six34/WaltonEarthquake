#define Motor1Pin 2
#define Motor2Pin 3
#define Motor1PWM 9
#define Motor2PWM 10
#define SliderPin A0
#define startPin 12
#define stopPin 13

int refVoltage = 5;
int minPower = 50;

long startTime = 0;

bool run = false;

int sliderValue();

void motor1(int power);
void motor2(int power);

void setup() {
  // put your setup code here, to run once:
  	Serial.begin(9600);

    pinMode(Motor1Pin, OUTPUT);
    pinMode(Motor2Pin, OUTPUT);
    pinMode(Motor1PWM, OUTPUT);
    pinMode(Motor1PWM, OUTPUT);
    pinMode(SliderPin, INPUT);
    pinMode(startPin, INPUT_PULLUP);
    pinMode(stopPin, INPUT_PULLUP);

    startTime = millis();
}

void loop() {
  // put your main code here, to run repeatedly:
  while (run == false) {
    int sensorVal = digitalRead(startPin);

    Serial.println(sensorVal);
    if (sensorVal == LOW) {
      run = true;
    }
  }
  int power = sliderValue();

  digitalWrite(Motor1Pin, HIGH);
  digitalWrite(Motor2Pin, HIGH);

  motor1(power);
  motor2(power);

  if (digitalRead(stopPin) == LOW) {
    run = false;
  }
}

int sliderValue() {
  int readOut = analogRead(SliderPin);
  Serial.print(F("sliderValue: "));
  Serial.println(readOut);
  return (readOut/4) * 1.004;
}

void motor1(int power) {
  power = constrain(power, minPower, 254);
  Serial.print(F("Motor 1 Value: "));
  Serial.println(power);
  analogWrite(Motor1PWM, power);
}

void motor2(int power) {
  power = constrain(power, minPower, 254);
  Serial.print(F("Motor 2 Value: "));
  Serial.println(power);
  analogWrite(Motor2PWM, power);
}
