#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi credentials
const char* ssid = "CMU-DEVICE";
const char* password = "";

// Pin setup
const int PIR_PIN = 2;     // PIR sensor input pin
const int LED_PIN = 13;    // LED output pin
const int BUZZER_PIN = 25; // Buzzer output pin

// Web server on port 80
WebServer server(80);

// Variable to store motion status
bool motionDetected = false;

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 Motion Detector</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background-color: #f3f4f6;
      display: flex;
      justify-content: center;
      align-items: center;
      height: 100vh;
      margin: 0;
    }
    .container {
      background-color: white;
      padding: 2rem;
      border-radius: 12px;
      box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1);
      text-align: center;
      max-width: 400px;
    }
    h1 {
      margin-bottom: 1rem;
      color: #1f2937;
    }
    .status {
      font-size: 1.25rem;
      font-weight: bold;
      color: #ffffff;
      padding: 1rem;
      border-radius: 8px;
    }
    .motion {
      background-color: #ef4444;
    }
    .clear {
      background-color: #10b981;
    }
  </style>
</head>
<body>
  <div class="container">
    <h1>ESP32 Motion Detector</h1>
    <div id="statusBox" class="status clear">Loading...</div>
  </div>

  <script>
    async function updateStatus() {
      try {
        const res = await fetch('/status');
        const data = await res.text();
        const statusBox = document.getElementById('statusBox');
        
        if (data === 'motion') {
          statusBox.textContent = "Motion Detected!";
          statusBox.className = "status motion";
        } else {
          statusBox.textContent = "No Motion";
          statusBox.className = "status clear";
        }
      } catch (err) {
        console.error("Error fetching status:", err);
      }
    }

    setInterval(updateStatus, 500); 
    updateStatus(); // Call once on page load
  </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleStatus() {
  if (motionDetected) {
    server.send(200, "text/plain", "motion");
  } else {
    server.send(200, "text/plain", "clear");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Connect to Wi-Fi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Setup web routes
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.begin();
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {
    Serial.println("Motion detected!");
    motionDetected = true;
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);
  } else {
    motionDetected = false;
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  server.handleClient();
}
