#pragma once

#include "types.h"
#include <string>
#include <variant>

namespace SimpleCompiler {

class Token {
public:
    Token(TokenType type, const String& value, const SourceLocation& location);
    Token(TokenType type, const String& value, const SourceLocation& location, const Value& literal);
    
    // Getters
    TokenType getType() const { return m_type; }
    const String& getValue() const { return m_value; }
    const SourceLocation& getLocation() const { return m_location; }
    const Value& getLiteral() const { return m_literal; }
    
    // Type checking
    bool isType(TokenType type) const { return m_type == type; }
    bool isLiteral() const;
    bool isOperator() const;
    bool isKeyword() const;
    bool isIdentifier() const;
    bool isDelimiter() const;
    
    // Value extraction
    template<typename T>
    T getLiteralValue() const {
        return std::get<T>(m_literal);
    }
    
    bool hasLiteral() const { return !std::holds_alternative<std::monostate>(m_literal); }
    
    // String representation
    String toString() const;
    String getTypeString() const;
    
    // Comparison
    bool operator==(const Token& other) const;
    bool operator!=(const Token& other) const;

private:
    TokenType m_type;
    String m_value;
    SourceLocation m_location;
    Value m_literal;
};

// Token factory functions
Token createIntegerToken(const String& value, const SourceLocation& location);
Token createFloatToken(const String& value, const SourceLocation& location);
Token createStringToken(const String& value, const SourceLocation& location);
Token createBooleanToken(const String& value, const SourceLocation& location);
Token createIdentifierToken(const String& value, const SourceLocation& location);
Token createKeywordToken(TokenType type, const String& value, const SourceLocation& location);
Token createOperatorToken(TokenType type, const String& value, const SourceLocation& location);
Token createDelimiterToken(TokenType type, const String& value, const SourceLocation& location);
Token createEOFToken(const SourceLocation& location);

// Token utilities
bool isKeyword(const String& value);
TokenType keywordToTokenType(const String& keyword);
String tokenTypeToKeyword(TokenType type);
bool isOperator(TokenType type);
bool isDelimiter(TokenType type);
bool isLiteral(TokenType type);

} // namespace SimpleCompiler
