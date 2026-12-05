#include <string>
#include <stdexcept>
#include <iostream>
class Parser {
    std::string input;
    public:
        std::string parse(std::string in) {
            input = in;
            S();
            if(input.empty() == 0) {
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
                throw std::invalid_argument("This character does not match");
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