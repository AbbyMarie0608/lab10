#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <sstream>
#include <algorithm>

bool is_valid_single(const std::string& str) {
    if (str.empty()) {
        return false;
    }

    size_t start = 0;
    bool hasDecimalPoint = false;
    bool hasDigit = false;

    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }

    if (start >= str.length()) {
        return false;
    }

    for (size_t i = start; i < str.length(); ++i) {
        if (str[i] == '.') {
            if (hasDecimalPoint) {
                return false;
            }
            hasDecimalPoint = true;
        } else if (std::isdigit(static_cast<unsigned char>(str[i]))) {
            hasDigit = true;
        } else {
            return false;
        }
    } 
    return hasDigit;
}

bool is_valid(const std::string& str) {
    std::istringstream iss(str);
    std::string token;

    bool hasAny = false;
    while (iss >> token) {
        hasAny = true;
        if (!is_valid_single(token)) {
            return false;
        }
    }
    return hasAny;
}
std::string trim_zeros(const std::string& str){
    size_t i = 0;
    while (i < str.size() - 1&& str[i] == '0') i++;
    return str.substr(i);
}

void align_decimals(std::string& a, std::string& b) {
    size_t aDot = a.find('.');
    size_t bDot = b.find('.');
    
    if (aDot == std::string::npos)  {
        a += '.';
        aDot = a.size() - 1;
    } 
    if (bDot == std::string::npos)  {
        b += '.';
        bDot = b.size() - 1;
    } 

    size_t leftA = aDot;
    size_t leftB = bDot;
    if (leftA < leftB) a.insert(0, leftB-leftA, '0');
    else if (leftB < leftA) b.insert(0, leftA-leftB, '0');

    size_t rightA = a.size() - aDot - 1;
    size_t rightB = b.size() - bDot - 1;
    if (rightA < rightB) a.append(rightB - rightA, '0');
    else if (rightB < rightA) b.append(rightA - rightB, '0');
}

std::string add_strings(std::string a, std::string b) {
    align_decimals(a, b);

    size_t dotPos = a.find('.');
    a.erase(dotPos, 1);
    b.erase(dotPos, 1);

    std::reverse(a.begin(), a.end());
    std::reverse(b.begin(), b.end());

    std::string result;
    int carry = 0;
    for (size_t i = 0; i <  a.size(); ++i) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        carry = sum/10;
        result.push_back('0' + (sum%10));
    }
    if (carry) result.push_back('0'+ carry);

    std::reverse(result.begin(), result.end());
    result.insert(result.end() - (a.size() - dotPos), '.');

    result = trim_zeros(result);
    if (result[0] == '.') result.insert(0, "0");

    while (result.back() == '0') result.pop_back();
    if (result.back() == '.') result.pop_back();
    return result;
}

void process_lines(const std::string& filename) {
    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        std::cerr << "Error cannot open file " << filename << std::endl;
        return;
    }

    std::string line;
    int lineNumber = 0;
    std::string total = "0";

    while (std::getline(inputFile, line)) {
        lineNumber++;
        if (is_valid(line)) {
            std::istringstream iss(line);
            std::string token;
            while (iss >> token) {
                total = add_strings(total, token);
            }
        } else {
            std::cout << "This is not a valid number " << line <<std::endl;
        }
    }
}



