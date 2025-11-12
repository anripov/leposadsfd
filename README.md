# ESP32-S3 BLE Pentesting Tool

A comprehensive Bluetooth Low Energy (BLE) security testing suite for ESP32-S3 devices. This tool is designed for security researchers and penetration testers to assess the security of BLE devices.

⚠️ **IMPORTANT**: This tool is for educational purposes and authorized security testing only. Only use on devices you own or have explicit permission to test.

## Features

### 🔍 Device Discovery
- **Passive Scanning**: Silent monitoring without sending scan requests
- **Active Scanning**: Standard BLE scanning with scan requests
- **Aggressive Scanning**: Intensive scanning for maximum device discovery
- **Device Classification**: Automatic identification of device types and manufacturers

### 🔐 Security Analysis
- **Authentication Testing**: Check for missing or weak authentication
- **Encryption Analysis**: Verify encryption implementation and strength
- **Pairing Method Testing**: Test various pairing and bonding methods
- **Service Enumeration**: Complete mapping of services and characteristics
- **Permission Analysis**: Check for overly permissive access controls

### ⚡ Attack Modules
- **Fuzzing Engine**: Automated input validation testing
- **GATT Fuzzing**: Test robustness of GATT services
- **Known Exploits**: Check for known CVEs (SweynTooth, KNOB, BLURtooth, etc.)
- **Crash Testing**: Stability testing with malformed packets
- **Replay Attacks**: Capture and replay BLE communications
- **DoS Testing**: Test resilience against denial of service

### 📊 Reporting
- **JSON Export**: Detailed vulnerability reports in JSON format
- **Severity Ratings**: Automatic vulnerability classification (LOW/MEDIUM/HIGH/CRITICAL)
- **Recommendations**: Actionable security improvement suggestions
- **Statistics Tracking**: Monitor testing progress and results

## Hardware Requirements

- **ESP32-S3 DevKit** (recommended: ESP32-S3-DevKitC-1)
- **USB Cable** for programming and serial communication
- **Computer** with PlatformIO or Arduino IDE

## Installation

### Using PlatformIO (Recommended)

