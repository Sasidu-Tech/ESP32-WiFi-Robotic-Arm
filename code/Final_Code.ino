#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ========================================
// 1. WIFI CONFIGURATION
// ========================================

const char* ssid = "ROBOT_ARM_ESP32";
const char* password = "RobotArm123";

WebServer server(80);

// ========================================
// 2. SERVO CONFIGURATION
// ========================================

#define SERVO_COUNT 4

Servo servos[SERVO_COUNT];

const int servoPins[SERVO_COUNT] = {
  18, 19, 21, 22
};

const char* servoNames[SERVO_COUNT] = {
  "Base",
  "Shoulder",
  "Elbow",
  "Gripper"
};

// Individual calibrated limits
const int minAngles[SERVO_COUNT] = {
  0, 130, 20, 45
};

const int maxAngles[SERVO_COUNT] = {
  100, 170, 120, 65
};

// Home positions
const int homeAngles[SERVO_COUNT] = {
  50, 150, 70, 55
};

// Current target positions
int currentAngles[SERVO_COUNT] = {
  50, 150, 70, 55
};

// ========================================
// 3. HTML WEB DASHBOARD
// ========================================

const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>Robotic Arm Controller</title>

<style>

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 18px;
  background: #0f172a;
  color: white;
  font-family: Arial, sans-serif;
}

.container {
  max-width: 500px;
  margin: auto;
}

h1 {
  text-align: center;
  color: #22d3ee;
  font-size: 30px;
}

.subtitle {
  text-align: center;
  color: #94a3b8;
}

.status {
  background: #1e293b;
  padding: 15px;
  border-radius: 12px;
  text-align: center;
  color: #4ade80;
  margin: 20px 0;
}

.card {
  background: #1e293b;
  padding: 20px;
  margin-bottom: 16px;
  border-radius: 15px;
}

.card h3 {
  color: #22d3ee;
  margin-top: 0;
}

.angle {
  text-align: center;
  font-size: 32px;
  font-weight: bold;
  margin: 18px;
}

input[type=range] {
  width: 100%;
  accent-color: #22d3ee;
  cursor: pointer;
}

.limits {
  display: flex;
  justify-content: space-between;
  color: #94a3b8;
  font-size: 13px;
}

button {
  width: 100%;
  padding: 16px;
  border: none;
  border-radius: 10px;
  background: #0891b2;
  color: white;
  font-size: 16px;
  font-weight: bold;
  margin-top: 10px;
  cursor: pointer;
}

button:active {
  background: #0e7490;
}

.home-btn {
  background: #16a34a;
}

.footer {
  text-align: center;
  color: #64748b;
  margin: 25px 0;
  font-size: 12px;
}

</style>

</head>

<body>

<div class="container">

<h1>ROBOT ARM</h1>

<p class="subtitle">
ESP32 Wireless Control System
</p>

<div class="status" id="status">
● CONNECTED
</div>

<!-- BASE -->

<div class="card">

<h3>01 - BASE</h3>

<div class="angle">
<span id="v1">50</span>°
</div>

<input type="range"
min="0" max="100" value="50"
id="s1"
oninput="updateServo(1,this.value)">

<div class="limits">
<span>0°</span>
<span>100°</span>
</div>

</div>

<!-- SHOULDER -->

<div class="card">

<h3>02 - SHOULDER</h3>

<div class="angle">
<span id="v2">150</span>°
</div>

<input type="range"
min="130" max="170" value="150"
id="s2"
oninput="updateServo(2,this.value)">

<div class="limits">
<span>130°</span>
<span>170°</span>
</div>

</div>

<!-- ELBOW -->

<div class="card">

<h3>03 - ELBOW</h3>

<div class="angle">
<span id="v3">70</span>°
</div>

<input type="range"
min="20" max="120" value="70"
id="s3"
oninput="updateServo(3,this.value)">

<div class="limits">
<span>20°</span>
<span>120°</span>
</div>

</div>

<!-- GRIPPER -->

<div class="card">

<h3>04 - GRIPPER</h3>

<div class="angle">
<span id="v4">55</span>°
</div>

<input type="range"
min="45" max="65" value="55"
id="s4"
oninput="updateServo(4,this.value)">

<div class="limits">
<span>45°</span>
<span>65°</span>
</div>

</div>

<button class="home-btn"
onclick="homePosition()">

HOME POSITION

</button>

<div class="footer">

ESP32 ROBOTIC ARM CONTROL SYSTEM

<br><br>

Developed using ESP32 + HTML + CSS + JavaScript

</div>

</div>

