#include <Servo.h>

Servo s;
Servo s2;
int pin_forward_motor = 5;
int pin_backward_motor = 11;
int pin_servo = 9;
int pin_button = A1;
int pin_sensor = A2;
int red_led = 2;
int blue_led = 3;
int pin_pot = A5;
int reload_delay = 150;
bool run;
bool check = false;
void setup() {
  // put your setup code here, to run once:
  pinMode(pin_forward_motor, OUTPUT);
    pinMode(pin_backward_motor, OUTPUT);
    pinMode(pin_button, INPUT_PULLUP);
    pinMode(pin_pot, INPUT);
    pinMode(red_led, OUTPUT);
    pinMode(blue_led, OUTPUT);
    s.attach(pin_servo);
    s2.attach(pin_forward_motor);

  run = false;
  Serial.begin(9600);
}

void loop() {
  printInfo();
  // put your main code here, to run repeatedly:
    //reload and shoot when button is pressed
  if(buttonCheck()) {
      reload(pin_servo, s);
    //check if photoresistor is covered for half a second
    
  }
  if(analogRead(pin_sensor) < 20 ) {
        //shoot ball
        shootServo(pin_forward_motor, s2);
        
  }
    
  
}

void printInfo() {
  Serial.print("Sensor: ");
  Serial.print(analogRead(pin_sensor), HEX);
  Serial.print(" Button: ");
  Serial.print(digitalRead(pin_button), HEX);
  Serial.print(" Run: ");
  Serial.println(run, HEX);
}

bool buttonCheck() {
  //use button press to start and stop fire
  return digitalRead(pin_button);
}

void shoot(int pin1, int pin2) {
  //move arm forward then back with dc motor
  digitalWrite(pin1, HIGH);
  delay(500);
  digitalWrite(pin1, LOW);
  delay(500);
  digitalWrite(pin2, HIGH);
  delay(500);
  digitalWrite(pin2, LOW);
}

void shootServo(int pin, Servo &s) {
  //set led high and move arm back and forth with servo motor
  digitalWrite(red_led, HIGH);
  Serial.println("SHOOT");
  delay(1000);
  s.write(180 - analogRead(pin_pot) / 3);
  delay(500);
  s.write(180);
  digitalWrite(red_led, LOW);
  delay(1000);
}

void reload(int pin, Servo &s) {
  //move servo forward and back to control reload arm
  //also move
  Serial.println("RELOAD");
  digitalWrite(blue_led, HIGH);
  s.write(0);
  delay(reload_delay);
  s.write(60);
  delay(reload_delay);
  digitalWrite(blue_led, LOW);
}