1. Install [PlatformIO IDE](https://platformio.org/install/ide)
2. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/esp32-s3-ble-pentester.git
   cd esp32-s3-ble-pentester
   ```
3. Open the project in PlatformIO
4. Build and upload:
   ```bash
   pio run -t upload
   ```
5. Open Serial Monitor:
   ```bash
   pio device monitor -b 115200
   ```

### Using Arduino IDE

1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP32 board support:
   - File → Preferences → Additional Board Manager URLs
   - Add: `https://dl.espressif.com/dl/package_esp32_index.json`
3. Install ESP32 boards: Tools → Board → Boards Manager → ESP32
4. Install required libraries:
   - NimBLE-Arduino
   - ArduinoJson
   - AsyncTCP
   - ESPAsyncWebServer
5. Select "ESP32S3 Dev Module" as board
6. Upload the sketch

## Usage

### Basic Commands

Connect to the ESP32-S3 via serial terminal (115200 baud) and use the following commands:

```bash
# Show all available commands
help

# Scan for BLE devices (10 seconds, active mode)
scan active 10

# List discovered devices
list

# Connect to a device
connect AA:BB:CC:DD:EE:FF

# Enumerate services and characteristics
enum

# Perform security analysis
analyze AA:BB:CC:DD:EE:FF

# Test authentication
test auth AA:BB:CC:DD:EE:FF

# Test encryption
test enc AA:BB:CC:DD:EE:FF

# Perform fuzzing test
fuzz AA:BB:CC:DD:EE:FF

# Generate vulnerability report
report

# Show statistics
stats
```

### Advanced Usage

#### Aggressive Scanning
```bash
# Scan aggressively for 30 seconds
scan aggressive 30
```

#### Comprehensive Security Assessment
```bash
# Full analysis of a target device
analyze AA:BB:CC:DD:EE:FF

# Check for known vulnerabilities
exploit AA:BB:CC:DD:EE:FF

# Monitor device continuously
monitor AA:BB:CC:DD:EE:FF 60
```

#### Custom Fuzzing
```bash
# Fuzz specific service UUID
fuzz AA:BB:CC:DD:EE:FF 0000180f-0000-1000-8000-00805f9b34fb
```

## Security Findings

The tool automatically detects and reports various security issues:

### Critical Vulnerabilities
- No encryption on connections
- Known CVE vulnerabilities (SweynTooth, KNOB Attack, etc.)
- Authentication bypass
- Remote code execution vectors

### High Risk Issues
- Missing authentication on sensitive services
- Weak encryption keys
- Fuzzing crashes
- MITM susceptibility

### Medium Risk Issues
- Information disclosure in device names
- Always connectable devices
- Unvalidated write operations
- Timing attack vulnerabilities

### Low Risk Issues
- Verbose error messages
- Unnecessary service exposure
- Default configurations

## CVE Coverage

The tool checks for the following known vulnerabilities:

- **CVE-2019-9506**: KNOB Attack (Key Negotiation of Bluetooth)
- **CVE-2019-11516**: SweynTooth vulnerabilities
- **CVE-2020-0022**: BlueFrag (Android RCE)
- **CVE-2020-15802**: BLURtooth attacks
- **CVE-2021-34145**: BLE spoofing vulnerability
- **CVE-2021-31615**: Nordic SDK vulnerabilities

## Report Format

Reports are generated in JSON format with the following structure:

```json
{
  "report_type": "BLE Security Assessment",
  "timestamp": 123456789,
  "devices_scanned": 15,
  "vulnerabilities_found": 3,
  "devices": [
    {
      "address": "AA:BB:CC:DD:EE:FF",
      "name": "Device Name",
      "rssi": -65,
      "services": 5
    }
  ],
  "vulnerabilities": [
    {
      "device": "AA:BB:CC:DD:EE:FF",
      "type": "Missing Authentication",
      "severity": "HIGH",
      "description": "Sensitive service accessible without authentication",
      "recommendation": "Implement proper authentication for sensitive services",
      "timestamp": 123456789
    }
  ]
}
```

## Web Interface (Optional)

Enable the web interface for remote monitoring:

```bash
# Enable web server
web on

# Access via browser at http://[ESP32-IP-ADDRESS]
```

## Development

### Project Structure
```
├── include/
│   ├── ble_pentester.h    # Main pentester class
│   └── exploit_db.h        # Exploit database
├── src/
│   ├── main.cpp           # CLI interface
│   ├── ble_pentester.cpp  # Core implementation
│   └── exploit_db.cpp     # Exploit implementations
├── platformio.ini         # PlatformIO configuration
└── README.md             # Documentation
```

### Adding New Exploits

Add new exploits to `exploit_db.cpp`:

```cpp
bool ExploitDatabase::checkNewVulnerability(const std::string& address) {
    // Implementation
    return vulnerable;
}
```

### Extending Fuzzing Templates

Add custom fuzzing patterns in `exploit_db.cpp`:

```cpp
std::vector<uint8_t> customPattern = {
    // Your pattern here
};
```

## Safety Considerations

1. **Legal Authorization**: Only test devices you own or have written permission to test
2. **Responsible Disclosure**: Report vulnerabilities responsibly to manufacturers
3. **Testing Environment**: Use isolated testing environments when possible
4. **Rate Limiting**: Implement delays between tests to avoid overwhelming devices
5. **Logging**: Keep detailed logs of all testing activities

## Troubleshooting

### Connection Issues
- Ensure target device is in range (< 10 meters)
- Check if device is advertising
- Try different scan modes
- Reset ESP32-S3 if connections fail repeatedly

### Memory Issues
- Use `clear devices` to free memory
- Reduce scan duration for dense BLE environments
- Limit concurrent connections

### Upload Problems
- Check USB cable and connection
- Put ESP32-S3 in download mode (hold BOOT while pressing RESET)
- Verify correct board selection in IDE

## Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Test thoroughly
4. Submit a pull request

## Disclaimer

This tool is provided for educational and authorized security testing purposes only. The authors are not responsible for misuse or damage caused by this tool. Always obtain proper authorization before testing any device.

## License

MIT License - See LICENSE file for details

## Acknowledgments

- NimBLE-Arduino library
- ESP32 community
- BLE security research community

## Contact

For security issues, please use responsible disclosure practices.

---

**Remember**: With great power comes great responsibility. Use this tool ethically and legally.