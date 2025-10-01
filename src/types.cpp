#include "types.h"
#include <unordered_map>

namespace SimpleCompiler {

// String conversion functions
String tokenTypeToString(TokenType type) {
    static const std::unordered_map<TokenType, String> typeMap = {
        {TokenType::INTEGER_LITERAL, "INTEGER_LITERAL"},
        {TokenType::FLOAT_LITERAL, "FLOAT_LITERAL"},
        {TokenType::STRING_LITERAL, "STRING_LITERAL"},
        {TokenType::BOOLEAN_LITERAL, "BOOLEAN_LITERAL"},
        {TokenType::NULL_LITERAL, "NULL_LITERAL"},
        {TokenType::IDENTIFIER, "IDENTIFIER"},
        {TokenType::KEYWORD_FUNCTION, "KEYWORD_FUNCTION"},
        {TokenType::KEYWORD_VAR, "KEYWORD_VAR"},
        {TokenType::KEYWORD_LET, "KEYWORD_LET"},
        {TokenType::KEYWORD_CONST, "KEYWORD_CONST"},
        {TokenType::KEYWORD_IF, "KEYWORD_IF"},
        {TokenType::KEYWORD_ELSE, "KEYWORD_ELSE"},
        {TokenType::KEYWORD_WHILE, "KEYWORD_WHILE"},
        {TokenType::KEYWORD_FOR, "KEYWORD_FOR"},
        {TokenType::KEYWORD_RETURN, "KEYWORD_RETURN"},
        {TokenType::KEYWORD_BREAK, "KEYWORD_BREAK"},
        {TokenType::KEYWORD_CONTINUE, "KEYWORD_CONTINUE"},
        {TokenType::KEYWORD_TRUE, "KEYWORD_TRUE"},
        {TokenType::KEYWORD_FALSE, "KEYWORD_FALSE"},
        {TokenType::KEYWORD_NULL, "KEYWORD_NULL"},
        {TokenType::PLUS, "PLUS"},
        {TokenType::MINUS, "MINUS"},
        {TokenType::MULTIPLY, "MULTIPLY"},
        {TokenType::DIVIDE, "DIVIDE"},
        {TokenType::MODULO, "MODULO"},
        {TokenType::ASSIGN, "ASSIGN"},
        {TokenType::EQUALS, "EQUALS"},
        {TokenType::NOT_EQUALS, "NOT_EQUALS"},
        {TokenType::LESS_THAN, "LESS_THAN"},
        {TokenType::GREATER_THAN, "GREATER_THAN"},
        {TokenType::LESS_EQUAL, "LESS_EQUAL"},
        {TokenType::GREATER_EQUAL, "GREATER_EQUAL"},
        {TokenType::LOGICAL_AND, "LOGICAL_AND"},
        {TokenType::LOGICAL_OR, "LOGICAL_OR"},
        {TokenType::LOGICAL_NOT, "LOGICAL_NOT"},
        {TokenType::LEFT_PAREN, "LEFT_PAREN"},
        {TokenType::RIGHT_PAREN, "RIGHT_PAREN"},
        {TokenType::LEFT_BRACKET, "LEFT_BRACKET"},
        {TokenType::RIGHT_BRACKET, "RIGHT_BRACKET"},
        {TokenType::LEFT_BRACE, "LEFT_BRACE"},
        {TokenType::RIGHT_BRACE, "RIGHT_BRACE"},
        {TokenType::SEMICOLON, "SEMICOLON"},
        {TokenType::COMMA, "COMMA"},
        {TokenType::DOT, "DOT"},
        {TokenType::COLON, "COLON"},
        {TokenType::NEWLINE, "NEWLINE"},
        {TokenType::WHITESPACE, "WHITESPACE"},
        {TokenType::COMMENT, "COMMENT"},
        {TokenType::EOF_TOKEN, "EOF_TOKEN"},
        {TokenType::UNKNOWN, "UNKNOWN"}
    };
    
    auto it = typeMap.find(type);
    return (it != typeMap.end()) ? it->second : "UNKNOWN";
}

String dataTypeToString(DataType type) {
    static const std::unordered_map<DataType, String> typeMap = {
        {DataType::VOID, "void"},
        {DataType::INTEGER, "int"},
        {DataType::FLOAT, "float"},
        {DataType::BOOLEAN, "bool"},
        {DataType::STRING, "string"},
        {DataType::ARRAY, "array"},
        {DataType::OBJECT, "object"},
        {DataType::FUNCTION, "function"},
        {DataType::CLASS, "class"},
        {DataType::INTERFACE, "interface"},
        {DataType::UNKNOWN, "unknown"}
    };
    
    auto it = typeMap.find(type);
    return (it != typeMap.end()) ? it->second : "unknown";
}

String astNodeTypeToString(ASTNodeType type) {
    static const std::unordered_map<ASTNodeType, String> typeMap = {
        {ASTNodeType::PROGRAM, "PROGRAM"},
        {ASTNodeType::FUNCTION_DECLARATION, "FUNCTION_DECLARATION"},
        {ASTNodeType::VARIABLE_DECLARATION, "VARIABLE_DECLARATION"},
        {ASTNodeType::ASSIGNMENT, "ASSIGNMENT"},
        {ASTNodeType::BINARY_EXPRESSION, "BINARY_EXPRESSION"},
        {ASTNodeType::UNARY_EXPRESSION, "UNARY_EXPRESSION"},
        {ASTNodeType::LITERAL, "LITERAL"},
        {ASTNodeType::IDENTIFIER, "IDENTIFIER"},
        {ASTNodeType::FUNCTION_CALL, "FUNCTION_CALL"},
        {ASTNodeType::BLOCK_STATEMENT, "BLOCK_STATEMENT"},
        {ASTNodeType::IF_STATEMENT, "IF_STATEMENT"},
        {ASTNodeType::WHILE_STATEMENT, "WHILE_STATEMENT"},
        {ASTNodeType::FOR_STATEMENT, "FOR_STATEMENT"},
        {ASTNodeType::RETURN_STATEMENT, "RETURN_STATEMENT"},
        {ASTNodeType::BREAK_STATEMENT, "BREAK_STATEMENT"},
        {ASTNodeType::CONTINUE_STATEMENT, "CONTINUE_STATEMENT"},
        {ASTNodeType::EXPRESSION_STATEMENT, "EXPRESSION_STATEMENT"}
    };
    
    auto it = typeMap.find(type);
    return (it != typeMap.end()) ? it->second : "UNKNOWN";
}

String symbolTypeToString(SymbolType type) {
    static const std::unordered_map<SymbolType, String> typeMap = {
        {SymbolType::VARIABLE, "VARIABLE"},
        {SymbolType::FUNCTION, "FUNCTION"},
        {SymbolType::CLASS, "CLASS"},
        {SymbolType::INTERFACE, "INTERFACE"},
        {SymbolType::PARAMETER, "PARAMETER"},
        {SymbolType::LOCAL_VARIABLE, "LOCAL_VARIABLE"},
        {SymbolType::GLOBAL_VARIABLE, "GLOBAL_VARIABLE"},
        {SymbolType::CONSTANT, "CONSTANT"},
        {SymbolType::TYPE_ALIAS, "TYPE_ALIAS"}
    };
    
    auto it = typeMap.find(type);
    return (it != typeMap.end()) ? it->second : "UNKNOWN";
}

String errorTypeToString(ErrorType type) {
    static const std::unordered_map<ErrorType, String> typeMap = {
        {ErrorType::LEXICAL_ERROR, "LEXICAL_ERROR"},
        {ErrorType::SYNTAX_ERROR, "SYNTAX_ERROR"},
        {ErrorType::SEMANTIC_ERROR, "SEMANTIC_ERROR"},
        {ErrorType::TYPE_ERROR, "TYPE_ERROR"},
        {ErrorType::RUNTIME_ERROR, "RUNTIME_ERROR"},
        {ErrorType::WARNING, "WARNING"}
    };
    
    auto it = typeMap.find(type);
    return (it != typeMap.end()) ? it->second : "UNKNOWN";
}

String targetArchitectureToString(TargetArchitecture arch) {
    static const std::unordered_map<TargetArchitecture, String> archMap = {
        {TargetArchitecture::X86_64, "x86_64"},
        {TargetArchitecture::ARM64, "arm64"},
        {TargetArchitecture::WASM, "wasm"},
        {TargetArchitecture::BYTECODE, "bytecode"}
    };
    
    auto it = archMap.find(arch);
    return (it != archMap.end()) ? it->second : "unknown";
}

String optimizationLevelToString(OptimizationLevel level) {
    static const std::unordered_map<OptimizationLevel, String> levelMap = {
        {OptimizationLevel::NONE, "none"},
        {OptimizationLevel::BASIC, "basic"},
        {OptimizationLevel::STANDARD, "standard"},
        {OptimizationLevel::AGGRESSIVE, "aggressive"}
    };
    
    auto it = levelMap.find(level);
    return (it != levelMap.end()) ? it->second : "unknown";
}

// Type checking utilities
bool isNumericType(DataType type) {
    return type == DataType::INTEGER || type == DataType::FLOAT;
}

bool isIntegralType(DataType type) {
    return type == DataType::INTEGER;
}

bool isFloatingType(DataType type) {
    return type == DataType::FLOAT;
}

bool isBooleanType(DataType type) {
    return type == DataType::BOOLEAN;
}

bool isStringType(DataType type) {
    return type == DataType::STRING;
}

bool isArrayType(DataType type) {
    return type == DataType::ARRAY;
}

bool isObjectType(DataType type) {
    return type == DataType::OBJECT;
}

bool isFunctionType(DataType type) {
    return type == DataType::FUNCTION;
}

bool isClassType(DataType type) {
    return type == DataType::CLASS;
}

bool isInterfaceType(DataType type) {
    return type == DataType::INTERFACE;
}

// Type conversion utilities
DataType promoteType(DataType left, DataType right) {
    if (left == right) return left;
    
    // Numeric promotion
    if (isNumericType(left) && isNumericType(right)) {
        if (left == DataType::FLOAT || right == DataType::FLOAT) {
            return DataType::FLOAT;
        }
        return DataType::INTEGER;
    }
    
    return DataType::UNKNOWN;
}

bool canConvertType(DataType from, DataType to) {
    if (from == to) return true;
    
    // Numeric conversions
    if (isNumericType(from) && isNumericType(to)) {
        return true;
    }
    
    // String conversions
    if (to == DataType::STRING) {
        return true; // Most types can be converted to string
    }
    
    return false;
}

DataType getCommonType(DataType left, DataType right) {
    return promoteType(left, right);
}

// Operator utilities
OperatorPrecedence getOperatorPrecedence(TokenType op) {
    static const std::unordered_map<TokenType, OperatorPrecedence> precedenceMap = {
        {TokenType::ASSIGN, OperatorPrecedence::ASSIGNMENT},
        {TokenType::QUESTION_MARK, OperatorPrecedence::CONDITIONAL},
        {TokenType::LOGICAL_OR, OperatorPrecedence::LOGICAL_OR},
        {TokenType::LOGICAL_AND, OperatorPrecedence::LOGICAL_AND},
        {TokenType::EQUALS, OperatorPrecedence::EQUALITY},
        {TokenType::NOT_EQUALS, OperatorPrecedence::EQUALITY},
        {TokenType::LESS_THAN, OperatorPrecedence::RELATIONAL},
        {TokenType::GREATER_THAN, OperatorPrecedence::RELATIONAL},
        {TokenType::LESS_EQUAL, OperatorPrecedence::RELATIONAL},
        {TokenType::GREATER_EQUAL, OperatorPrecedence::RELATIONAL},
        {TokenType::PLUS, OperatorPrecedence::ADDITIVE},
        {TokenType::MINUS, OperatorPrecedence::ADDITIVE},
        {TokenType::MULTIPLY, OperatorPrecedence::MULTIPLICATIVE},
        {TokenType::DIVIDE, OperatorPrecedence::MULTIPLICATIVE},
        {TokenType::MODULO, OperatorPrecedence::MULTIPLICATIVE},
        {TokenType::LOGICAL_NOT, OperatorPrecedence::UNARY},
        {TokenType::INCREMENT, OperatorPrecedence::UNARY},
        {TokenType::DECREMENT, OperatorPrecedence::UNARY},
        {TokenType::DOT, OperatorPrecedence::MEMBER},
        {TokenType::LEFT_BRACKET, OperatorPrecedence::CALL}
    };
    
    auto it = precedenceMap.find(op);
    return (it != precedenceMap.end()) ? it->second : OperatorPrecedence::LOWEST;
}

bool isLeftAssociative(TokenType op) {
    return op != TokenType::ASSIGN && op != TokenType::QUESTION_MARK;
}

bool isRightAssociative(TokenType op) {
    return op == TokenType::ASSIGN || op == TokenType::QUESTION_MARK;
}

bool isUnaryOperator(TokenType op) {
    return op == TokenType::PLUS || op == TokenType::MINUS || 
           op == TokenType::LOGICAL_NOT || op == TokenType::INCREMENT || 
           op == TokenType::DECREMENT;
}

bool isBinaryOperator(TokenType op) {
    return op >= TokenType::PLUS && op <= TokenType::MODULO_ASSIGN && 
           !isUnaryOperator(op);
}

bool isAssignmentOperator(TokenType op) {
    return op == TokenType::ASSIGN || op == TokenType::PLUS_ASSIGN ||
           op == TokenType::MINUS_ASSIGN || op == TokenType::MULTIPLY_ASSIGN ||
           op == TokenType::DIVIDE_ASSIGN || op == TokenType::MODULO_ASSIGN;
}

// Value utilities
String valueToString(const Value& value) {
    if (std::holds_alternative<std::monostate>(value)) {
        return "null";
    } else if (std::holds_alternative<int64_t>(value)) {
        return std::to_string(std::get<int64_t>(value));
    } else if (std::holds_alternative<double>(value)) {
        return std::to_string(std::get<double>(value));
    } else if (std::holds_alternative<bool>(value)) {
        return std::get<bool>(value) ? "true" : "false";
    } else if (std::holds_alternative<String>(value)) {
        return "\"" + std::get<String>(value) + "\"";
    } else if (std::holds_alternative<std::vector<Value>>(value)) {
        return "[array]";
    } else if (std::holds_alternative<std::unordered_map<String, Value>>(value)) {
        return "{object}";
    }
    return "unknown";
}

DataType valueToDataType(const Value& value) {
    if (std::holds_alternative<std::monostate>(value)) {
        return DataType::VOID;
    } else if (std::holds_alternative<int64_t>(value)) {
        return DataType::INTEGER;
    } else if (std::holds_alternative<double>(value)) {
        return DataType::FLOAT;
    } else if (std::holds_alternative<bool>(value)) {
        return DataType::BOOLEAN;
    } else if (std::holds_alternative<String>(value)) {
        return DataType::STRING;
    } else if (std::holds_alternative<std::vector<Value>>(value)) {
        return DataType::ARRAY;
    } else if (std::holds_alternative<std::unordered_map<String, Value>>(value)) {
        return DataType::OBJECT;
    }
    return DataType::UNKNOWN;
}

Value defaultValueForType(DataType type) {
    switch (type) {
        case DataType::INTEGER: return Value(int64_t(0));
        case DataType::FLOAT: return Value(0.0);
        case DataType::BOOLEAN: return Value(false);
        case DataType::STRING: return Value(String(""));
        case DataType::ARRAY: return Value(std::vector<Value>());
        case DataType::OBJECT: return Value(std::unordered_map<String, Value>());
        default: return Value(std::monostate{});
    }
}

bool valuesEqual(const Value& left, const Value& right) {
    if (left.index() != right.index()) {
        return false;
    }
    
    if (std::holds_alternative<std::monostate>(left)) {
        return true;
    } else if (std::holds_alternative<int64_t>(left)) {
        return std::get<int64_t>(left) == std::get<int64_t>(right);
    } else if (std::holds_alternative<double>(left)) {
        return std::get<double>(left) == std::get<double>(right);
    } else if (std::holds_alternative<bool>(left)) {
        return std::get<bool>(left) == std::get<bool>(right);
    } else if (std::holds_alternative<String>(left)) {
        return std::get<String>(left) == std::get<String>(right);
    }
    
    return false;
}

} // namespace SimpleCompiler
