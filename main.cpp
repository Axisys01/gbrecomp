#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>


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
        std::cout << std::hex << (int)rom[i] << "\n";
    }

    std::cout << "\n"; 
    return 0;
}