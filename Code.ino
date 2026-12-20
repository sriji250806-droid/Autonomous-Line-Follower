
#define CS_PIN   10
#define CLK_PIN  13
#define ADDR_PIN 12
#define DOUT_PIN 11

#define NUM_SENSORS 5

const int LINE_ON = 250;
const int MIN_SPREAD = 60;
const unsigned long PERIOD = 50;

// Read one sensor using bit-banged serial communication
int transfer(int addr) {
  int value = 0;

  digitalWrite(CS_PIN, LOW);

  for (int i = 0; i < 10; i++) {

    if (i < 4) {
      digitalWrite(ADDR_PIN, (addr >> (3 - i)) & 1);
    }

    value = (value << 1) | digitalRead(DOUT_PIN);

    digitalWrite(CLK_PIN, HIGH);
    delayMicroseconds(2);

    digitalWrite(CLK_PIN, LOW);
    delayMicroseconds(2);
  }

  digitalWrite(CS_PIN, HIGH);
  delayMicroseconds(25);

  return value;
}

// Read all five sensors
void readSensors(int v[]) {

  transfer(0);

  for (int i = 0; i < 4; i++) {
    v[i] = transfer(i + 1);
  }

  v[4] = transfer(0);
}

// Find the line position
int findPair(int v[]) {

  int lo = v[0];
  int hi = v[0];

  for (int i = 0; i < NUM_SENSORS; i++) {

    if (v[i] < lo) lo = v[i];
    if (v[i] > hi) hi = v[i];
  }

  if (hi - lo < MIN_SPREAD) {
    return 0;
  }

  long sum = 0;
  long weighted = 0;

  for (int i = 0; i < NUM_SENSORS; i++) {

    long x = v[i] - lo;

    if (x < LINE_ON) {
      x = 0;
    }

    sum += x;
    weighted += x * i * 100;
  }

  // Prevent division by zero
  if (sum == 0) {
    return 0;
  }

  int pos = weighted / sum;
  int idx = pos / 100;

  if (idx > NUM_SENSORS - 2) {
    idx = NUM_SENSORS - 2;
  }

  return idx + 1;
}

unsigned long nextPrint = 0;

void setup() {

  pinMode(CS_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  pinMode(ADDR_PIN, OUTPUT);
  pinMode(DOUT_PIN, INPUT);

  digitalWrite(CS_PIN, HIGH);
  digitalWrite(CLK_PIN, LOW);

  Serial.begin(115200);
}

void loop() {

  if (millis() >= nextPrint) {

    nextPrint += PERIOD;

    int v[NUM_SENSORS];

    readSensors(v);

    int p = findPair(v);

    Serial.print(millis());
    Serial.print(" ");

    if (p == 0) {
      Serial.println(0);
    } else {
      Serial.print(p);
      Serial.print(" ");
      Serial.println(p + 1);
    }
  }
}
