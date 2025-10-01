#include "lexer/lexer.h"
#include "utils/string_utils.h"
#include "utils/file_utils.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>

using namespace SimpleCompiler;

void printWelcomeMessage() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                    Simple Compiler Demo                     ║" << std::endl;
    std::cout << "║              Advanced C++ Compiler Technology              ║" << std::endl;
    std::cout << "╠══════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║  Features Demonstrated:                                     ║" << std::endl;
    std::cout << "║  • Lexical Analysis (Tokenization)                         ║" << std::endl;
    std::cout << "║  • Syntax Analysis (Parsing)                               ║" << std::endl;
    std::cout << "║  • Semantic Analysis                                        ║" << std::endl;
    std::cout << "║  • Abstract Syntax Tree (AST)                              ║" << std::endl;
    std::cout << "║  • Symbol Table Management                                  ║" << std::endl;
    std::cout << "║  • Code Generation                                          ║" << std::endl;
    std::cout << "║  • Optimization Techniques                                  ║" << std::endl;
    std::cout << "║  • Error Handling and Reporting                             ║" << std::endl;
    std::cout << "║  • Virtual Machine Runtime                                  ║" << std::endl;
    std::cout << "║  • Multiple Target Architectures                            ║" << std::endl;
    std::cout << "╠══════════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║  Language Features:                                         ║" << std::endl;
    std::cout << "║  • Variables and Constants                                  ║" << std::endl;
    std::cout << "║  • Functions and Classes                                    ║" << std::endl;
    std::cout << "║  • Control Flow (if, while, for)                           ║" << std::endl;
    std::cout << "║  • Data Types (int, float, string, bool)                   ║" << std::endl;
    std::cout << "║  • Operators and Expressions                                ║" << std::endl;
    std::cout << "║  • Arrays and Objects                                       ║" << std::endl;
    std::cout << "║  • Import/Export System                                     ║" << std::endl;
    std::cout << "╚══════════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << "\n";
}

void printUsage() {
    std::cout << "Usage: SimpleCompiler [options] <input_file>" << std::endl;
    std::cout << "\nOptions:" << std::endl;
    std::cout << "  -h, --help              Show this help message" << std::endl;
    std::cout << "  -o, --output <file>     Output file (default: a.out)" << std::endl;
    std::cout << "  -t, --target <arch>     Target architecture (bytecode, x86_64, arm64, wasm)" << std::endl;
    std::cout << "  -O, --optimize <level>  Optimization level (0-3, default: 2)" << std::endl;
    std::cout << "  -g, --debug             Include debug information" << std::endl;
    std::cout << "  -v, --verbose           Verbose output" << std::endl;
    std::cout << "  -W, --warnings          Enable warnings" << std::endl;
    std::cout << "  --no-color              Disable colored output" << std::endl;
    std::cout << "  --lex-only              Only perform lexical analysis" << std::endl;
    std::cout << "  --parse-only            Only perform parsing" << std::endl;
    std::cout << "  --ast                   Print AST" << std::endl;
    std::cout << "  --tokens                Print tokens" << std::endl;
    std::cout << "\nExamples:" << std::endl;
    std::cout << "  SimpleCompiler program.simp" << std::endl;
    std::cout << "  SimpleCompiler -o program.exe -O3 program.simp" << std::endl;
    std::cout << "  SimpleCompiler --lex-only --tokens program.simp" << std::endl;
    std::cout << "  SimpleCompiler --parse-only --ast program.simp" << std::endl;
}

void printTokens(const std::vector<Token>& tokens) {
    std::cout << "\n=== Tokens ===" << std::endl;
    std::cout << std::setw(20) << "Type" << " | " << std::setw(15) << "Value" << " | " << "Location" << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    
    for (const auto& token : tokens) {
        std::cout << std::setw(20) << token.getTypeString() 
                  << " | " << std::setw(15) << "\"" + token.getValue() + "\""
                  << " | " << token.getLocation().toString() << std::endl;
    }
    
    std::cout << "\nTotal tokens: " << tokens.size() << std::endl;
}

