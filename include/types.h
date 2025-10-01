#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <variant>
#include <optional>
#include <functional>

namespace SimpleCompiler {

// Forward declarations
class Token;
class ASTNode;
class Symbol;
class VirtualMachine;

// Basic types
using String = std::string;
using Position = size_t;
using LineNumber = size_t;
using ColumnNumber = size_t;

// Source location information
struct SourceLocation {
    String filename;
    LineNumber line;
    ColumnNumber column;
    Position position;
    
    SourceLocation() : line(1), column(1), position(0) {}
    SourceLocation(const String& file, LineNumber l, ColumnNumber c, Position p)
        : filename(file), line(l), column(c), position(p) {}
    
    String toString() const {
        return filename + ":" + std::to_string(line) + ":" + std::to_string(column);
    }
};

// Token types
enum class TokenType {
    // Literals
    INTEGER_LITERAL,
    FLOAT_LITERAL,
    STRING_LITERAL,
    BOOLEAN_LITERAL,
    NULL_LITERAL,
    
    // Identifiers
    IDENTIFIER,
    
    // Keywords
    KEYWORD_FUNCTION,
    KEYWORD_VAR,
    KEYWORD_LET,
    KEYWORD_CONST,
    KEYWORD_IF,
    KEYWORD_ELSE,
    KEYWORD_WHILE,
    KEYWORD_FOR,
    KEYWORD_RETURN,
    KEYWORD_BREAK,
    KEYWORD_CONTINUE,
    KEYWORD_TRUE,
    KEYWORD_FALSE,
    KEYWORD_NULL,
    KEYWORD_TYPE,
    KEYWORD_CLASS,
    KEYWORD_INTERFACE,
    KEYWORD_EXTENDS,
    KEYWORD_IMPLEMENTS,
    KEYWORD_PUBLIC,
    KEYWORD_PRIVATE,
    KEYWORD_PROTECTED,
    KEYWORD_STATIC,
    KEYWORD_ABSTRACT,
    KEYWORD_FINAL,
    KEYWORD_IMPORT,
    KEYWORD_EXPORT,
    KEYWORD_AS,
    KEYWORD_FROM,
    
    // Operators
    PLUS,                    // +
    MINUS,                   // -
    MULTIPLY,                // *
    DIVIDE,                  // /
    MODULO,                  // %
    ASSIGN,                  // =
    EQUALS,                  // ==
    NOT_EQUALS,              // !=
    LESS_THAN,               // <
    GREATER_THAN,            // >
    LESS_EQUAL,              // <=
    GREATER_EQUAL,           // >=
    LOGICAL_AND,             // &&
    LOGICAL_OR,              // ||
    LOGICAL_NOT,             // !
    BITWISE_AND,             // &
    BITWISE_OR,              // |
    BITWISE_XOR,             // ^
    BITWISE_NOT,             // ~
    LEFT_SHIFT,              // <<
    RIGHT_SHIFT,             // >>
    INCREMENT,               // ++
    DECREMENT,               // --
    PLUS_ASSIGN,             // +=
    MINUS_ASSIGN,            // -=
    MULTIPLY_ASSIGN,         // *=
    DIVIDE_ASSIGN,           // /=
    MODULO_ASSIGN,           // %=
    
    // Delimiters
    LEFT_PAREN,              // (
    RIGHT_PAREN,             // )
    LEFT_BRACKET,            // [
    RIGHT_BRACKET,           // ]
    LEFT_BRACE,              // {
    RIGHT_BRACE,             // }
    SEMICOLON,               // ;
    COMMA,                   // ,
    DOT,                     // .
    COLON,                   // :
    QUESTION_MARK,           // ?
    ARROW,                   // =>
    
