// Traffic Light
int merah = 8;
int kuning = 10;
int hijau = 11;

// Pedestrian Light
int pedmerah1 = 12;
int pedhijau1 = 13;
int pedmerah2 = 6;
int pedhijau2 = 7;

// Button
int button1 = 3;
int button2 = 2;

// State
volatile bool requestCross = false;
volatile bool isCrossing = false;

void setup()
{
  pinMode(merah, OUTPUT);
  pinMode(kuning, OUTPUT);
  pinMode(hijau, OUTPUT);

  pinMode(pedmerah1, OUTPUT);
  pinMode(pedhijau1, OUTPUT);
  pinMode(pedmerah2, OUTPUT);
  pinMode(pedhijau2, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  kondisiAwal();

  attachInterrupt(digitalPinToInterrupt(button1), buttonInterrupt, FALLING);
  attachInterrupt(digitalPinToInterrupt(button2), buttonInterrupt, FALLING);
}

// INTERRUPT (aman, tidak spam)
void buttonInterrupt() {
  if (!isCrossing) {
    requestCross = true;
  }
}

// Kondisi default
void kondisiAwal() {
  digitalWrite(hijau, HIGH);
  digitalWrite(kuning, LOW);
  digitalWrite(merah, LOW);

  digitalWrite(pedmerah1, HIGH);
  digitalWrite(pedmerah2, HIGH);
  digitalWrite(pedhijau1, LOW);
  digitalWrite(pedhijau2, LOW);
}

// Kedip kuning 3x
void kuningKedip() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(kuning, HIGH);
    delay(500);
    digitalWrite(kuning, LOW);
    delay(500);
  }
}

// Proses penyebrangan
void pedestrianCross() {
  isCrossing = true; // 🔒 kunci tombol

  // 1. Kendaraan MERAH
  digitalWrite(hijau, LOW);
  digitalWrite(kuning, LOW);
  digitalWrite(merah, HIGH);

  // 2. Pedestrian HIJAU
  digitalWrite(pedmerah1, LOW);
  digitalWrite(pedmerah2, LOW);
  digitalWrite(pedhijau1, HIGH);
  digitalWrite(pedhijau2, HIGH);

  delay(5000); // waktu nyebrang

  // 3. Pedestrian kembali MERAH
  digitalWrite(pedhijau1, LOW);
  digitalWrite(pedhijau2, LOW);
  digitalWrite(pedmerah1, HIGH);
  digitalWrite(pedmerah2, HIGH);

  // 4. Kendaraan kuning berkedip 3x
  digitalWrite(merah, LOW);
  kuningKedip();

  // 5. Kembali ke kondisi awal
  kondisiAwal();

  isCrossing = false; // 🔓 buka tombol lagi
}

void loop()
{
  if (requestCross) {
    requestCross = false;
    pedestrianCross();
  }
}