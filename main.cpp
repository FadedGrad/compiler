#include "Lexer.h"
#include "Parser.h"
#include "SemanticAnalyzer.h"
#include <iostream>
#include <stdexcept>

int main() {
    try {
        
        std::ifstream inputFile("input.txt");
        if (!inputFile.is_open()) {
            throw std::runtime_error("Could not open input file: input.txt");
        }

        
        std::ofstream outFile("output.txt");
        if (!outFile.is_open()) {
            inputFile.close();
            throw std::runtime_error("Could not open output file: output.txt");
        }

        try {
            
            Lexer lexer(inputFile);
            Parser parser(lexer);
            
        
            ParseNode* rootNode = parser.parse();
            
           
            outFile << "PARSE TREE:" << std::endl;
            outFile << "============" << std::endl;
            parser.printVerticalTree(outFile, rootNode);
            outFile << std::endl;
            
           
            SemanticAnalyzer analyzer(rootNode);
            analyzer.analyze();
            
            outFile.close();
            

            std::ofstream appendFile("output.txt", std::ios::app);
            if (!appendFile.is_open()) {
                delete rootNode;
                inputFile.close();
                throw std::runtime_error("Could not reopen output file for appending");
            }
            
            appendFile << std::endl;
            appendFile << "SEMANTIC ANALYSIS RESULT:" << std::endl;
            appendFile << "=========================" << std::endl;
            
            
            std::string tempFileName = "temp_semantic.txt";
            analyzer.outputToFile(tempFileName);
            
            std::ifstream tempFile(tempFileName);
            if (tempFile.is_open()) {
                std::string line;
                while (std::getline(tempFile, line)) {
                    appendFile << line << std::endl;
                }
                tempFile.close();
                std::remove(tempFileName.c_str()); 
            } else {
                appendFile << "Error: Could not read semantic analysis results" << std::endl;
            }
            
            appendFile.close();
            delete rootNode;
            
            std::cout << "Analysis completed successfully. Results written to output.txt" << std::endl;
        } catch (const std::exception& parseError) {
            
            outFile << "ERROR: " << parseError.what() << std::endl;
            outFile.close();
            inputFile.close();
            std::cout << "Error detected. Only error message written to output.txt" << std::endl;
            return 1;
        }

        inputFile.close();
        return 0;
    } catch (const std::exception& e) {
        
        std::ofstream errorFile("output.txt");
        if (errorFile.is_open()) {
            errorFile << "SYSTEM ERROR: " << e.what() << std::endl;
            errorFile.close();
        }
        std::cerr << "Critical error: " << e.what() << std::endl;
        return 1;
    }
}