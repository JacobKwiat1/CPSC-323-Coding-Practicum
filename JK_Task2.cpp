#include <string>
#include <stdexcept>
#include <iostream>
class Parser {
    std::string input;
    public:
        std::string parse(std::string in) {
            input = in;
            S();
            if(input.length() == 0) {
                return "Syntax Correct";
            }
            return "Syntax Error";
        }

    private:
        char lookahead() {
            //std::cout << input[0];
            return input[0];
        }

        void match(char c) {
            if(lookahead() == c) {
                input = input.erase(0,1);
            }
            else {
                //throw std::invalid_argument("This character does not match");
                std::cout << "Syntax Error";
                std::exit(1);
            }
        }

        void S() {
            if(lookahead() == '(') {
                std::cout << "( going: " << input << "\n";
                match('(');
                std::cout << "S() going: " << input << "\n";
                S();
                std::cout << ") going: " << input << "\n";
                match(')');
            }
            else if(lookahead() == 'a') {
                std::cout << "a going: " << input << "\n";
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
    Parser doohicky = Parser();
    std::cout << doohicky.parse(in);
    return 0;
}