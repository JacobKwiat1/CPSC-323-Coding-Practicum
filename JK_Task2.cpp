#include <string>
#include <stdexcept>
#include <iostream>
class SyntaxAnalyzer {
    std::string input;
    public:
        std::string parse(std::string in) {
            input = in;
            S();
            if(lookahead() == '$') {
                return "Syntax Correct";
            }
            return "Syntax Error";
        }

    private:
        char lookahead() {
            return input[0];
        }

        void match(char c) {
            if(lookahead() == c) {
                input = input.erase(0,1);
            }
            else {
                std::cout << "Syntax Error";
                std::exit(1);
            }
        }

        void S() {
            if(lookahead() == '(') {
                match('(');
                S();
                match(')');
            }
            else if(lookahead() == 'a') {
                match('a');
            }
            else {
                std::cout << "Syntax Error";
                std::exit(1);
            }
        }
};

int main() {
    std::string in;
    std::cout << "Please input string: ";
    std::cin >> in;
    SyntaxAnalyzer parser = SyntaxAnalyzer();
    std::cout << parser.parse(in+'$');
    return 0;
}