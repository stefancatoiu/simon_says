
const int LEFT_LED = 12;
const int RIGHT_LED = 10;

const int LEFT_BUTTON = 13;
const int RIGHT_BUTTON = 9;

const int BUZZER = 11;


const int LIGHT_DURATION = 250;
const int RESPONSE_TIMEOUT = 3000;
const int MAX_SEQUENCE = 100;

const int BUTTON_DEBOUNCE = 50;
const int BUTTON_DELAY = 250;



const int LEFT_FREQUENCY = 880;
const int RIGHT_FREQUENCY = 440;
const int ERROR_FREQUENCY = 200;




void setup() {

  pinMode(LEFT_LED, OUTPUT);
  pinMode(RIGHT_LED, OUTPUT);

  pinMode(LEFT_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON, INPUT_PULLUP);

  pinMode(BUZZER, OUTPUT);

  Serial.begin(9600);

  randomSeed(analogRead(A0));

  Serial.println("Game starting...");

  playIntroTune();

  delay(500);
}


void loop() {

  static byte sequence[MAX_SEQUENCE];
  static int level = 1;

  if (level > MAX_SEQUENCE) {

    Serial.println("Maximum level reached!");

    playEndTune();

    while (true) {
     
    }
  }

  sequence[level - 1] = random(0, 2);

  Serial.print("\nLevel ");
  Serial.println(level);

  Serial.print("LED sequence: ");

  for (int i = 0; i < level; i++) {

    if (sequence[i] == 0) {
      Serial.print("L");
    } else {
      Serial.print("R");
    }
  }

  Serial.println();

  delay(500);

  showSequence(sequence, level);

  bool correct = checkPlayerInput(sequence, level);

  if (correct) {

    Serial.println("Correct! Move to next level!");

    level++;

    delay(500);

  } else {

    Serial.println("Wrong or timeout! Game Over!");

    playErrorSound();

    playEndTune();

    level = 1;

    delay(1500);

    Serial.println("\nGame restarting...");

    playIntroTune();

    delay(500);
  }
}



void showSequence(const byte sequence[], int length) {

  for (int i = 0; i < length; i++) {

    if (sequence[i] == 0) {

      digitalWrite(LEFT_LED, HIGH);

      tone(BUZZER, LEFT_FREQUENCY);

    } else {

      digitalWrite(RIGHT_LED, HIGH);

      tone(BUZZER, RIGHT_FREQUENCY);
    }

    delay(LIGHT_DURATION);

    digitalWrite(LEFT_LED, LOW);
    digitalWrite(RIGHT_LED, LOW);

    noTone(BUZZER);

    delay(250);
  }
}


bool checkPlayerInput(const byte sequence[], int length) {

  Serial.print("You pressed: ");

  for (int i = 0; i < length; i++) {

    int pressedButton = waitForButton();


    if (pressedButton == -1) {

      Serial.println("\nTime ran out!");

      return false;
    }

    if (pressedButton == 0) {

      Serial.print("L");

    } else {

      Serial.print("R");
    }

    if (pressedButton != sequence[i]) {

      Serial.println("\nIncorrect button!");

      return false;
    }

  }

  Serial.println();

  return true;
}


int waitForButton() {

  unsigned long startTime = millis();

  while (millis() - startTime < RESPONSE_TIMEOUT) {

    if (digitalRead(LEFT_BUTTON) == LOW) {

      delay(BUTTON_DEBOUNCE);

      if (digitalRead(LEFT_BUTTON) == LOW) {

        tone(BUZZER, LEFT_FREQUENCY, 150);

        waitForRelease(LEFT_BUTTON);

        delay(BUTTON_DELAY);

        return 0;
      }
    }

    if (digitalRead(RIGHT_BUTTON) == LOW) {

      delay(BUTTON_DEBOUNCE);

      if (digitalRead(RIGHT_BUTTON) == LOW) {

        tone(BUZZER, RIGHT_FREQUENCY, 150);

        waitForRelease(RIGHT_BUTTON);

        delay(BUTTON_DELAY);

        return 1;
      }
    }
  }

  return -1;
}


void waitForRelease(int buttonPin) {

  while (digitalRead(buttonPin) == LOW) {

    delay(10);
  }

  delay(30);
}


void playErrorSound() {

  tone(BUZZER, ERROR_FREQUENCY, 500);

  delay(550);
}


void playIntroTune() {

  tone(BUZZER, 523, 150);
  delay(180);

  tone(BUZZER, 659, 150);
  delay(180);

  tone(BUZZER, 784, 250);
  delay(300);

  noTone(BUZZER);
}


void playEndTune() {

  tone(BUZZER, 784, 200);
  delay(250);

  tone(BUZZER, 659, 200);
  delay(250);

  tone(BUZZER, 523, 400);
  delay(450);

  noTone(BUZZER);
}