#include <math.h>

// SWYNEX SENSOR MONITORING SYSTEM

// Sensor pin configuration
const int TEMP_PIN = A0;
const int VOLT_PIN = A1;
const int CURR_PIN = A2;

// Threshold values
const float TEMP_LIMIT = 56.0;
const float VOLT_LIMIT = 4.0;
const float CURR_LIMIT = 5.0;

// NTC sensor parameters
const float SERIES_RESISTOR = 10000.0;
const float NOMINAL_RESISTANCE = 10000.0;
const float NOMINAL_TEMP = 25.0;
const float BETA = 3950.0;

// Mock dataset
struct Sample {
  const char* id;
  const char* timestamp;
  const char* sensor;
  float value;
  float threshold;
  const char* status;
};

Sample data[] = {
  {"SAMPLE-0001","08:00","voltage",42,60,"open"},
  {"SAMPLE-0002","09:00","current",14,57,"open"},
  {"SAMPLE-0003","10:00","temperature",71,56,"pending"},
  {"SAMPLE-0004","11:00","voltage",87,48,"pending"},
  {"SAMPLE-0005","12:00","temperature",17,48,"closed"},
  {"SAMPLE-0006","13:00","temperature",25,57,"closed"},
  {"SAMPLE-0007","14:00","temperature",82,59,"pending"},
  {"SAMPLE-0008","15:00","current",59,42,"pending"},
  {"SAMPLE-0009","16:00","voltage",73,50,"closed"},
  {"SAMPLE-0010","17:00","current",22,40,"closed"},
  {"SAMPLE-0011","18:00","voltage",36,51,"open"},
  {"SAMPLE-0012","19:00","voltage",74,57,"open"},
  {"SAMPLE-0013","20:00","current",9,57,"open"},
  {"SAMPLE-0014","21:00","voltage",56,51,"pending"},
  {"SAMPLE-0015","22:00","temperature",73,40,"pending"},
  {"SAMPLE-0016","23:00","voltage",19,54,"pending"},
  {"SAMPLE-0017","00:00","temperature",6,41,"closed"},
  {"SAMPLE-0018","01:00","current",72,51,"pending"},
  {"SAMPLE-0019","02:00","temperature",54,53,"closed"},
  {"SAMPLE-0020","03:00","voltage",26,52,"closed"},
  {"SAMPLE-0021","04:00","temperature",92,52,"open"},
  {"SAMPLE-0022","05:00","current",35,50,"pending"},
  {"SAMPLE-0023","06:00","current",52,41,"pending"},
  {"SAMPLE-0024","07:00","temperature",85,52,"pending"}
};

const int TOTAL = sizeof(data) / sizeof(data[0]);

// Temperature reading
float readTemperature() {
  int raw = analogRead(TEMP_PIN);

  if (raw <= 0 || raw >= 1023) {
    return NAN;
  }

  float resistance =
    SERIES_RESISTOR * (1023.0 / raw - 1.0);

  float steinhart =
    resistance / NOMINAL_RESISTANCE;

  steinhart = log(steinhart);
  steinhart /= BETA;
  steinhart += 1.0 / (NOMINAL_TEMP + 273.15);
  steinhart = 1.0 / steinhart;

  return steinhart - 273.15;
}

// Sensor validation
void checkReading(
  const char* name,
  float value,
  float threshold,
  const char* unit
) {
  Serial.print(name);
  Serial.print(": ");

  if (isnan(value)) {
    Serial.println("MISSING INPUT");
    return;
  }

  Serial.print(value, 2);
  Serial.print(" ");
  Serial.println(unit);

  Serial.print("Threshold: ");
  Serial.print(threshold, 2);
  Serial.print(" ");
  Serial.println(unit);

  if (value > threshold) {
    Serial.println("Result: THRESHOLD EXCEEDED");
  } else {
    Serial.println("Result: NORMAL");
  }

  Serial.println("--------------------------");
}

