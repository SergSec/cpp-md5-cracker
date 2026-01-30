#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <openssl/md5.h>
#include <chrono>

std::string md5_to_string(unsigned char* digest) {
    std::stringstream ss;
    for(int i = 0; i < MD5_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)digest[i];
    }
    return ss.str();
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Uso: ./cracker <hash_objetivo> <diccionario.txt>" << std::endl;
        return 1;
    }

    std::string targetHash = argv[1];
    std::string wordlistPath = argv[2];
    
    std::ifstream file(wordlistPath);
    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el diccionario." << std::endl;
        return 1;
    }

    std::string password;
    bool found = false;
    int count = 0; // Contador de intentos

    std::cout << "Iniciando crackeo de: " << targetHash << "..." << std::endl;

    // Marcamos el inicio del tiempo
    auto start = std::chrono::high_resolution_clock::now();

    while (std::getline(file, password)) {
        if (!password.empty() && password.back() == '\r') password.pop_back();

        unsigned char digest[MD5_DIGEST_LENGTH];
        MD5((unsigned char*)password.c_str(), password.length(), digest);
        
        std::string currentHash = md5_to_string(digest);
        count++; // Incrementamos el contador por cada palabra probada

        if (currentHash == targetHash) {
            auto end = std::chrono::high_resolution_clock::now(); // Fin del tiempo
            std::chrono::duration<double> duration = end - start;

            std::cout << "\n ENCONTRADO" << std::endl;
            std::cout << " Contraseña: " << password << std::endl;
            std::cout << " Intentos: " << count << std::endl;
            std::cout << " Tiempo: " << duration.count() << " segundos" << std::endl;
            std::cout << " Velocidad: " << count / duration.count() << " hashes/seg" << std::endl;
            
            found = true;
            break;
        }
    }

    if (!found) {
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::cout << "\n[-] No se encontró tras " << count << " intentos." << std::endl;
        std::cout << "[*] Tiempo total: " << duration.count() << " segundos" << std::endl;
    }

    file.close();
    return 0;
}