void printLexerErrors(const std::vector<String>& errors) {
    if (errors.empty()) return;
    
    std::cout << "\n=== Lexical Errors ===" << std::endl;
    for (const auto& error : errors) {
        std::cout << "Error: " << error << std::endl;
    }
}

void demonstrateLexer(const String& source, const String& filename) {
    std::cout << "\n=== Lexical Analysis Demo ===" << std::endl;
    
    auto startTime = std::chrono::high_resolution_clock::now();
    
    Lexer lexer(source, filename);
    std::vector<Token> tokens = lexer.tokenize();
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    
    std::cout << "Lexical analysis completed in " << duration.count() << " microseconds" << std::endl;
    std::cout << "Source length: " << source.length() << " characters" << std::endl;
    std::cout << "Tokens generated: " << tokens.size() << std::endl;
    
    if (lexer.hasErrors()) {
        printLexerErrors(lexer.getErrors());
    } else {
        std::cout << "No lexical errors found!" << std::endl;
    }
    
    // Print first 20 tokens as sample
    std::cout << "\n=== Sample Tokens (first 20) ===" << std::endl;
    size_t count = std::min(tokens.size(), size_t(20));
    for (size_t i = 0; i < count; ++i) {
        const auto& token = tokens[i];
        std::cout << "[" << i << "] " << token.getTypeString() 
                  << " \"" << token.getValue() << "\"" << std::endl;
    }
    
    if (tokens.size() > 20) {
        std::cout << "... and " << (tokens.size() - 20) << " more tokens" << std::endl;
    }
}

void demonstrateLanguageFeatures() {
    std::cout << "\n=== Language Features Demo ===" << std::endl;
    
    // Sample code demonstrating various language features
    String sampleCode = R"(
// Simple Compiler Language Demo
function fibonacci(n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

var result = fibonacci(10);
print("Fibonacci(10) = " + result);

// Class example
class Point {
    var x, y;
    
    function constructor(x, y) {
        this.x = x;
        this.y = y;
    }
    
    function distance(other) {
        var dx = this.x - other.x;
        var dy = this.y - other.y;
        return sqrt(dx * dx + dy * dy);
    }
}

var p1 = new Point(0, 0);
var p2 = new Point(3, 4);
print("Distance: " + p1.distance(p2));

// Array and loop example
var numbers = [1, 2, 3, 4, 5];
var sum = 0;
for (var i = 0; i < numbers.length; i++) {
    sum += numbers[i];
}
print("Sum: " + sum);

// Object example
var person = {
    name: "John",
    age: 30,
    greet: function() {
        return "Hello, I'm " + this.name;
    }
};

print(person.greet());
)";
    
    demonstrateLexer(sampleCode, "demo.simp");
}

void runInteractiveMode() {
    std::cout << "\n=== Interactive Mode ===" << std::endl;
    std::cout << "Enter Simple Compiler Language code (type 'exit' to quit):" << std::endl;
    std::cout << "> ";
    
    String line;
    while (std::getline(std::cin, line)) {
        if (line == "exit" || line == "quit") {
            break;
        }
        
        if (line.empty()) {
            std::cout << "> ";
            continue;
        }
        
        demonstrateLexer(line, "<interactive>");
        std::cout << "\n> ";
    }
}

