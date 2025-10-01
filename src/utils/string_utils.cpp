#include "utils/string_utils.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <cstdarg>
#include <stdexcept>

namespace SimpleCompiler {

String StringUtils::trim(const String& str) {
    return trimRight(trimLeft(str));
}

String StringUtils::trimLeft(const String& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    return (start == String::npos) ? "" : str.substr(start);
}

String StringUtils::trimRight(const String& str) {
    size_t end = str.find_last_not_of(" \t\n\r\f\v");
    return (end == String::npos) ? "" : str.substr(0, end + 1);
}

String StringUtils::toLowerCase(const String& str) {
    String result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

String StringUtils::toUpperCase(const String& str) {
    String result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::vector<String> StringUtils::split(const String& str, char delimiter) {
    std::vector<String> result;
    std::stringstream ss(str);
    String item;
    
    while (std::getline(ss, item, delimiter)) {
        result.push_back(item);
    }
    
    return result;
}

std::vector<String> StringUtils::split(const String& str, const String& delimiter) {
    std::vector<String> result;
    size_t start = 0;
    size_t end = str.find(delimiter);
    
    while (end != String::npos) {
        result.push_back(str.substr(start, end - start));
        start = end + delimiter.length();
        end = str.find(delimiter, start);
    }
    
    result.push_back(str.substr(start));
    return result;
}

String StringUtils::join(const std::vector<String>& strings, const String& delimiter) {
    if (strings.empty()) {
        return "";
    }
    
    String result = strings[0];
    for (size_t i = 1; i < strings.size(); ++i) {
        result += delimiter + strings[i];
    }
    
    return result;
}

bool StringUtils::startsWith(const String& str, const String& prefix) {
    return str.length() >= prefix.length() && 
           str.substr(0, prefix.length()) == prefix;
}

bool StringUtils::endsWith(const String& str, const String& suffix) {
    return str.length() >= suffix.length() && 
           str.substr(str.length() - suffix.length()) == suffix;
}

bool StringUtils::contains(const String& str, const String& substring) {
    return str.find(substring) != String::npos;
}

bool StringUtils::isEmpty(const String& str) {
    return str.empty();
}

bool StringUtils::isWhitespace(const String& str) {
    return std::all_of(str.begin(), str.end(), ::isspace);
}

String StringUtils::replace(const String& str, const String& from, const String& to) {
    String result = str;
    size_t pos = result.find(from);
    if (pos != String::npos) {
        result.replace(pos, from.length(), to);
    }
    return result;
}

String StringUtils::replaceAll(const String& str, const String& from, const String& to) {
    String result = str;
    size_t pos = 0;
    while ((pos = result.find(from, pos)) != String::npos) {
        result.replace(pos, from.length(), to);
        pos += to.length();
    }
    return result;
}

String StringUtils::format(const String& format, ...) {
    va_list args;
    va_start(args, format);
    
    // Get the size needed for the formatted string
    va_list argsCopy;
    va_copy(argsCopy, args);
    int size = vsnprintf(nullptr, 0, format.c_str(), argsCopy);
    va_end(argsCopy);
    
    if (size < 0) {
        va_end(args);
        return "";
    }
    
    // Create buffer and format the string
    String result(size + 1, '\0');
    vsnprintf(&result[0], size + 1, format.c_str(), args);
    va_end(args);
    
    // Remove null terminator
    result.resize(size);
    return result;
}

String StringUtils::padLeft(const String& str, size_t width, char padChar) {
    if (str.length() >= width) {
        return str;
    }
    return String(width - str.length(), padChar) + str;
}

String StringUtils::padRight(const String& str, size_t width, char padChar) {
    if (str.length() >= width) {
        return str;
    }
    return str + String(width - str.length(), padChar);
}

String StringUtils::toString(int value) {
    return std::to_string(value);
}

String StringUtils::toString(int64_t value) {
    return std::to_string(value);
}

String StringUtils::toString(float value) {
    return std::to_string(value);
}

String StringUtils::toString(double value) {
    return std::to_string(value);
}

String StringUtils::toString(bool value) {
    return value ? "true" : "false";
}

bool StringUtils::isDigit(char c) {
    return std::isdigit(c);
}

bool StringUtils::isAlpha(char c) {
    return std::isalpha(c);
}

bool StringUtils::isAlphaNumeric(char c) {
    return std::isalnum(c);
}

bool StringUtils::isWhitespace(char c) {
    return std::isspace(c);
}

bool StringUtils::isPrintable(char c) {
    return std::isprint(c);
}

bool StringUtils::isHexDigit(char c) {
    return std::isxdigit(c);
}

bool StringUtils::isOctalDigit(char c) {
    return c >= '0' && c <= '7';
}

bool StringUtils::isBinaryDigit(char c) {
    return c == '0' || c == '1';
}

String StringUtils::escape(const String& str) {
    String result;
    for (char c : str) {
        switch (c) {
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            case '\"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\0': result += "\\0"; break;
            default: result += c; break;
        }
    }
    return result;
}

String StringUtils::unescape(const String& str) {
    String result;
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case 'n': result += '\n'; ++i; break;
                case 'r': result += '\r'; ++i; break;
                case 't': result += '\t'; ++i; break;
                case '"': result += '"'; ++i; break;
                case '\\': result += '\\'; ++i; break;
                case '0': result += '\0'; ++i; break;
                default: result += str[i]; break;
            }
        } else {
            result += str[i];
        }
    }
    return result;
}

