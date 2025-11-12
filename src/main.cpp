#include <Arduino.h>
#include "ble_pentester.h"
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>

// CLI Command structure
struct Command {
    const char* name;
    const char* description;
    void (*handler)(String args);
};

// Global variables
BLEPentester* pentester = nullptr;
AsyncWebServer server(80);
bool webServerEnabled = false;
String currentTargetAddress = "";

// Function declarations
void handleSerialCommand();
void printHelp();
void handleScan(String args);
void handleList(String args);
void handleConnect(String args);
void handleDisconnect(String args);
void handleEnumerate(String args);
void handleFuzz(String args);
void handleAnalyze(String args);
void handleTest(String args);
void handleReport(String args);
void handleClear(String args);
void handleStats(String args);
void handleWeb(String args);
void handleExploit(String args);
void handleMonitor(String args);
void handleCapture(String args);
void setupWebServer();

// Command list
Command commands[] = {
    {"help", "Show this help message", [](String args) { printHelp(); }},
    {"scan", "Start BLE scan [passive|active|aggressive] [duration]", handleScan},
    {"list", "List discovered devices", handleList},
    {"connect", "Connect to device by address", handleConnect},
    {"disconnect", "Disconnect from current device", handleDisconnect},
    {"enum", "Enumerate services and characteristics", handleEnumerate},
    {"fuzz", "Perform fuzzing test on target", handleFuzz},
    {"analyze", "Comprehensive security analysis", handleAnalyze},
    {"test", "Test specific security aspect [auth|enc|pair]", handleTest},
    {"report", "Generate vulnerability report", handleReport},
    {"clear", "Clear discovered devices or logs", handleClear},
    {"stats", "Show statistics", handleStats},
    {"web", "Enable/disable web interface", handleWeb},
    {"exploit", "Attempt known exploits", handleExploit},
    {"monitor", "Monitor device continuously", handleMonitor},
    {"capture", "Capture and replay packets", handleCapture},
};

const int numCommands = sizeof(commands) / sizeof(commands[0]);

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Initialize SPIFFS for web server
    if (!SPIFFS.begin(true)) {
        Serial.println("[ERROR] Failed to mount SPIFFS");
    }

    // Print banner
    Serial.println();
    Serial.println("========================================");
    Serial.println("   ESP32-S3 BLE Pentesting Tool v1.0");
    Serial.println("        Security Testing Suite");
    Serial.println("========================================");
    Serial.println("Type 'help' for available commands");
    Serial.println();

    // Initialize BLE Pentester
    pentester = BLEPentester::getInstance();
    pentester->enableLogging(true);

    Serial.print("> ");
}

void loop() {
    handleSerialCommand();
    delay(10);
}

void handleSerialCommand() {
    if (Serial.available()) {
        String input = Serial.readStringUntil('\n');
        input.trim();

        if (input.length() == 0) {
            Serial.print("> ");
            return;
        }

        // Parse command and arguments
        int spaceIndex = input.indexOf(' ');
        String cmd = (spaceIndex == -1) ? input : input.substring(0, spaceIndex);
        String args = (spaceIndex == -1) ? "" : input.substring(spaceIndex + 1);

        // Find and execute command
        bool found = false;
        for (int i = 0; i < numCommands; i++) {
            if (cmd == commands[i].name) {
                commands[i].handler(args);
                found = true;
                break;
            }
        }

        if (!found) {
            Serial.println("[ERROR] Unknown command: " + cmd);
            Serial.println("Type 'help' for available commands");
        }

        Serial.print("> ");
    }
}

void printHelp() {
    Serial.println("\n=== Available Commands ===\n");
    for (int i = 0; i < numCommands; i++) {
        Serial.printf("%-15s : %s\n", commands[i].name, commands[i].description);
    }
    Serial.println("\n=== Attack Modes ===");
    Serial.println("- SERVICE_DISCOVERY : Enumerate all services");
    Serial.println("- CHARACTERISTIC_ENUM : Map all characteristics");
    Serial.println("- FUZZING : Input validation testing");
    Serial.println("- MITM_PREPARATION : Prepare for man-in-the-middle");
    Serial.println("- DOS_FLOOD : Denial of service testing");
    Serial.println("- REPLAY_ATTACK : Capture and replay packets");
    Serial.println("- PAIRING_BYPASS : Test pairing mechanisms");
    Serial.println();
}