<script>

// =================================
// SEND SERVO COMMANDS
// =================================

let timers = {};

function updateServo(id, angle) {

  document.getElementById("v" + id)
  .innerText = angle;

  clearTimeout(timers[id]);

  timers[id] = setTimeout(() => {

    fetch("/set?servo=" + id +
          "&angle=" + angle)

    .then(response => {

      if (!response.ok) {
        throw new Error("Command failed");
      }

      return response.text();

    })

    .then(data => {

      document.getElementById("status")
      .innerText = "● " + data;

    })

    .catch(error => {

      document.getElementById("status")
      .innerText = "● CONNECTION ERROR";

    });

  }, 70);

}

// =================================
// HOME POSITION
// =================================

function homePosition() {

  document.getElementById("status")
  .innerText = "● MOVING HOME";

  fetch("/home")

  .then(response => {

    if (!response.ok) {
      throw new Error("Home failed");
    }

    return response.text();

  })

  .then(data => {

    const homeValues = [50, 150, 70, 55];

    for (let i = 1; i <= 4; i++) {

      clearTimeout(timers[i]);

      document.getElementById("s" + i).value =
        homeValues[i - 1];

      document.getElementById("v" + i).innerText =
        homeValues[i - 1];

    }

    document.getElementById("status")
    .innerText = "● " + data;

  })

  .catch(error => {

    document.getElementById("status")
    .innerText = "● CONNECTION ERROR";

  });

}

</script>

</body>
</html>

)rawliteral";

// ========================================
// 4. ROOT WEB PAGE
// ========================================

void handleRoot() {

  server.send(
    200,
    "text/html",
    webpage
  );

}

// ========================================
// 5. SERVO CONTROL API
// ========================================

void handleServo() {

  if (!server.hasArg("servo") ||
      !server.hasArg("angle")) {

    server.send(
      400,
      "text/plain",
      "Missing Parameters"
    );

    return;
  }

  int servoID = server.arg("servo").toInt();

  int angle = server.arg("angle").toInt();

  if (servoID < 1 || servoID > SERVO_COUNT) {

    server.send(
      400,
      "text/plain",
      "Invalid Servo"
    );

    return;
  }

  int index = servoID - 1;

  // Check individual calibration range

  if (angle < minAngles[index] ||
      angle > maxAngles[index]) {

    server.send(
      400,
      "text/plain",
      "Angle Outside Calibrated Range"
    );

    return;
  }

  // Move selected servo

  servos[index].write(angle);

  currentAngles[index] = angle;

  // Serial Monitor

  Serial.print(servoNames[index]);

  Serial.print(" : ");

  Serial.print(angle);

  Serial.println(" Degrees");

  server.send(
    200,
    "text/plain",
    String(servoNames[index]) +
    " MOVING - " +
    String(angle) +
    " Degrees"
  );

}

// ========================================
// 6. HOME POSITION
// ========================================

void handleHome() {

  Serial.println("HOME POSITION ACTIVATED");

  // Move each joint in sequence
  for (int i = 0; i < SERVO_COUNT; i++) {

    servos[i].write(homeAngles[i]);

    currentAngles[i] = homeAngles[i];

    delay(300);

  }

  server.send(
    200,
    "text/plain",
    "HOME POSITION COMPLETED"
  );

}

// ========================================
// 7. SETUP
// ========================================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("==============================");
  Serial.println(" ROBOTIC ARM CONTROLLER");
  Serial.println("==============================");

  // Initialize servos

  for (int i = 0; i < SERVO_COUNT; i++) {

    servos[i].setPeriodHertz(50);

    servos[i].attach(
      servoPins[i],
      500,
      2400
    );

    servos[i].write(homeAngles[i]);

    delay(300);

    Serial.print(servoNames[i]);
    Serial.println(" INITIALIZED");

  }

  // Start Wi-Fi Access Point

  WiFi.mode(WIFI_AP);

  bool wifiStatus = WiFi.softAP(
    ssid,
    password
  );

  if (wifiStatus) {

    Serial.println("Wi-Fi AP Started!");

  } else {

    Serial.println("Wi-Fi AP Failed!");

  }

  Serial.print("IP Address: ");

  Serial.println(WiFi.softAPIP());

  // Web Server Routes

  server.on("/", handleRoot);

  server.on("/set", handleServo);

  server.on("/home", handleHome);

  server.begin();

  Serial.println("Web Server Started!");

  Serial.println("SYSTEM READY");

}

// ========================================
// 8. MAIN LOOP
// ========================================

void loop() {

  server.handleClient();

}