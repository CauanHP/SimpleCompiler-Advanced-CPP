#pragma once

#include "types.h"

namespace SimpleCompiler {

class FileUtils {
public:
    static String readTextFile(const String& filepath);
    static std::vector<unsigned char> readBinaryFile(const String& filepath);
    static bool writeTextFile(const String& filepath, const String& content);
    static bool fileExists(const String& filepath);
    static String getDirectory(const String& filepath);
    static String getFilename(const String& filepath);
    static String getExtension(const String& filepath);
};

} // namespace SimpleCompiler
