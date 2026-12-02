
const int IR1 = 2;
const int IR2 = 3;

int Slot = 4;

bool entryAccepted = false;
bool exitDetected = false;

int lastIR1State = HIGH;
int lastIR2State = HIGH;

unsigned long lastIR1Time = 0;
unsigned long lastIR2Time = 0;

const unsigned long debounceDelay = 50;

void setup() {
    Serial.begin(9600);

    pinMode(IR1, INPUT);
    pinMode(IR2, INPUT);

    Serial.println("Vehicle Detection System");
    Serial.print("Available Slots: ");
    Serial.println(Slot);

    initializeDisplayAndGate();
}

void loop() {
    int currentIR1 = digitalRead(IR1);
    int currentIR2 = digitalRead(IR2);

    unsigned long currentTime = millis();

    // Vehicle entering
    if (currentIR1 != lastIR1State) {
        lastIR1Time = currentTime;
        lastIR1State = currentIR1;
    }

    if (currentIR1 == LOW &&
        currentTime - lastIR1Time >= debounceDelay) {

        if (Slot > 0) {
            Slot--;
            entryAccepted = true;

            Serial.println("Vehicle Entered");
            Serial.print("Available Slots: ");
            Serial.println(Slot);
        } else {
            Serial.println("Parking Full");
        }

        while (digitalRead(IR1) == LOW) {
            // Wait until the vehicle leaves the sensor
        }

        lastIR1State = HIGH;
        lastIR1Time = millis();
    }

    // Vehicle exiting
    if (currentIR2 != lastIR2State) {
        lastIR2Time = currentTime;
        lastIR2State = currentIR2;
    }

    if (currentIR2 == LOW &&
        currentTime - lastIR2Time >= debounceDelay) {

        if (Slot < 4) {
            Slot++;
            exitDetected = true;

            Serial.println("Vehicle Exited");
            Serial.print("Available Slots: ");
            Serial.println(Slot);
        }

        while (digitalRead(IR2) == LOW) {
            // Wait until the vehicle leaves the sensor
        }

        lastIR2State = HIGH;
        lastIR2Time = millis();
    }
    controlParkingSystem();
}

