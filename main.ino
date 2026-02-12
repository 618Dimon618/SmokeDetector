#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ВАШ_WiFi_ИМЯ";
const char* password = "ВАШ_ПАРОЛЬ";

#define GAS_SENSOR_PIN 34

WebServer server(80);

int sensorValue = 0;
float voltage = 0.0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Подключение к Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Wi-Fi подключен!");
  Serial.print("🌐 IP адрес: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();
  Serial.println("🚀 Веб-сервер запущен");
}

void loop() {
  server.handleClient();
  
  static unsigned long lastRead = 0;
  if (millis() - lastRead > 100) {
    sensorValue = analogRead(GAS_SENSOR_PIN);
    voltage = sensorValue * (3.3 / 4095.0);
    lastRead = millis();
  }
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 - Датчик газа</title>
    <style>
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            text-align: center;
            margin: 0;
            padding: 20px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            min-height: 100vh;
        }
        .container {
            max-width: 600px;
            margin: 0 auto;
            background: rgba(255,255,255,0.95);
            padding: 30px;
            border-radius: 15px;
            box-shadow: 0 10px 30px rgba(0,0,0,0.3);
            color: #333;
        }
        h1 {
            margin-top: 0;
            color: #333;
        }
        .sensor-box {
            background: #f8f9fa;
            padding: 20px;
            border-radius: 10px;
            margin: 20px 0;
            border-left: 5px solid #667eea;
            text-align: left;
        }
        .value {
            font-size: 48px;
            font-weight: bold;
            color: #667eea;
        }
        .unit {
            font-size: 24px;
            color: #666;
        }
        .footer {
            margin-top: 30px;
            font-size: 14px;
            color: #888;
        }
        .update-btn {
            background: #667eea;
            color: white;
            border: none;
            padding: 10px 30px;
            border-radius: 25px;
            font-size: 16px;
            cursor: pointer;
            margin-top: 20px;
        }
        .update-btn:hover {
            background: #5a67d8;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>📊 Датчик нитроглицерина</h1>
        <div class="sensor-box">
            <div style="font-size: 18px; margin-bottom: 10px;">📈 Текущие показания:</div>
            <div>
                <span class="value" id="gasValue">0</span>
                <span class="unit"> (RAW)</span>
            </div>
            <div style="margin-top: 10px;">
                Напряжение: <span id="voltage">0.00</span> В
            </div>
        </div>
        <button class="update-btn" onclick="fetchData()">🔄 Обновить сейчас</button>
        <div class="footer">
            Данные обновляются автоматически каждые 5 секунд<br>
            ESP32 Web Server
        </div>
    </div>

    <script>
        function fetchData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('gasValue').innerText = data.raw;
                    document.getElementById('voltage').innerText = data.voltage.toFixed(2);
                })
                .catch(error => console.error('Ошибка:', error));
        }

        setInterval(fetchData, 5000);
        window.onload = fetchData;
    </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{";
  json += "\"raw\":" + String(sensorValue) + ",";
  json += "\"voltage\":" + String(voltage, 2);
  json += "}";
  
  server.send(200, "application/json", json);
}