void handleScan(String args) {
    ScanMode mode = ScanMode::ACTIVE;
    uint32_t duration = 10;

    if (args.length() > 0) {
        if (args.startsWith("passive")) {
            mode = ScanMode::PASSIVE;
        } else if (args.startsWith("aggressive")) {
            mode = ScanMode::AGGRESSIVE;
        }

        int spaceIndex = args.indexOf(' ');
        if (spaceIndex != -1) {
            duration = args.substring(spaceIndex + 1).toInt();
            if (duration == 0) duration = 10;
        }
    }

    Serial.printf("[INFO] Starting %s scan for %d seconds...\n",
                  mode == ScanMode::PASSIVE ? "passive" :
                  mode == ScanMode::AGGRESSIVE ? "aggressive" : "active",
                  duration);

    pentester->startScan(mode, duration);

    // Wait for scan to complete
    unsigned long startTime = millis();
    while (millis() - startTime < duration * 1000) {
        Serial.print(".");
        delay(1000);
    }
    Serial.println("\n[INFO] Scan completed");

    // Show results summary
    auto devices = pentester->getDiscoveredDevices();
    Serial.printf("[INFO] Found %d devices\n", devices.size());
}

void handleList(String args) {
    auto devices = pentester->getDiscoveredDevices();

    if (devices.empty()) {
        Serial.println("[INFO] No devices discovered. Run 'scan' first.");
        return;
    }

    Serial.println("\n=== Discovered BLE Devices ===");
    Serial.println("Address            | Name                | RSSI | Services | Connectable");
    Serial.println("-------------------|---------------------|------|----------|------------");

    for (const auto& device : devices) {
        Serial.printf("%-18s | %-19s | %4d | %8d | %s\n",
                      device.address.c_str(),
                      device.name.empty() ? "<unnamed>" : device.name.c_str(),
                      device.rssi,
                      device.serviceUUIDs.size(),
                      device.isConnectable ? "Yes" : "No");
    }

    Serial.printf("\nTotal: %d devices\n", devices.size());

    // Show vulnerabilities if any
    auto vulns = pentester->getVulnerabilityReports();
    if (!vulns.empty()) {
        Serial.printf("\n[WARNING] %d vulnerabilities detected\n", vulns.size());
    }
}

void handleConnect(String args) {
    if (args.length() < 17) {
        Serial.println("[ERROR] Please provide a valid BLE address (format: XX:XX:XX:XX:XX:XX)");
        return;
    }

    currentTargetAddress = args;
    Serial.println("[INFO] Connecting to " + currentTargetAddress + "...");

    if (pentester->connectToDevice(currentTargetAddress.c_str())) {
        Serial.println("[SUCCESS] Connected to " + currentTargetAddress);
        Serial.println("[INFO] Use 'enum' to enumerate services");
    } else {
        Serial.println("[ERROR] Failed to connect to " + currentTargetAddress);
        currentTargetAddress = "";
    }
}

void handleDisconnect(String args) {
    pentester->disconnect();
    Serial.println("[INFO] Disconnected");
    currentTargetAddress = "";
}

void handleEnumerate(String args) {
    if (currentTargetAddress.isEmpty()) {
        Serial.println("[ERROR] Not connected to any device. Use 'connect' first.");
        return;
    }

    Serial.println("[INFO] Enumerating services and characteristics...");

    if (pentester->enumerateServices()) {
        // Get the services and enumerate characteristics for each
        // This is simplified - in real implementation would need to track services
        Serial.println("[SUCCESS] Enumeration complete");
    } else {
        Serial.println("[ERROR] Failed to enumerate services");
    }
}

void handleFuzz(String args) {
    if (args.length() < 17) {
        Serial.println("[ERROR] Usage: fuzz <address> [service_uuid]");
        return;
    }

    String address = args.substring(0, 17);
    String serviceUUID = "";

    if (args.length() > 18) {
        serviceUUID = args.substring(18);
        serviceUUID.trim();
    }

    Serial.println("[WARNING] Starting fuzzing test on " + address);
    Serial.println("[WARNING] This may cause the target device to crash!");

    if (pentester->performFuzzing(address.c_str(), serviceUUID.c_str())) {
        Serial.println("[INFO] Fuzzing completed successfully");
    } else {
        Serial.println("[WARNING] Fuzzing test encountered issues");
    }
}

void handleAnalyze(String args) {
    if (args.length() < 17) {
        Serial.println("[ERROR] Usage: analyze <address>");
        return;
    }

    String address = args.substring(0, 17);
    Serial.println("[INFO] Starting comprehensive security analysis of " + address);
    Serial.println("[INFO] This may take several minutes...");

    pentester->analyzeDevice(address.c_str());

    // Show vulnerability summary
    auto vulns = pentester->getVulnerabilityReports();
    Serial.printf("\n[SUMMARY] Analysis complete. Found %d vulnerabilities\n", vulns.size());

    if (!vulns.empty()) {
        Serial.println("\n=== Vulnerabilities Found ===");
        for (const auto& vuln : vulns) {
            if (vuln.deviceAddress == address) {
                Serial.println("\n[" + String(vuln.severity.c_str()) + "] " + String(vuln.type.c_str()));
                Serial.println("  Description: " + String(vuln.description.c_str()));
                Serial.println("  Recommendation: " + String(vuln.recommendation.c_str()));
            }
        }
    }
}

