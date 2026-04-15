#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "esp_wifi.h"

// WiFi Configuration
const char* WIFI_SSID     = "pocox6pro";
const char* WIFI_PASSWORD = "********";

// AWS IoT Configuration
const char* AWS_IOT_ENDPOINT  = "a10ndj6af7jzj8-ats.iot.us-east-1.amazonaws.com";
const char* THINGNAME         = "VINAY_ESP32_V2";
const char* AWS_IOT_PUB_TOPIC = "test/alert";
const char* AWS_IOT_SUB_TOPIC = "esp32/test/sub";

// Certificates (same as before - keeping them)
const char AWS_CERT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF
ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6
b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL
MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv
b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj
ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM
9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw
IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6
VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L
93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm
jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC
AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA
A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI
U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs
N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv
o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU
5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy
rqXRfboQnoZsG4q5WTP468SQvvG5
-----END CERTIFICATE-----
)EOF";

const char AWS_CERT_PRIVATE[] PROGMEM = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEpAIBAAKCAQEAo3fdwUarDa3VtL/bUw2rCl2L+Dp+SACVJPmFoYdR1y3ponJ5
uINLiedTuskBUDjN1heIFDuIltvBNaQ8q7uWDrLAROxMe5tDYueh48Nisdc3TFeo
jHoyGAVmjBygUyNJjsQ8PEjXMNIaMbrQ4D9EO2II/v7GR+I+tZz87H4y3lw/LPR3
FfTLMMrPRM+Uja2YDIolRveBmlIkpfrksTzu9HG8p2rTsY32aLSxY3g31GgkMey3
gztRREps0ibe1Nnv6PgALuby7k0alanc9RE/wCeNvEvQ6R37Us8JTpsmqJVN8IX8
WAKouuUQBYrAJOPp36Rn6CoClM+VCTFvcHjxrwIDAQABAoIBADwbfTzuYUNcYjJe
QaVeZ0AeebNCvuB25mB8J7jnax52UWxcL4m7LXF9z/nko0j+OiG48V6PLYBbOcYh
p/V1uo2ZCL3PLahdxP9/MLXxSD8gZcL6kI1m+Th/898dP46ScR+/5G4+UnIvL1aN
3PQ4DzzOpYQt5nbUKD7bhNzo4oeESWl6gpfEwl3xIZgyOV9T+/x5+qVirRpdureZ
XhKiUPGwmSxc7so0FfRqMnBbSb08q1CuK4MQuAB5dCYefZUozKZyQWjZfMIVHIeh
dqd75+DFrB9eRLIYzEiWSIUOjXi/IFDRvEGh+jMOQVcy10UiVHqvkLcXxC2HKGM3
ebGP14ECgYEA00jcleiJgHXILL5nMrw9Rd8PKZVeXnZTuBOTq84kLVBiZa26U3ob
ibr+iNwo5Wdtg9xOX78kh1RGtjVU7SyF0IrJcUR8MkVPKKB3EwJDwTvoF4P2rQbr
8cmPmYGFYUthPQorFYtQps2WQ74nUIWhL150I4n22rKXg5bElS+ofSECgYEAxhBf
OY9qSrkaent9KnRM8+bV/dith17xungOeo9sbg6ICEoAGXoxxP7JcO5WX/RF2sT6
MJL8WMP/VHU7HiFdxT94j8ZqcCPiMMwbisW2Jqeg00pNk2G5CLFa9eUwQoOMDtxY
73mThT24pOotgdoYv9kVzNlXAasnqqxdtx8fRM8CgYEAs3sZp166L53eReQY1kiB
5HDv+Gsilyv9QkmfEDs1EClQ7P7/YRpBemaXArvDId0Scwkaqss8xJka2H3FfxRr
OBQtu0JqHmoyLFjjzgoGdIfnSNKZIbLXi7Wlfsk//L6EA843ez21bX0HQNSvoP9j
RVH/ZpE0WeOMQgQ5SmIJxwECgYA4cfABYmrDUs9F+q1oDO7lT3LKvhZuDtPK9W4C
5Z7cGo4P9q7ik91dK9NSuMmq3N2PhDVc5HbAAVNhyWsIoi+sB/Oe3cf1n3RVvcVX
nhLUH0+JB5LmHqJx5MFsdF11hzHCBm/eB4LQJQ/bB9XiPLpy6jX5RDM0iYdrb2Xh
yx/JJwKBgQCUyN09dcSAojzJdjONHeyq5GKrUW2h22CD0B7lbYBhm0QeMyPHekMT
AtC88wKw32dlAM6fnBrGlvmzkWTloUMgoIq6us5vESIQkz6PcDTfsVxZzi4Gj8QR
JyA4/vv+7HASO+C2tMhmlYhfwiX4SqPxLmJnrgFJcSnE6Sg+ELcWGw==
-----END RSA PRIVATE KEY-----
)EOF";

