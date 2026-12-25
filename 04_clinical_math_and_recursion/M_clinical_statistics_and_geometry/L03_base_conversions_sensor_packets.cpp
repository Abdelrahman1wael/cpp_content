// J03. Number Base Conversions - Wearable Sensor Packet Encoding
// CerebraCare Context: Convert between decimal, binary, octal, and hexadecimal
//   when decoding raw EMG/IMU wearable sensor telemetry packets.
// Concepts: Base-2/8/10/16 conversions, positional notation, std::bitset
// Target Complexity: O(log N) per conversion

#include <algorithm>
#include <iostream>
#include <string>

std::string decimalToBase(int n, int base) {
    if (n == 0) return "0";
    const std::string digits = "0123456789ABCDEF";
    std::string out;
    while (n > 0) {
        out.push_back(digits[n % base]);
        n /= base;
    }
    std::reverse(out.begin(), out.end());
    return out;
}

int baseToDecimal(const std::string& s, int base) {
    int val = 0;
    for (char c : s) {
        int d = (c >= '0' && c <= '9') ? (c - '0') : (std::toupper(c) - 'A' + 10);
        val = val * base + d;
    }
    return val;
}

int main() {
    int sensorStatusByte = 42; // Example wearable IMU status byte
    std::cout << "=== CerebraCare Sensor Packet Encoding ===\n";
    std::cout << "Decimal     : " << sensorStatusByte << "\n";
    std::cout << "Binary (b2) : " << decimalToBase(sensorStatusByte, 2) << "\n";
    std::cout << "Octal  (b8) : " << decimalToBase(sensorStatusByte, 8) << "\n";
    std::cout << "Hex   (b16) : 0x" << decimalToBase(sensorStatusByte, 16) << "\n";

    std::cout << "Decode 0x2A -> " << baseToDecimal("2A", 16) << "\n";
    std::cout << "Decode 101010 -> " << baseToDecimal("101010", 2) << "\n";
    return 0;
}
