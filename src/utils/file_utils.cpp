#include "utils/file_utils.h"
#include <fstream>
#include <filesystem>

namespace SimpleCompiler {

String FileUtils::readTextFile(const String& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filepath);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return buffer.str();
}

std::vector<unsigned char> FileUtils::readBinaryFile(const String& filepath) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open binary file: " + filepath);
    }
    
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<unsigned char> data(size);
    file.read(reinterpret_cast<char*>(data.data()), size);
    file.close();
    
    return data;
}

bool FileUtils::writeTextFile(const String& filepath, const String& content) {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        return false;
    }
    
    file << content;
    file.close();
    
    return true;
}

bool FileUtils::fileExists(const String& filepath) {
    return std::filesystem::exists(filepath) && std::filesystem::is_regular_file(filepath);
}

String FileUtils::getDirectory(const String& filepath) {
    std::filesystem::path path(filepath);
    return path.parent_path().string();
}

String FileUtils::getFilename(const String& filepath) {
    std::filesystem::path path(filepath);
    return path.filename().string();
}

String FileUtils::getExtension(const String& filepath) {
    std::filesystem::path path(filepath);
    return path.extension().string();
}

} // namespace SimpleCompiler
