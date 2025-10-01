#pragma once

#include "types.h"
#include <string>
#include <vector>

namespace SimpleCompiler {

class StringUtils {
public:
    // String manipulation
    static String trim(const String& str);
    static String trimLeft(const String& str);
    static String trimRight(const String& str);
    static String toLowerCase(const String& str);
    static String toUpperCase(const String& str);
    
    // String splitting and joining
    static std::vector<String> split(const String& str, char delimiter);
    static std::vector<String> split(const String& str, const String& delimiter);
    static String join(const std::vector<String>& strings, const String& delimiter);
    
    // String checking
    static bool startsWith(const String& str, const String& prefix);
    static bool endsWith(const String& str, const String& suffix);
    static bool contains(const String& str, const String& substring);
    static bool isEmpty(const String& str);
    static bool isWhitespace(const String& str);
    
    // String replacement
    static String replace(const String& str, const String& from, const String& to);
    static String replaceAll(const String& str, const String& from, const String& to);
    
    // String formatting
    static String format(const String& format, ...);
    static String padLeft(const String& str, size_t width, char padChar = ' ');
    static String padRight(const String& str, size_t width, char padChar = ' ');
    
    // String conversion
    static String toString(int value);
    static String toString(int64_t value);
    static String toString(float value);
    static String toString(double value);
    static String toString(bool value);
    
    // Character utilities
    static bool isDigit(char c);
    static bool isAlpha(char c);
    static bool isAlphaNumeric(char c);
    static bool isWhitespace(char c);
    static bool isPrintable(char c);
    static bool isHexDigit(char c);
    static bool isOctalDigit(char c);
    static bool isBinaryDigit(char c);
    
    // String encoding
    static String escape(const String& str);
    static String unescape(const String& str);
    
    // Number parsing
    static bool isInteger(const String& str);
    static bool isFloat(const String& str);
    static bool isNumber(const String& str);
    static int64_t parseInteger(const String& str);
    static double parseFloat(const String& str);
};

} // namespace SimpleCompiler
