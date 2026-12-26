#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <iomanip>

uint16_t read16(const std::vector<uint8_t>& rom, uint16_t pos) {
    return (rom[pos + 1] << 8) | rom[pos];
    }

int main() { 
    std::ifstream RomFile("cpu_instrs.gb", std::ios::binary);
    if (!RomFile) {
        std::cerr << "Failed to open the ROM file." << std::endl;
        return 1;
    }
    RomFile.seekg(0, std::ios::end);
    std::streamsize FileSize = RomFile.tellg();
    std::cout << "ROM file size: " << FileSize << " bytes" << std::endl;

    RomFile.seekg(0, std::ios::beg);
    std::vector<uint8_t> rom(FileSize, 0x00);
    if (RomFile.read(reinterpret_cast<char*>(rom.data()), FileSize)) {
        std::cout << "Successfully read the ROM file into the rom vector." << std::endl;
    } else {
        std::cerr << "Failed to read the ROM file." << std::endl;
        return 1;
    }

    for (int i = 0x134; i <= 0x143; i++) {
        if (rom[i] == 0) break;      // hit a zero, so the title is over
        std::cout << (char)rom[i];    // this byte, as a char
    }

    std::cout << "\n"; 

    for (int i = 0x100; i <= 0x103; i++) {
        std::cout << std::hex << (int)rom[i] << " ";
    }

    std::cout << "\n"; 

    uint16_t pc = 0x100;

    std::ofstream out("out.cpp");
    out << "#include <cstdint>\n";
    out << "uint8_t a = 0;\n";
    out << "uint16_t sp = 0;\n";
    out << "uint8_t h = 0;\n";
    out << "uint8_t l = 0;\n";
    out << "uint8_t mem[0x10000];\n";
    out << "int main() {\n";

    while (true) {
        if (rom[pc] == 0x00) {
            std::cout << "NOP\n";
            pc += 1;
        } else if (rom[pc] == 0xC3) {
            uint16_t address = read16(rom, pc + 1);
            std::cout << "JP " << "0x";
            std::cout << std::setfill('0') << std::setw(4) << address << "\n";
            pc = address;
        } else if (rom[pc] == 0xF3) {
            std::cout << "DI\n";
            pc += 1;
        } else if (rom[pc] == 0x31) {
            uint16_t address = read16(rom, pc + 1);
            std::cout << "LD SP, " << "0x";
            std::cout << std::setfill('0') << std::setw(4) << address << "\n";
            out << "sp = 0x" << std::setfill('0') << std::setw(4) << std::hex << address << ";\n";
            pc += 3;
        } else if (rom[pc] == 0xea) {
            uint16_t address = read16(rom, pc + 1);
            std::cout << "LD [0x" << std::setfill('0') << std::setw(4) << address << "], A\n";
            out << "mem[0x" << std::setfill('0') << std::setw(4) << std::hex << address << "] = a;\n";
            pc += 3;
        } else if (rom[pc] == 0x3e) {
            uint8_t value = rom[pc + 1];
            std::cout << "LD A, " << "0x";
            std::cout << std::setfill('0') << std::setw(2) << std::hex << (int)value << "\n";
            out << "a = 0x" << std::setfill('0') << std::setw(2) << std::hex << (int)value << ";\n";
            pc += 2;
        } else if (rom[pc] == 0xe0) {
            uint16_t value = 0xFF00 + rom[pc + 1];
            std::cout << "LDH [0x" << std::setfill('0') << std::setw(4) << (int)value << "], A\n";
            out << "mem[0x" << std::setfill('0') << std::setw(4) << std::hex << (int)value << "] = a;\n";
            pc += 2;
        } else if (rom[pc] == 0x21) {
            uint16_t address = read16(rom, pc + 1);
            std::cout << "LD HL, " << "0x";
            std::cout << std::setfill('0') << std::setw(4) << address << "\n";
            out << "h = 0x" << std::setfill('0') << std::setw(2) << std::hex << (address >> 8) << ";\n";
            out << "l = 0x" << std::setfill('0') << std::setw(2) << std::hex << (address & 0xFF) << ";\n";
            pc += 3;
        } else if (rom[pc] == 0xcd) {
            uint16_t address = read16(rom, pc + 1);
            std::cout << "CALL " << "0x";
            std::cout << std::setfill('0') << std::setw(4) << address;
            uint16_t returnAddress = pc + 3;
            std::cout << ", return to 0x" << std::setfill('0') << std::setw(4) << returnAddress << "\n";
            pc = address;
        } else if (rom[pc] == 0x7d) {
            std::cout << "LD A, L\n";
            out << "a = l;\n";
            pc += 1;
        } else {
            std::cout << "Unknown instruction: 0x" << std::hex << (int)rom[pc] << "\n";
            break;
        }
    }
    out << "    return 0;\n";
    out << "}\n";

    return 0;
}