    // Special
    NEWLINE,
    WHITESPACE,
    COMMENT,
    EOF_TOKEN,
    UNKNOWN
};

// Data types
enum class DataType {
    VOID,
    INTEGER,
    FLOAT,
    BOOLEAN,
    STRING,
    ARRAY,
    OBJECT,
    FUNCTION,
    CLASS,
    INTERFACE,
    UNKNOWN
};

// Value types for runtime
using Value = std::variant<
    std::monostate,          // null/void
    int64_t,                 // integer
    double,                  // float
    bool,                    // boolean
    String,                  // string
    std::vector<Value>,      // array
    std::unordered_map<String, Value> // object
>;

// AST Node types
enum class ASTNodeType {
    PROGRAM,
    FUNCTION_DECLARATION,
    VARIABLE_DECLARATION,
    ASSIGNMENT,
    BINARY_EXPRESSION,
    UNARY_EXPRESSION,
    LITERAL,
    IDENTIFIER,
    FUNCTION_CALL,
    BLOCK_STATEMENT,
    IF_STATEMENT,
    WHILE_STATEMENT,
    FOR_STATEMENT,
    RETURN_STATEMENT,
    BREAK_STATEMENT,
    CONTINUE_STATEMENT,
    EXPRESSION_STATEMENT,
    ARRAY_ACCESS,
    MEMBER_ACCESS,
    TYPE_CAST,
    CONDITIONAL_EXPRESSION,
    ARRAY_LITERAL,
    OBJECT_LITERAL,
    CLASS_DECLARATION,
    INTERFACE_DECLARATION,
    IMPORT_STATEMENT,
    EXPORT_STATEMENT
};

// Operator precedence
enum class OperatorPrecedence {
    LOWEST = 0,
    ASSIGNMENT = 1,
    CONDITIONAL = 2,
    LOGICAL_OR = 3,
    LOGICAL_AND = 4,
    EQUALITY = 5,
    RELATIONAL = 6,
    BITWISE_OR = 7,
    BITWISE_XOR = 8,
    BITWISE_AND = 9,
    SHIFT = 10,
    ADDITIVE = 11,
    MULTIPLICATIVE = 12,
    UNARY = 13,
    POSTFIX = 14,
    CALL = 15,
    MEMBER = 16,
    PRIMARY = 17
};

// Symbol types
enum class SymbolType {
    VARIABLE,
    FUNCTION,
    CLASS,
    INTERFACE,
    PARAMETER,
    LOCAL_VARIABLE,
    GLOBAL_VARIABLE,
    CONSTANT,
    TYPE_ALIAS
};

// Scope types
enum class ScopeType {
    GLOBAL,
    FUNCTION,
    BLOCK,
    CLASS,
    INTERFACE
};

// Error types
enum class ErrorType {
    LEXICAL_ERROR,
    SYNTAX_ERROR,
    SEMANTIC_ERROR,
    TYPE_ERROR,
    RUNTIME_ERROR,
    WARNING
};

// Error severity
enum class ErrorSeverity {
    INFO,
    WARNING,
    ERROR,
    FATAL
};

// Compilation phases
enum class CompilationPhase {
    LEXICAL_ANALYSIS,
    SYNTAX_ANALYSIS,
    SEMANTIC_ANALYSIS,
    OPTIMIZATION,
    CODE_GENERATION,
    LINKING
};

// Target architectures
enum class TargetArchitecture {
    X86_64,
    ARM64,
    WASM,
    BYTECODE
};

// Optimization levels
enum class OptimizationLevel {
    NONE = 0,
    BASIC = 1,
    STANDARD = 2,
    AGGRESSIVE = 3
};

// Compiler configuration
struct CompilerConfig {
    String inputFile;
    String outputFile;
    TargetArchitecture target = TargetArchitecture::BYTECODE;
    OptimizationLevel optimization = OptimizationLevel::STANDARD;
    bool debugInfo = false;
    bool warnings = true;
    bool verbose = false;
    bool colorOutput = true;
    std::vector<String> includePaths;
    std::vector<String> libraryPaths;
    std::unordered_map<String, String> defines;
    
    CompilerConfig() = default;
};

// Compilation result
struct CompilationResult {
    bool success = false;
    std::vector<String> errors;
    std::vector<String> warnings;
    String output;
    size_t errorCount = 0;
    size_t warningCount = 0;
    double compilationTime = 0.0;
    
    void addError(const String& error) {
        errors.push_back(error);
        errorCount++;
    }
    
    void addWarning(const String& warning) {
        warnings.push_back(warning);
        warningCount++;
    }
    
    bool hasErrors() const { return errorCount > 0; }
    bool hasWarnings() const { return warningCount > 0; }
};

// Performance metrics
struct PerformanceMetrics {
    double lexerTime = 0.0;
    double parserTime = 0.0;
    double semanticTime = 0.0;
    double optimizationTime = 0.0;
    double codegenTime = 0.0;
    double totalTime = 0.0;
    size_t tokensGenerated = 0;
    size_t astNodesCreated = 0;
    size_t symbolsResolved = 0;
    size_t optimizationsApplied = 0;
};

// Utility functions
String tokenTypeToString(TokenType type);
String dataTypeToString(DataType type);
String astNodeTypeToString(ASTNodeType type);
String symbolTypeToString(SymbolType type);
String errorTypeToString(ErrorType type);
String targetArchitectureToString(TargetArchitecture arch);
String optimizationLevelToString(OptimizationLevel level);

// Type checking utilities
bool isNumericType(DataType type);
bool isIntegralType(DataType type);
bool isFloatingType(DataType type);
bool isBooleanType(DataType type);
bool isStringType(DataType type);
bool isArrayType(DataType type);
bool isObjectType(DataType type);
bool isFunctionType(DataType type);
bool isClassType(DataType type);
bool isInterfaceType(DataType type);

// Type conversion utilities
DataType promoteType(DataType left, DataType right);
bool canConvertType(DataType from, DataType to);
DataType getCommonType(DataType left, DataType right);

// Operator utilities
OperatorPrecedence getOperatorPrecedence(TokenType op);
bool isLeftAssociative(TokenType op);
bool isRightAssociative(TokenType op);
bool isUnaryOperator(TokenType op);
bool isBinaryOperator(TokenType op);
bool isAssignmentOperator(TokenType op);

// Value utilities
String valueToString(const Value& value);
DataType valueToDataType(const Value& value);
Value defaultValueForType(DataType type);
bool valuesEqual(const Value& left, const Value& right);

} // namespace SimpleCompiler
