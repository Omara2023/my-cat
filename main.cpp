#include <iostream>
#include <fstream>
#include <string>

void dumpStream(std::istream& in) {
    std::cout << in.rdbuf() << std::endl;
}

int main(int argc, char **argv) {
    if (argc == 1) {
        dumpStream(std::cin);
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-") {
            dumpStream(std::cin);
        } else {
            std::ifstream inFile(argv[i], std::ios::binary);
            if (!inFile) {
                std::cerr << "Error cannot open '" << argv[i] << std::endl;
                continue;
            }
            dumpStream(inFile);
        }
    } 
}