void handleTest(String args) {
    if (currentTargetAddress.isEmpty() && args.indexOf(' ') == -1) {
        Serial.println("[ERROR] Usage: test <auth|enc|pair> [address]");
        return;
    }

    String testType = args;
    String address = currentTargetAddress;

    int spaceIndex = args.indexOf(' ');
    if (spaceIndex != -1) {
        testType = args.substring(0, spaceIndex);
        address = args.substring(spaceIndex + 1);
    }

    if (testType == "auth") {
        Serial.println("[INFO] Testing authentication on " + address);
        pentester->testAuthentication(address.c_str());
    } else if (testType == "enc") {
        Serial.println("[INFO] Testing encryption on " + address);
        pentester->testEncryption(address.c_str());
    } else if (testType == "pair") {
        Serial.println("[INFO] Testing pairing methods on " + address);
        pentester->testPairingMethods(address.c_str());
    } else {
        Serial.println("[ERROR] Unknown test type. Use: auth, enc, or pair");
    }
}

void handleReport(String args) {
    Serial.println("\n=== BLE Security Assessment Report ===\n");

    String report = pentester->generateReport(args == "detailed");
    Serial.println(report);

    if (args == "save") {
        pentester->exportToJSON("/report.json");
        Serial.println("\n[INFO] Report saved to /report.json");
    }
}

void handleClear(String args) {
    if (args == "devices") {
        pentester->clearDiscoveredDevices();
        Serial.println("[INFO] Cleared discovered devices list");
    } else if (args == "logs") {
        pentester->clearLogs();
        Serial.println("[INFO] Cleared log buffer");
    } else {
        Serial.println("[INFO] Usage: clear <devices|logs>");
    }
}

void handleStats(String args) {
    Serial.println("\n=== Pentester Statistics ===");
    String stats = pentester->getStatistics();
    Serial.println(stats);
}

void handleWeb(String args) {
    if (args == "on" && !webServerEnabled) {
        setupWebServer();
        webServerEnabled = true;
        Serial.println("[INFO] Web interface enabled on port 80");
    } else if (args == "off" && webServerEnabled) {
        // In real implementation, would stop the web server
        webServerEnabled = false;
        Serial.println("[INFO] Web interface disabled");
    } else {
        Serial.println("[INFO] Usage: web <on|off>");
    }
}

void handleExploit(String args) {
    if (args.length() < 17) {
        Serial.println("[ERROR] Usage: exploit <address> [exploit_type]");
        return;
    }

    String address = args.substring(0, 17);
    Serial.println("[WARNING] Attempting known exploits on " + address);
    Serial.println("[WARNING] Only use on devices you own!");

    // This would contain actual exploit attempts
    // For safety, only including placeholder
    Serial.println("[INFO] Exploit module placeholder - implement specific exploits as needed");
}

void handleMonitor(String args) {
    if (args.length() < 17) {
        Serial.println("[ERROR] Usage: monitor <address> [duration_seconds]");
        return;
    }

    String address = args.substring(0, 17);
    int duration = 60;  // Default 60 seconds

    int spaceIndex = args.indexOf(' ', 18);
    if (spaceIndex != -1) {
        duration = args.substring(spaceIndex + 1).toInt();
    }

    Serial.println("[INFO] Monitoring " + address + " for " + String(duration) + " seconds");
    Serial.println("[INFO] Press any key to stop monitoring");

    unsigned long startTime = millis();
    while (millis() - startTime < duration * 1000) {
        if (Serial.available()) {
            Serial.read();
            break;
        }

        // In real implementation, would continuously monitor the device
        delay(1000);
        Serial.print(".");
    }

    Serial.println("\n[INFO] Monitoring stopped");
}

void handleCapture(String args) {
    Serial.println("[INFO] Packet capture and replay module");
    Serial.println("[INFO] This feature requires additional implementation for your specific use case");
    Serial.println("[INFO] Placeholder for packet capture functionality");
}

void setupWebServer() {
    // Setup basic web interface
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        String html = "<html><body>";
        html += "<h1>ESP32-S3 BLE Pentester</h1>";
        html += "<h2>Discovered Devices</h2>";
        html += "<pre>" + pentester->generateReport(false) + "</pre>";
        html += "</body></html>";
        request->send(200, "text/html", html);
    });

    server.on("/api/scan", HTTP_GET, [](AsyncWebServerRequest *request) {
        pentester->startScan(ScanMode::ACTIVE, 10);
        request->send(200, "text/plain", "Scan started");
    });

    server.on("/api/devices", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(200, "application/json", pentester->generateReport(true));
    });

    server.begin();
}