const char AWS_CERT_CRT[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDWTCCAkGgAwIBAgIUZ5FEDO7CNxpZFqSxqvTe33Z1sgQwDQYJKoZIhvcNAQEL
BQAwTTFLMEkGA1UECwxCQW1hem9uIFdlYiBTZXJ2aWNlcyBPPUFtYXpvbi5jb20g
SW5jLiBMPVNlYXR0bGUgU1Q9V2FzaGluZ3RvbiBDPVVTMB4XDTI1MDgyMjE3NTUx
MVoXDTQ5MTIzMTIzNTk1OVowHjEcMBoGA1UEAwwTQVdTIElvVCBDZXJ0aWZpY2F0
ZTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAKN33cFGqw2t1bS/21MN
qwpdi/g6fkgAlST5haGHUdct6aJyebiDS4nnU7rJAVA4zdYXiBQ7iJbbwTWkPKu7
lg6ywETsTHubQ2LnoePDYrHXN0xXqIx6MhgFZowcoFMjSY7EPDxI1zDSGjG60OA/
RDtiCP7+xkfiPrWc/Ox+Mt5cPyz0dxX0yzDKz0TPlI2tmAyKJUb3gZpSJKX65LE8
7vRxvKdq07GN9mi0sWN4N9RoJDHst4M7UURKbNIm3tTZ7+j4AC7m8u5NGpWp3PUR
P8AnjbxL0Okd+1LPCU6bJqiVTfCF/FgCqLrlEAWKwCTj6d+kZ+gqApTPlQkxb3B4
8a8CAwEAAaNgMF4wHwYDVR0jBBgwFoAUR+D6tGLcoisGP8zqIJrNs0mKioowHQYD
VR0OBBYEFHvTn1nZekd6gXYwd95JNgPlrPgYMAwGA1UdEwEB/wQCMAAwDgYDVR0P
AQH/BAQDAgeAMA0GCSqGSIb3DQEBCwUAA4IBAQA0UOpXLF/R1TT/zLT3cQOotPge
daDDJxOUEyTW7bRN7B7M081ZiK13OQBpJh0uh1ZsXCn/X+FVh+BNQqZHl16mJVmy
paHaiGX59xnc0CgRFd+kWYtQhX05VLg17dqPZ5FWE1+y4ZjzU0r1XXtUrn2WnRx4
nNQfYqA+4rTj8h12ALanbjxtxNpmZpX/p9khrHNf9cpJgVeD5b/ceomXipyKcu/G
uQgtFc5MjELghcLJq2WHtCDjRkzkbtVhNmH/8ZyXvTxA8NRlctAPst4BsU30slVF
xNxHQqJkCkvck/hZbC/zdnx2+7zu5R0xbn6Q7gpVpRWU2XtCuUQJefpsAZMd
-----END CERTIFICATE-----
)EOF";

// Interval
const unsigned long PUBLISH_INTERVAL = 2000;

// Globals
WiFiClientSecure net;
PubSubClient client(net);

volatile uint32_t packet_count = 0;
volatile uint32_t probe_count  = 0;
volatile uint32_t auth_count   = 0;
volatile uint32_t deauth_count = 0;
volatile uint32_t data_count   = 0;

float baseline_packet_rate = 0;
float baseline_probe_rate  = 0;
int baseline_readings = 0;
bool baseline_set = false;

int msg_count = 0;

// ===== ATTACK LABEL FUNCTION =====
String getAttackLabel(String code) {
  if (code == "ddos_flood")    return "DDoS Flood Attack";
  if (code == "deauth_attack") return "WiFi Deauthentication Attack";
  if (code == "network_scan")  return "Network Scan Attack";
  if (code == "brute_force")   return "Authentication Flood Attack";
  if (code == "traffic_spike") return "Abnormal Traffic Spike";
  return "Normal Network Traffic";
}
 
// SNIFFER - CORRECT FRAME TYPE PARSING =====
void IRAM_ATTR wifi_sniffer_cb(void* buf, wifi_promiscuous_pkt_type_t type) {
  wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
  
  if (pkt->rx_ctrl.sig_len < 10) return;

  uint8_t* payload = pkt->payload;
  
  // Frame control is in first 2 bytes (little endian)
  uint16_t frame_control = payload[0] | (payload[1] << 8);
  
  // Extract frame type (bits 2-3) and subtype (bits 4-7)
  uint8_t frame_type = (frame_control & 0x000C) >> 2;
  uint8_t frame_subtype = (frame_control & 0x00F0) >> 4;

  packet_count++;  // Count all packets

  // Management frames (type 0)
  if (frame_type == 0) {
    
    // Probe request = subtype 4
    if (frame_subtype == 4) {
      probe_count++;
    }
    
    // Authentication = subtype 11
    else if (frame_subtype == 11) {
      auth_count++;
    }
    
    // Deauthentication = subtype 12
    // Disassociation = subtype 10
    else if (frame_subtype == 12 || frame_subtype == 10) {
      deauth_count++;
    }
  }

  // Data frames (type 2)
  if (frame_type == 2) {
    data_count++;
  }
}

