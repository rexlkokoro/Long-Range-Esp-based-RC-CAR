#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>

// --- Motor Pin Definitions ---
const int M1_IN1 = 27; const int M1_IN2 = 26; const int M1_ENA = 14;
const int M2_IN3 = 25; const int M2_IN4 = 33; const int M2_ENB = 32;

// --- PWM & Speed Settings ---
const int freq = 5000;
const int resolution = 8;
const int MOVE_SPEED = 140;    // Lowered for better indoor control
const int TURN_SPEED = 175;    // Higher torque for stationary turns
const int TURN_DURATION = 120; // Milliseconds per tap

const int pwmChannel_1 = 1; 
const int pwmChannel_2 = 2;

// --- Captive Portal Settings ---
const byte DNS_PORT = 53;
IPAddress apIP(172, 217, 28, 1);
DNSServer dnsServer;
WebServer server(80);

// --- Dashboard with Tap-Turn & Hold-Move ---
const char* html = R"rawliteral(
<!DOCTYPE html><html><head><title>Manas Robot Control</title>
<meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
<style>
  body { font-family: sans-serif; text-align: center; background: #1a1a1a; color: white; margin: 0; padding: 20px; user-select: none; }
  .grid { display: grid; grid-template-columns: 100px 100px 100px; grid-gap: 15px; justify-content: center; margin-top: 20px; }
  .btn { width: 100px; height: 100px; font-size: 18px; border-radius: 15px; border: none; background: #3498db; color: white; font-weight: bold; touch-action: manipulation; }
  .stop-btn { background: #e74c3c; width: 100px; height: 100px; font-size: 18px; border-radius: 50%; border: none; color: white; font-weight: bold; grid-column: 2; }
  .btn:active { background: #2980b9; }
</style>
<script>
  function drive(dir) { fetch('/' + dir); }
  function stop() { fetch('/stop'); }
</script>
</head>
<body>
  <h1>Remote Control</h1>
  <div class="grid">
    <div></div>
    <button class="btn" ontouchstart="drive('forward')" ontouchend="stop()" onmousedown="drive('forward')" onmouseup="stop()">FWD</button>
    <div></div>
    
    <button class="btn" onclick="drive('left')">LEFT</button>
    <button class="stop-btn" onclick="stop()">STOP</button>
    <button class="btn" onclick="drive('right')">RIGHT</button>
    
    <div></div>
    <button class="btn" ontouchstart="drive('reverse')" ontouchend="stop()" onmousedown="drive('reverse')" onmouseup="stop()">REV</button>
    <div></div>
  </div>
</body></html>)rawliteral";

void setMotors(int in1, int in2, int in3, int in4, int speed) {
  digitalWrite(M1_IN1, in1); digitalWrite(M1_IN2, in2);
  digitalWrite(M2_IN3, in3); digitalWrite(M2_IN4, in4);
  ledcWrite(pwmChannel_1, speed);
  ledcWrite(pwmChannel_2, speed);
}

void setup() {
  pinMode(M1_IN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN3, OUTPUT); pinMode(M2_IN4, OUTPUT);
  
  ledcSetup(pwmChannel_1, freq, resolution);
  ledcSetup(pwmChannel_2, freq, resolution);
  ledcAttachPin(M1_ENA, pwmChannel_1);
  ledcAttachPin(M2_ENB, pwmChannel_2);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  WiFi.softAP("Manas_Robot_AP");

  // Redirect all traffic for Captive Portal
  dnsServer.start(DNS_PORT, "*", apIP);

  server.on("/", []() { server.send(200, "text/html", html); });
  server.on("/generate_204", []() { server.send(200, "text/html", html); }); // Android/Chrome redirect
  server.on("/favicon.ico", []() { server.send(204); });

  server.on("/forward", []() { setMotors(HIGH, LOW, HIGH, LOW, MOVE_SPEED); server.send(200); });
  server.on("/reverse", []() { setMotors(LOW, HIGH, LOW, HIGH, MOVE_SPEED); server.send(200); });
  
  // Tap-to-Turn Logic: Burst movement
  server.on("/left", []() { 
    setMotors(HIGH, LOW, LOW, HIGH, TURN_SPEED); 
    delay(TURN_DURATION); 
    setMotors(LOW, LOW, LOW, LOW, 0); 
    server.send(200); 
  });
  server.on("/right", []() { 
    setMotors(LOW, HIGH, HIGH, LOW, TURN_SPEED); 
    delay(TURN_DURATION); 
    setMotors(LOW, LOW, LOW, LOW, 0); 
    server.send(200); 
  });

  server.on("/stop", []() { setMotors(LOW, LOW, LOW, LOW, 0); server.send(200); });

  server.onNotFound([]() { server.send(200, "text/html", html); });
  server.begin();
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}