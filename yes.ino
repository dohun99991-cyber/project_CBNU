#include "DHT.h"         // DHT 라이브러리 포함

#define DHTTYPE DHT11
#define DHTPIN 4         // DHT 센서 데이터 핀
DHT dht(DHTPIN, DHTTYPE);



float temp;  // 온도 저장 변수
float humid; // 상대 습도 저장 변수

void setup() {
  Serial.begin(9600);   // 시리얼 통신 시작
  dht.begin();          // DHT 센서 초기화

  // Wi-Fi 연결
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected");
}

void loop() {
  // DHT11 센서 값 읽기
  temp = dht.readTemperature();  // 온도 읽기
  humid = dht.readHumidity();    // 습도 읽기

  // 센서 값 유효성 검사
  if (isnan(temp) || isnan(humid)) {
    Serial.println("Failed to read from DHT sensor!");
    return; // 데이터가 유효하지 않으면 루프를 종료
  }

  // DHT11 데이터 출력
  Serial.print("Temperature = ");
  Serial.print(temp);
  Serial.print(" °C, Humidity = ");
  Serial.print(humid);
  Serial.println(" %");

  // 토양 습도 센서 값 읽기
  int soilMoistureRaw = analogRead(A0); // A0 핀에서 센서 값 읽기
  int soilMoisture = map(soilMoistureRaw, 950, 300, 0, 100); // 센서 값을 0~100%로 변환
  soilMoisture = constrain(soilMoisture, 0, 100); // 값 제한

  // 토양 습도 데이터 출력
  Serial.print("Soil Moisture = ");
  Serial.print(soilMoistureRaw);
  Serial.print(" -> ");
  Serial.print(soilMoisture);
  Serial.println(" %");

  // ThingSpeak로 데이터 전송
  if (WiFi.status() == WL_CONNECTED) { // Wi-Fi 연결 상태 확인
    WiFiClient client;
    if (client.connect("api.thingspeak.com", 80)) { // ThingSpeak 서버에 연결
      String postStr = "api_key=" + apiKey;
      postStr += "&field1=" + String(temp);   // 온도 데이터
      postStr += "&field2=" + String(humid); // 습도 데이터
      postStr += "&field3=" + String(soilMoisture); // 토양 습도 데이터

      client.println("POST /update HTTP/1.1");
      client.println("Host: api.thingspeak.com");
      client.println("Connection: close");
      client.println("Content-Type: application/x-www-form-urlencoded");
      client.print("Content-Length: ");
      client.println(postStr.length());
      client.println();
      client.print(postStr);

      Serial.println("Data sent to ThingSpeak");

      // 서버 응답 읽기 (디버깅용)
      while (client.available()) {
        String line = client.readStringUntil('\r');
        Serial.print(line);
      }
    } else {
      Serial.println("Failed to connect to ThingSpeak server.");
    }
    client.stop(); // 클라이언트 연결 종료
  } else {
    Serial.println("Wi-Fi Disconnected!");
  }

  delay(20000); // ThingSpeak 전송 간격 (최소 15초)
}