// ===== AWS CONNECT =====
void connectAWS() {
  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);

  client.setServer(AWS_IOT_ENDPOINT, 8883);
  client.setBufferSize(1024);
  client.setKeepAlive(60);

  Serial.print("[AWS] Connecting");

  int retry = 0;
  while (!client.connected() && retry < 5) {
    if (client.connect(THINGNAME)) {
      Serial.println("\n[AWS] Connected ✅");
      return;
    } else {
      Serial.printf("\n[AWS] Failed rc=%d\n", client.state());
      delay(2000);
      retry++;
    }
  }

  Serial.println("[AWS] Connection Failed ❌");
}

// ===== PUBLISH =====
void publishData(float pkt, float deauth, float probe,
                 float auth, float data,
                 String attack_code, String threat, bool is_attack) {

  StaticJsonDocument<512> doc;

  doc["device"] = THINGNAME;
  doc["pkt"]    = pkt;
  doc["probe"]  = probe;
  doc["auth"]   = auth;
  doc["deauth"] = deauth;
  doc["data"]   = data;
  doc["attack"] = attack_code;
  doc["threat"] = threat;
  doc["rssi"]   = WiFi.RSSI();

  char buffer[512];
  serializeJson(doc, buffer);

  bool ok = client.publish(AWS_IOT_PUB_TOPIC, buffer);

  String label = getAttackLabel(attack_code);

  Serial.println("\n========================================");
  Serial.printf("[%s] MSG #%d\n", ok ? "AWS SENT ✅" : "AWS FAILED ❌", msg_count);

  Serial.printf("Attack  : %s\n", label.c_str());
  Serial.printf("Threat  : %s\n", threat.c_str());

  Serial.printf("pkt/s   : %.1f\n", pkt);
  Serial.printf("probe   : %.1f\n", probe);
  Serial.printf("auth    : %.1f\n", auth);
  Serial.printf("deauth  : %.1f\n", deauth);
  Serial.printf("data    : %.1f\n", data);
  Serial.printf("RSSI    : %d dBm\n", WiFi.RSSI());

  Serial.println("========================================");
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n🚀 BOOTING SYSTEM...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  WiFi.setSleep(false);

  Serial.print("[WiFi] Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[WiFi] Connected ✅");
  Serial.print("[ESP32 IP] → ");
  Serial.println(WiFi.localIP());

  configTime(0, 0, "pool.ntp.org");
  Serial.println("[TIME] Syncing...");
  delay(2000);

  // Enable promiscuous mode
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(&wifi_sniffer_cb);

  connectAWS();

  Serial.println("[BASELINE] Learning...");
}

// ===== LOOP - FIXED DETECTION LOGIC =====
void loop() {

  if (!client.connected()) connectAWS();
  client.loop();

  static unsigned long last_pub = 0;
  unsigned long now = millis();

  if (now - last_pub >= PUBLISH_INTERVAL) {
    last_pub = now;
    msg_count++;

    float sec = PUBLISH_INTERVAL / 1000.0f;

    float pkt = packet_count / sec;
    float probe = probe_count / sec;
    float auth = auth_count / sec;
    float data = data_count / sec;
    float deauth = deauth_count / sec;

    String attack_code = "normal";
    String threat = "LOW";

    if (!baseline_set) {
      // Learning phase
      baseline_packet_rate += pkt;
      baseline_probe_rate  += probe;
      baseline_readings++;

      if (baseline_readings >= 10) {
        baseline_packet_rate /= 10;
        baseline_probe_rate  /= 10;
        baseline_set = true;

        Serial.println("\n[BASELINE READY] ✅");
        Serial.printf("Baseline packet rate: %.1f pkt/s\n", baseline_packet_rate);
        Serial.printf("Baseline probe rate: %.1f probe/s\n", baseline_probe_rate);
      }

    } else {
      // Detection phase - CHECK IN THIS ORDER

      // 1. DEAUTH ATTACK - Direct detection
      if (deauth >= 0.5f) {
        attack_code = "deauth_attack";
        threat = "CRITICAL";
      }
      
      // 2. NETWORK SCAN - Look for probe spike
      else if (probe >= 0.5f) {
        attack_code = "network_scan";
        threat = "HIGH";
      }
      
      // 3. DDoS FLOOD - Massive packet spike
      else if (pkt >= baseline_packet_rate * 5.0f) {
        attack_code = "ddos_flood";
        threat = "CRITICAL";
      }
      
      // 4. BRUTE FORCE - Look for auth spike
      else if (auth >= 2.0f) {
        attack_code = "brute_force";
        threat = "HIGH";
      }
      
      // 5. GENERAL TRAFFIC SPIKE
      else if (pkt >= baseline_packet_rate * 2.5f) {
        attack_code = "traffic_spike";
        threat = "MEDIUM";
      }
    }

    publishData(pkt, deauth, probe, auth, data, attack_code, threat, attack_code != "normal");

    // Reset counters
    packet_count = 0;
    probe_count  = 0;
    auth_count   = 0;
    deauth_count = 0;
    data_count   = 0;
  }
}
