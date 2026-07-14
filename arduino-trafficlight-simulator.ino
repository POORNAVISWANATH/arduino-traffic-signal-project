int red_pin=6, green_pin=7, yellow_pin=8, button_pin=13;
enum lightState {RED, GREEN, YELLOW, OFF};
lightState currState = RED;
long lastChangeTime = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(red_pin,OUTPUT);
  pinMode(green_pin,OUTPUT);
  pinMode(yellow_pin,OUTPUT);
  pinMode(button_pin,INPUT_PULLUP);
  digitalWrite(red_pin,HIGH);
  digitalWrite(green_pin,LOW);
  digitalWrite(yellow_pin,LOW);
  lastChangeTime = millis();

}

void loop() {
  // put your main code here, to run repeatedly:
  long elapsed = millis() - lastChangeTime; //current State duration

  switch(currState){
    case RED:
      if(elapsed>=4000){
        digitalWrite(red_pin,LOW);
        digitalWrite(green_pin,HIGH);
        currState = GREEN;
        lastChangeTime = millis();
      }
    break;
    case GREEN:
      if(digitalRead(button_pin)==0){
        digitalWrite(green_pin,LOW);
        digitalWrite(yellow_pin,HIGH);
        currState = YELLOW;
        lastChangeTime = millis();
      }
      if(elapsed>=3000){
        digitalWrite(green_pin,LOW);
        digitalWrite(yellow_pin,HIGH);
        currState = YELLOW;
        lastChangeTime = millis();
      }
    break;
    case YELLOW:
      if(elapsed>=1000){
        digitalWrite(yellow_pin,LOW);
        currState = OFF;
        lastChangeTime = millis();
      }
    break;

    //adding fouth state all resister is OFF.
    case OFF:
      if(elapsed>=200){
        digitalWrite(red_pin,HIGH);
        currState = RED;
        lastChangeTime = millis();
      }
  }

}
