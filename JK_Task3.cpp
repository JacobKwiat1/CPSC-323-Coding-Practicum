#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <stack>
class TAC
{
    int counter = 0;
    std::stack<int> parens;
    std::string output = "";

public:
    std::string convert(std::vector<std::string> in, int start = 1, int end = -1)
    {
        solve_parentheses(in);
        solve_segment(in, 0, in.size()-1);
        for(std::size_t i = 0; i < in.size(); ++i) {
            output += in[i] + " ";
        }
        counter = 0;
        return output;
    }

    void solve_parentheses(std::vector<std::string> &in)
    {
        for (std::size_t i = 0; i < in.size() - 1; ++i)
        {
            if (in[i] == "(")
            {
                parens.push(i);
            }
        }

        while (!parens.empty()) {
            bool matched = false;
            for (std::size_t i = parens.top() + 1; i < in.size(); ++i)
            {
                if (in[i] == ")")
                {
                    in.erase(in.begin() + i);
                    in.erase(in.begin() + parens.top());
                    solve_segment(in, parens.top(), i - 2);
                    parens.pop();
                    matched = true;
                    break;
                };
            }

            if(!matched) {
                std::cout << "Error: Mismatched parentheses\n";
                std::exit(1);
            }
        }
    }

    void solve_segment(std::vector<std::string> &in, int start = 0, int end = 1)
    {
        while(true) {
            int priorities[2] = {-1, -1};
            for (int i = start; i < end; ++i)
            {
                if (in[i] == "*")
                {
                    priorities[0] = i;
                }
                else if (in[i] == "+")
                {
                    priorities[1] = i;
                }
            }

            if(priorities[0] != -1) {
                output += "T" + std::to_string(++counter) + " = " + in[priorities[0] - 1] + " * " + in[priorities[0] + 1] + "\n";
                in[priorities[0]-1] = "T" + std::to_string(counter);
                in.erase(in.begin() + priorities[0]+1);
                in.erase(in.begin() + priorities[0]);
                end -= 2;
            }
            else if(priorities[1] != -1) {
                output += "T" + std::to_string(++counter) + " = " + in[priorities[1] - 1] + " + " + in[priorities[1] + 1] + "\n";
                in[priorities[1]-1] = "T" + std::to_string(counter);
                in.erase(in.begin() + priorities[1]+1);
                in.erase(in.begin() + priorities[1]);
                end -= 2;
            }
            else {
                break;
            }
        }
    }
};

int main()
{
    std::string input;
    std::getline(std::cin, input);
    // remove whitespace from input
    input.erase(std::remove_if(input.begin(), input.end(), ::isspace), input.end());
    std::istringstream stream(input);
    std::vector<std::string> arr;
    // put input into vector for analysis
    for (char c : input)
    {
        arr.push_back(std::string(1, c));
    }
    TAC tac = TAC();
    std::cout << tac.convert(arr);
}