// Voltage reading
float readVoltage() {
  int raw = analogRead(VOLT_PIN);
  return raw * (5.0 / 1023.0);
}

// Current simulation
float readCurrent() {
  int raw = analogRead(CURR_PIN);
  return raw * (10.0 / 1023.0);
}

// Live monitoring
void liveMonitoring() {
  Serial.println("\n=== LIVE MONITORING ===");

  checkReading(
    "Temperature",
    readTemperature(),
    TEMP_LIMIT,
    "C"
  );

  checkReading(
    "Voltage",
    readVoltage(),
    VOLT_LIMIT,
    "V"
  );

  checkReading(
    "Current",
    readCurrent(),
    CURR_LIMIT,
    "A"
  );
}

// Individual monitoring
void voltageMonitoring() {
  Serial.println("\n=== VOLTAGE MONITORING ===");

  checkReading(
    "Voltage",
    readVoltage(),
    VOLT_LIMIT,
    "V"
  );
}

void currentMonitoring() {
  Serial.println("\n=== CURRENT MONITORING ===");

  checkReading(
    "Current",
    readCurrent(),
    CURR_LIMIT,
    "A"
  );
}

void temperatureMonitoring() {
  Serial.println("\n=== TEMPERATURE MONITORING ===");

  checkReading(
    "Temperature",
    readTemperature(),
    TEMP_LIMIT,
    "C"
  );
}

// Mock dataset processing
void mockDataset() {
  Serial.println("\n=== MOCK DATASET MONITORING ===");

  for (int i = 0; i < TOTAL; i++) {

    Serial.println("\n--------------------------");

    Serial.print("Sample ID: ");
    Serial.println(data[i].id);

    Serial.print("Timestamp: ");
    Serial.println(data[i].timestamp);

    Serial.print("Sensor: ");
    Serial.println(data[i].sensor);

    Serial.print("Value: ");
    Serial.println(data[i].value);

    Serial.print("Threshold: ");
    Serial.println(data[i].threshold);

    Serial.print("Original Status: ");
    Serial.println(data[i].status);

    if (data[i].value > data[i].threshold) {
      Serial.println("Validation: THRESHOLD EXCEEDED");
    } else {
      Serial.println("Validation: NORMAL");
    }
  }

  Serial.println("\n=== DATASET COMPLETED ===");
  Serial.print("Total records processed: ");
  Serial.println(TOTAL);
}

// Setup
void setup() {
  Serial.begin(9600);

  pinMode(TEMP_PIN, INPUT);
  pinMode(VOLT_PIN, INPUT);
  pinMode(CURR_PIN, INPUT);

  Serial.println("\n================================");
  Serial.println(" SWYNEX INTERNSHIP");
  Serial.println(" SENSOR MONITORING SYSTEM");
  Serial.println("================================");

  Serial.println("\nCOMMANDS:");
  Serial.println("M - Mock Dataset");
  Serial.println("L - Live Monitoring");
  Serial.println("V - Voltage Monitoring");
  Serial.println("C - Current Monitoring");
  Serial.println("T - Temperature Monitoring");
  Serial.println("A - All Sensors Monitoring");

  Serial.println("\nEnter your command:");
}

// Main loop
void loop() {

  if (Serial.available() > 0) {

    char command = Serial.read();

    if (command >= 'a' && command <= 'z') {
      command = command - 32;
    }

    switch (command) {

      case 'M':
        mockDataset();
        break;

      case 'L':
        liveMonitoring();
        break;

      case 'V':
        voltageMonitoring();
        break;

      case 'C':
        currentMonitoring();
        break;

      case 'T':
        temperatureMonitoring();
        break;

      case 'A':
        liveMonitoring();
        break;

      case '\n':
      case '\r':
        break;

      default:
        Serial.println("Invalid command!");
        break;
    }

    Serial.println("\nEnter next command:");
  }
}
