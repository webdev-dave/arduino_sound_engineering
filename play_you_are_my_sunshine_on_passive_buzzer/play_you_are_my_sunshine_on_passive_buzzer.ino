
int passiveBuzzPin = 9;

// Enum for chromatic scale starting at A
enum Note {
  A = 0,  // A (440 Hz)
  AS,     // A# / Bb
  B,      // B
  C,      // C
  CS,     // C# / Db
  D,      // D
  DS,     // D# / Eb
  E,      // E
  F,      // F
  FS,     // F# / Gb
  G,      // G
  GS,     // G# / Ab
  REST
};

struct MusicNote {
  Note note;
  float duration;
  float octave;
};


String noteToString(Note note) {
  switch (note) {
    case A: return "A";
    case AS: return "A#";
    case B: return "B";
    case C: return "C";
    case CS: return "C#";
    case D: return "D";
    case DS: return "D#";
    case E: return "E";
    case F: return "F";
    case FS: return "F#";
    case G: return "G";
    case GS: return "G#";
    case REST: return "REST";
    default: return "UNKNOWN";
  }
}

// 12-note chromatic scale starting at A = 440 Hz
int notes[] = {
  440,  // A
  466,  // A# / Bb
  494,  // B
  523,  // C
  554,  // C# / Db
  587,  // D
  622,  // D# / Eb
  659,  // E
  698,  // F
  740,  // F# / Gb
  784,  // G
  831,  // G# / Ab
  0     // REST
};

unsigned long calculateNoteLengthMs(int BPM, float noteLengthInBeatUnits = 1) {
  if (BPM == 0) {
    return 0;
  }

  unsigned long singleBeatInMs = (60UL * 1000UL) / BPM;
  return singleBeatInMs * noteLengthInBeatUnits;
}

void playNote(Note note, unsigned long sustainInMs, float octive = 1) {
  int frequency = notes[note];

  // Log everything in one line
  Serial.print("Playing: ");
  Serial.print(noteToString(note));
  Serial.print(" | Freq: ");
  Serial.print(frequency * octive);
  Serial.print(" Hz | Octave: ");
  Serial.print(octive);
  Serial.print(" | Duration: ");
  Serial.print(sustainInMs);
  Serial.println(" ms");

  if (frequency == 0) {
    delay(sustainInMs);
    return;
  }

  // Calculate half-period in microseconds
  int halfPeriodMicros = 1000000 / (frequency * octive) / 2;
  unsigned long notesStartTime = millis();

  // Keep toggling the pin until sustain duration/length is reached
  while (millis() - notesStartTime < sustainInMs) {
    digitalWrite(passiveBuzzPin, HIGH);
    delayMicroseconds(halfPeriodMicros);
    digitalWrite(passiveBuzzPin, LOW);
    delayMicroseconds(halfPeriodMicros);
  }
}


// Simplified playSong function
void playSong(MusicNote song[], int songLength, int BPM) {
  for (int i = 0; i < songLength; i++) {
    unsigned long noteDuration = calculateNoteLengthMs(BPM, song[i].duration);
    playNote(song[i].note, noteDuration, song[i].octave);

    // Small pause between notes
    delay(noteDuration * 0.1);
  }
}
int BPM;

void setup() {
  Serial.begin(9600);
  pinMode(passiveBuzzPin, OUTPUT);
  BPM = 120;
}
void loop() {
  // "You Are My Sunshine" - more accurate melody

  MusicNote sunshine[] = {
    // // "You are my sunshine"
    { C, 0.5, 1 },
    { C, 0.5, 1 },
    { D, 0.5, 1 },
    { E, 1, 1 },
    { E, 1, 1 },
    { REST, 0.5, 1 },
    // "my only sunshine"
    { E, 0.5, 1 },
    { D, 0.5, 1 },
    { E, 0.5, 1 },
    { C, 1, 1 },
    { C, 1, 1 },
    { REST, 0.5, 1 },
    // "You make me happy"
    { C, 0.5, 1 },
    { D, 0.5, 1 },
    { E, 0.5, 1 },
    { F, 1, 1 },
    { A, 1, 2 },
    { REST, 0.5, 1 },
    // "when skies are gray"
    { A, 0.5, 2 },
    { G, 0.5, 1 },
    { F, 0.5, 1 },
    { E, 2, 1 },
    { REST, 0.5, 1 },
    // "You'll never know, dear"
    { C, 0.5, 1 },
    { D, 0.5, 1 },
    { E, 0.5, 1 },
    { F, 1, 1 },
    { A, 1, 2 },
    { REST, 0.5, 1 },
    // "how much I love you"
    { A, 0.5, 2 },
    { G, 0.5, 1 },
    { F, 0.5, 1 },
    { E, 1, 1 },
    { D, 1, 1 },
    { C, 1, 1 },
    //"Please don't take"
    { C, 0.5, 1 },
    { D, 0.5, 1 },
    { E, 1, 1 },
    { REST, 0.5, 1 },
    //" my sunshine away"
    { F, 0.5, 1 },
    { D, 1, 1 },
    { E, 0.5, 1 },
    { D, 0.5, 1 },
    { C, 1.5, 1 },
  };

  int songLength = sizeof(sunshine) / sizeof(sunshine[0]);

  playSong(sunshine, songLength, BPM);




  delay(2000);
}