bool StringUtils::isInteger(const String& str) {
    if (str.empty()) return false;
    
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }
    
    if (start >= str.length()) return false;
    
    // Check for different number bases
    if (str.length() > start + 1) {
        if (str[start] == '0') {
            char next = str[start + 1];
            if (next == 'x' || next == 'X') {
                // Hexadecimal
                for (size_t i = start + 2; i < str.length(); ++i) {
                    if (!isHexDigit(str[i])) return false;
                }
                return true;
            } else if (next == 'b' || next == 'B') {
                // Binary
                for (size_t i = start + 2; i < str.length(); ++i) {
                    if (!isBinaryDigit(str[i])) return false;
                }
                return true;
            } else if (isOctalDigit(next)) {
                // Octal
                for (size_t i = start + 1; i < str.length(); ++i) {
                    if (!isOctalDigit(str[i])) return false;
                }
                return true;
            }
        }
    }
    
    // Decimal
    for (size_t i = start; i < str.length(); ++i) {
        if (!isDigit(str[i])) return false;
    }
    return true;
}

bool StringUtils::isFloat(const String& str) {
    if (str.empty()) return false;
    
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }
    
    if (start >= str.length()) return false;
    
    bool hasDot = false;
    bool hasDigit = false;
    
    for (size_t i = start; i < str.length(); ++i) {
        char c = str[i];
        if (c == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else if (isDigit(c)) {
            hasDigit = true;
        } else if (c == 'e' || c == 'E') {
            // Scientific notation
            if (!hasDigit) return false;
            if (i + 1 >= str.length()) return false;
            
            // Check exponent
            size_t expStart = i + 1;
            if (str[expStart] == '-' || str[expStart] == '+') {
                expStart++;
            }
            
            if (expStart >= str.length()) return false;
            
            for (size_t j = expStart; j < str.length(); ++j) {
                if (!isDigit(str[j])) return false;
            }
            return true;
        } else {
            return false;
        }
    }
    
    return hasDigit;
}

bool StringUtils::isNumber(const String& str) {
    return isInteger(str) || isFloat(str);
}

int64_t StringUtils::parseInteger(const String& str) {
    if (str.empty()) {
        throw std::invalid_argument("Empty string cannot be parsed as integer");
    }
    
    size_t start = 0;
    bool negative = false;
    
    if (str[0] == '-') {
        negative = true;
        start = 1;
    } else if (str[0] == '+') {
        start = 1;
    }
    
    if (start >= str.length()) {
        throw std::invalid_argument("Invalid integer format");
    }
    
    // Check for different number bases
    if (str.length() > start + 1 && str[start] == '0') {
        char next = str[start + 1];
        if (next == 'x' || next == 'X') {
            // Hexadecimal
            return std::stoll(str.substr(start + 2), nullptr, 16) * (negative ? -1 : 1);
        } else if (next == 'b' || next == 'B') {
            // Binary
            return std::stoll(str.substr(start + 2), nullptr, 2) * (negative ? -1 : 1);
        } else if (isOctalDigit(next)) {
            // Octal
            return std::stoll(str.substr(start + 1), nullptr, 8) * (negative ? -1 : 1);
        }
    }
    
    // Decimal
    return std::stoll(str) * (negative ? -1 : 1);
}

double StringUtils::parseFloat(const String& str) {
    if (str.empty()) {
        throw std::invalid_argument("Empty string cannot be parsed as float");
    }
    
    return std::stod(str);
}

} // namespace SimpleCompiler