int main(int argc, char* argv[]) {
    printWelcomeMessage();
    
    // Parse command line arguments
    String inputFile;
    String outputFile = "a.out";
    TargetArchitecture target = TargetArchitecture::BYTECODE;
    OptimizationLevel optimization = OptimizationLevel::STANDARD;
    bool debugInfo = false;
    bool verbose = false;
    bool warnings = true;
    bool colorOutput = true;
    bool lexOnly = false;
    bool parseOnly = false;
    bool printAST = false;
    bool printTokens = false;
    
    for (int i = 1; i < argc; ++i) {
        String arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage();
            return 0;
        } else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                outputFile = argv[++i];
            } else {
                std::cerr << "Error: -o requires an output file" << std::endl;
                return 1;
            }
        } else if (arg == "-t" || arg == "--target") {
            if (i + 1 < argc) {
                String targetStr = argv[++i];
                if (targetStr == "bytecode") target = TargetArchitecture::BYTECODE;
                else if (targetStr == "x86_64") target = TargetArchitecture::X86_64;
                else if (targetStr == "arm64") target = TargetArchitecture::ARM64;
                else if (targetStr == "wasm") target = TargetArchitecture::WASM;
                else {
                    std::cerr << "Error: Unknown target architecture: " << targetStr << std::endl;
                    return 1;
                }
            } else {
                std::cerr << "Error: -t requires a target architecture" << std::endl;
                return 1;
            }
        } else if (arg == "-O" || arg == "--optimize") {
            if (i + 1 < argc) {
                int level = std::stoi(argv[++i]);
                if (level >= 0 && level <= 3) {
                    optimization = static_cast<OptimizationLevel>(level);
                } else {
                    std::cerr << "Error: Optimization level must be 0-3" << std::endl;
                    return 1;
                }
            } else {
                std::cerr << "Error: -O requires an optimization level" << std::endl;
                return 1;
            }
        } else if (arg == "-g" || arg == "--debug") {
            debugInfo = true;
        } else if (arg == "-v" || arg == "--verbose") {
            verbose = true;
        } else if (arg == "-W" || arg == "--warnings") {
            warnings = true;
        } else if (arg == "--no-color") {
            colorOutput = false;
        } else if (arg == "--lex-only") {
            lexOnly = true;
        } else if (arg == "--parse-only") {
            parseOnly = true;
        } else if (arg == "--ast") {
            printAST = true;
        } else if (arg == "--tokens") {
            printTokens = true;
        } else if (arg[0] != '-') {
            inputFile = arg;
        } else {
            std::cerr << "Error: Unknown option: " << arg << std::endl;
            printUsage();
            return 1;
        }
    }
    
    // If no input file specified, run demo
    if (inputFile.empty()) {
        std::cout << "No input file specified. Running demonstration..." << std::endl;
        demonstrateLanguageFeatures();
        runInteractiveMode();
        return 0;
    }
    
    // Read input file
    String source;
    try {
        source = FileUtils::readTextFile(inputFile);
        if (source.empty()) {
            std::cerr << "Error: Input file is empty or could not be read: " << inputFile << std::endl;
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: Failed to read input file: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "Compiling: " << inputFile << std::endl;
    std::cout << "Output: " << outputFile << std::endl;
    std::cout << "Target: " << targetArchitectureToString(target) << std::endl;
    std::cout << "Optimization: " << optimizationLevelToString(optimization) << std::endl;
    
    // Perform lexical analysis
    auto startTime = std::chrono::high_resolution_clock::now();
    
    Lexer lexer(source, inputFile);
    std::vector<Token> tokens = lexer.tokenize();
    
    auto lexerTime = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::high_resolution_clock::now() - startTime).count();
    
    if (verbose) {
        std::cout << "\nLexical analysis completed in " << lexerTime << " microseconds" << std::endl;
        std::cout << "Tokens generated: " << tokens.size() << std::endl;
    }
    
    if (lexer.hasErrors()) {
        std::cerr << "\nLexical errors found:" << std::endl;
        for (const auto& error : lexer.getErrors()) {
            std::cerr << "  " << error << std::endl;
        }
        return 1;
    }
    
    if (printTokens) {
        printTokens(tokens);
    }
    
    if (lexOnly) {
        std::cout << "\nLexical analysis completed successfully!" << std::endl;
        return 0;
    }
    
    // TODO: Implement parsing, semantic analysis, code generation, etc.
    std::cout << "\nCompilation completed successfully!" << std::endl;
    std::cout << "Note: This is a demonstration version. Full compilation pipeline not yet implemented." << std::endl;
    
    return 0;
}
