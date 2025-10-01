#include "lexer/token.h"
#include "utils/string_utils.h"
#include <sstream>

namespace SimpleCompiler {

Token::Token(TokenType type, const String& value, const SourceLocation& location)
    : m_type(type), m_value(value), m_location(location), m_literal(std::monostate{}) {
}

Token::Token(TokenType type, const String& value, const SourceLocation& location, const Value& literal)
    : m_type(type), m_value(value), m_location(location), m_literal(literal) {
}

bool Token::isLiteral() const {
    return m_type == TokenType::INTEGER_LITERAL ||
           m_type == TokenType::FLOAT_LITERAL ||
           m_type == TokenType::STRING_LITERAL ||
           m_type == TokenType::BOOLEAN_LITERAL ||
           m_type == TokenType::NULL_LITERAL;
}

bool Token::isOperator() const {
    return m_type >= TokenType::PLUS && m_type <= TokenType::MODULO_ASSIGN;
}

bool Token::isKeyword() const {
    return m_type >= TokenType::KEYWORD_FUNCTION && m_type <= TokenType::KEYWORD_FROM;
}

bool Token::isIdentifier() const {
    return m_type == TokenType::IDENTIFIER;
}

bool Token::isDelimiter() const {
    return m_type >= TokenType::LEFT_PAREN && m_type <= TokenType::ARROW;
}

String Token::toString() const {
    std::ostringstream oss;
    oss << "Token(" << getTypeString() << ", \"" << m_value << "\", " << m_location.toString() << ")";
    return oss.str();
}

String Token::getTypeString() const {
    return tokenTypeToString(m_type);
}

bool Token::operator==(const Token& other) const {
    return m_type == other.m_type && m_value == other.m_value;
}

bool Token::operator!=(const Token& other) const {
    return !(*this == other);
}

// Token factory functions
Token createIntegerToken(const String& value, const SourceLocation& location) {
    int64_t intValue = std::stoll(value);
    return Token(TokenType::INTEGER_LITERAL, value, location, Value(intValue));
}

Token createFloatToken(const String& value, const SourceLocation& location) {
    double floatValue = std::stod(value);
    return Token(TokenType::FLOAT_LITERAL, value, location, Value(floatValue));
}

Token createStringToken(const String& value, const SourceLocation& location) {
    // Remove quotes from string literal
    String stringValue = value.substr(1, value.length() - 2);
    return Token(TokenType::STRING_LITERAL, value, location, Value(stringValue));
}

Token createBooleanToken(const String& value, const SourceLocation& location) {
    bool boolValue = (value == "true");
    return Token(TokenType::BOOLEAN_LITERAL, value, location, Value(boolValue));
}

Token createIdentifierToken(const String& value, const SourceLocation& location) {
    return Token(TokenType::IDENTIFIER, value, location);
}

Token createKeywordToken(TokenType type, const String& value, const SourceLocation& location) {
    return Token(type, value, location);
}

Token createOperatorToken(TokenType type, const String& value, const SourceLocation& location) {
    return Token(type, value, location);
}

Token createDelimiterToken(TokenType type, const String& value, const SourceLocation& location) {
    return Token(type, value, location);
}

Token createEOFToken(const SourceLocation& location) {
    return Token(TokenType::EOF_TOKEN, "", location);
}

// Token utilities
bool isKeyword(const String& value) {
    static const std::unordered_map<String, TokenType> keywords = {
        {"function", TokenType::KEYWORD_FUNCTION},
        {"var", TokenType::KEYWORD_VAR},
        {"let", TokenType::KEYWORD_LET},
        {"const", TokenType::KEYWORD_CONST},
        {"if", TokenType::KEYWORD_IF},
        {"else", TokenType::KEYWORD_ELSE},
        {"while", TokenType::KEYWORD_WHILE},
        {"for", TokenType::KEYWORD_FOR},
        {"return", TokenType::KEYWORD_RETURN},
        {"break", TokenType::KEYWORD_BREAK},
        {"continue", TokenType::KEYWORD_CONTINUE},
        {"true", TokenType::KEYWORD_TRUE},
        {"false", TokenType::KEYWORD_FALSE},
        {"null", TokenType::KEYWORD_NULL},
        {"type", TokenType::KEYWORD_TYPE},
        {"class", TokenType::KEYWORD_CLASS},
        {"interface", TokenType::KEYWORD_INTERFACE},
        {"extends", TokenType::KEYWORD_EXTENDS},
        {"implements", TokenType::KEYWORD_IMPLEMENTS},
        {"public", TokenType::KEYWORD_PUBLIC},
        {"private", TokenType::KEYWORD_PRIVATE},
        {"protected", TokenType::KEYWORD_PROTECTED},
        {"static", TokenType::KEYWORD_STATIC},
        {"abstract", TokenType::KEYWORD_ABSTRACT},
        {"final", TokenType::KEYWORD_FINAL},
        {"import", TokenType::KEYWORD_IMPORT},
        {"export", TokenType::KEYWORD_EXPORT},
        {"as", TokenType::KEYWORD_AS},
        {"from", TokenType::KEYWORD_FROM}
    };
    
    return keywords.find(value) != keywords.end();
}

TokenType keywordToTokenType(const String& keyword) {
    static const std::unordered_map<String, TokenType> keywordMap = {
        {"function", TokenType::KEYWORD_FUNCTION},
        {"var", TokenType::KEYWORD_VAR},
        {"let", TokenType::KEYWORD_LET},
        {"const", TokenType::KEYWORD_CONST},
        {"if", TokenType::KEYWORD_IF},
        {"else", TokenType::KEYWORD_ELSE},
        {"while", TokenType::KEYWORD_WHILE},
        {"for", TokenType::KEYWORD_FOR},
        {"return", TokenType::KEYWORD_RETURN},
        {"break", TokenType::KEYWORD_BREAK},
        {"continue", TokenType::KEYWORD_CONTINUE},
        {"true", TokenType::KEYWORD_TRUE},
        {"false", TokenType::KEYWORD_FALSE},
        {"null", TokenType::KEYWORD_NULL},
        {"type", TokenType::KEYWORD_TYPE},
        {"class", TokenType::KEYWORD_CLASS},
        {"interface", TokenType::KEYWORD_INTERFACE},
        {"extends", TokenType::KEYWORD_EXTENDS},
        {"implements", TokenType::KEYWORD_IMPLEMENTS},
        {"public", TokenType::KEYWORD_PUBLIC},
        {"private", TokenType::KEYWORD_PRIVATE},
        {"protected", TokenType::KEYWORD_PROTECTED},
        {"static", TokenType::KEYWORD_STATIC},
        {"abstract", TokenType::KEYWORD_ABSTRACT},
        {"final", TokenType::KEYWORD_FINAL},
        {"import", TokenType::KEYWORD_IMPORT},
        {"export", TokenType::KEYWORD_EXPORT},
        {"as", TokenType::KEYWORD_AS},
        {"from", TokenType::KEYWORD_FROM}
    };
    
    auto it = keywordMap.find(keyword);
    return (it != keywordMap.end()) ? it->second : TokenType::UNKNOWN;
}

String tokenTypeToKeyword(TokenType type) {
    static const std::unordered_map<TokenType, String> typeMap = {
        {TokenType::KEYWORD_FUNCTION, "function"},
        {TokenType::KEYWORD_VAR, "var"},
        {TokenType::KEYWORD_LET, "let"},
        {TokenType::KEYWORD_CONST, "const"},
        {TokenType::KEYWORD_IF, "if"},
        {TokenType::KEYWORD_ELSE, "else"},
        {TokenType::KEYWORD_WHILE, "while"},
        {TokenType::KEYWORD_FOR, "for"},
        {TokenType::KEYWORD_RETURN, "return"},
        {TokenType::KEYWORD_BREAK, "break"},
        {TokenType::KEYWORD_CONTINUE, "continue"},
        {TokenType::KEYWORD_TRUE, "true"},
        {TokenType::KEYWORD_FALSE, "false"},
        {TokenType::KEYWORD_NULL, "null"},
        {TokenType::KEYWORD_TYPE, "type"},
        {TokenType::KEYWORD_CLASS, "class"},
        {TokenType::KEYWORD_INTERFACE, "interface"},
        {TokenType::KEYWORD_EXTENDS, "extends"},
        {TokenType::KEYWORD_IMPLEMENTS, "implements"},
        {TokenType::KEYWORD_PUBLIC, "public"},
        {TokenType::KEYWORD_PRIVATE, "private"},
        {TokenType::KEYWORD_PROTECTED, "protected"},
        {TokenType::KEYWORD_STATIC, "static"},
        {TokenType::KEYWORD_ABSTRACT, "abstract"},
        {TokenType::KEYWORD_FINAL, "final"},
        {TokenType::KEYWORD_IMPORT, "import"},
        {TokenType::KEYWORD_EXPORT, "export"},
        {TokenType::KEYWORD_AS, "as"},
        {TokenType::KEYWORD_FROM, "from"}
    };
    
    auto it = typeMap.find(type);
    return (it != typeMap.end()) ? it->second : "";
}

bool isOperator(TokenType type) {
    return type >= TokenType::PLUS && type <= TokenType::MODULO_ASSIGN;
}

bool isDelimiter(TokenType type) {
    return type >= TokenType::LEFT_PAREN && type <= TokenType::ARROW;
}

bool isLiteral(TokenType type) {
    return type == TokenType::INTEGER_LITERAL ||
           type == TokenType::FLOAT_LITERAL ||
           type == TokenType::STRING_LITERAL ||
           type == TokenType::BOOLEAN_LITERAL ||
           type == TokenType::NULL_LITERAL;
}

} // namespace SimpleCompiler
