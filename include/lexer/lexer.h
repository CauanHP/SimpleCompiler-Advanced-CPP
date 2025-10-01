#pragma once

#include "lexer/token.h"
#include "types.h"
#include <string>
#include <vector>
#include <memory>

namespace SimpleCompiler {

class Lexer {
public:
    explicit Lexer(const String& source, const String& filename = "");
    ~Lexer() = default;
    
    // Main lexing methods
    std::vector<Token> tokenize();
    Token nextToken();
    Token peekToken(size_t offset = 0);
    bool hasMoreTokens() const;
    
    // State management
    void reset();
    size_t getPosition() const { return m_position; }
    size_t getLine() const { return m_line; }
    size_t getColumn() const { return m_column; }
    
    // Error handling
    const std::vector<String>& getErrors() const { return m_errors; }
    bool hasErrors() const { return !m_errors.empty(); }
    void clearErrors() { m_errors.clear(); }
    
    // Source information
    const String& getSource() const { return m_source; }
    const String& getFilename() const { return m_filename; }
    size_t getSourceLength() const { return m_source.length(); }

private:
    String m_source;
    String m_filename;
    size_t m_position;
    size_t m_line;
    size_t m_column;
    std::vector<String> m_errors;
    
    // Token buffer for lookahead
    std::vector<Token> m_tokenBuffer;
    size_t m_bufferPosition;
    
    // Character operations
    char currentChar() const;
    char peekChar(size_t offset = 1) const;
    void advance(size_t count = 1);
    void skipWhitespace();
    void skipComment();
    
    // Token recognition
    Token readNumber();
    Token readString();
    Token readIdentifier();
    Token readOperator();
    Token readDelimiter();
    
    // Helper methods
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
    bool isWhitespace(char c) const;
    bool isNewline(char c) const;
    bool isOperatorChar(char c) const;
    bool isDelimiterChar(char c) const;
    
    // Error reporting
    void reportError(const String& message);
    void reportError(const String& message, const SourceLocation& location);
    
    // Source location management
    SourceLocation getCurrentLocation() const;
    void updateLocation(char c);
    
    // Token buffer management
    void fillBuffer(size_t count);
    void clearBuffer();
};

} // namespace SimpleCompiler
