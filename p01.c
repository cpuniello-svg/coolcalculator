#define _USE_MATH_DEFINES // for Windows, euelers number (gcc already has M_E defined as eulers.)
#include <stdio.h>
#include <stdlib.h>
#include <math.h> //   gcc compile with -lm
#include <string.h> 
#include <ctype.h>

void crossClear() { // handles clear on POSIX & ms win
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Math functions
double fact(double x) { //factorial
    if (x < 0) {
        printf("\n/!\\ ERROR\n\tCant take factorial of a negative number.\n");
        return 0;
    } else if (x != (int)x) {
        printf("\n/!\\ ERROR\n\tCant take factorial of a non-whole number.\n");
        return 0;
    } 
    
    double result = 1;
    for (int i = 2; i <= (int)x; i++) {
        result *= i;
    }
    return result;
}

double sec(double x) { //      secant
    return 1 / cos(x);
}

double csc(double x) { //      cosecant 
    return 1 / sin(x);
}

double cot(double x) { //      cotangent
    return cos(x) / sin(x);
}

double asec(double x) { //     arcsecant
    return acos(1 / x);
}

double acsc(double x) { //     arcosecant
    return asin(1 / x);
}

double acot(double x) { //     arcotangent
    return atan(1 / x);    
}


// Initialization before all
const char *str ; //        the expression
int pos; //                position
double lastResult = 0; //  store previous equation for ans

double parseNumber(); //   Handle integer & decimal parsing, constants
double parseAdd(); //      Handle additive          + -
double parseMult(); //     Handle multiplicative    * /    %
double parseExpo(); //     Handle exponents         ^
double parseF(); //        Handle math functions    
double parsePrimary(); //  Handle                   ( )

// Parser functions

// lowest -> highest operators precedence

double parseAdd() { // Additive
    double result = parseMult();
    
    while (1) {
        
        while (isspace(str[pos])) pos++;
        
        if (str[pos] == '+' || str[pos] == '-') {
        
            if (str[pos] == '+') {
                pos++;
                while (isspace(str[pos])) pos++; // whitespace detectionz        
                result += parseMult();
            } else if (str[pos] == '-') {
                pos++;
                while (isspace(str[pos])) pos++; // whitespace detection
                result -= parseMult();
            } else {
                break;
            }
        } else {
            break;
        }
    }
    return result;
}

double parseMult() { // Multiplicative 
    double result = parseExpo();
    
    while (1) {
        
        while (isspace(str[pos])) pos++;
        
        if (str[pos] == '*' || str[pos] == '/' || str[pos] == '%' || str[pos] == '(' || isdigit(str[pos])) {

            if (str[pos] == '*') {
                pos++;
                while (isspace(str[pos])) pos++; // whitespace detection
                result *= parseExpo();
            } else if (str[pos] == '/') {
                pos++;
                while (isspace(str[pos])) pos++; // whitespace detection
                result /= parseExpo();
            } else if (str[pos] == '%') {
                pos++;
                while(isspace(str[pos])) pos++;
                result = fmod(result, parseExpo());
            } else { // implicit multiplication
                result *= parseExpo();
            } 
        } else {
            break;
        }
        
    }
    return result;
}

double parseExpo() { // Exponents
    double result = parseF();

    while (1) {
        while (isspace(str[pos])) pos++; // whitespace detection
        
        if (str[pos] == '^') {
            pos++;
            while (isspace(str[pos])) pos++; // whitespace detection
            result = pow(result, parseExpo());
        } else {
            break;
        }
    }
    return result;
}

double parseF() { // Math functions
    double result = parsePrimary();
    
    if (strncmp(&str[pos], "log", 3) == 0) { //          log base 10
        pos += 3;
        return log10(parseF());
    } else if (strncmp(&str[pos], "ln", 2) == 0) { //    natural log
        pos += 2;
        return log(parseF());   
    } else if (strncmp(&str[pos], "exp", 3) == 0 ) { //  exponential
        pos += 3;
        return exp(parseF());
    } else if (strncmp(&str[pos], "sqrt", 4) == 0) { //  square root
        pos += 4;
        return sqrt(parseF());
    } else if (strncmp(&str[pos], "cbrt", 4) == 0) { //  cube root
        pos += 4;
        return cbrt(parseF());
    } else if (strncmp(&str[pos], "fact", 4) == 0) { //  factorial
        pos += 4;
        return fact(parseF());
    } else if (strncmp(&str[pos], "abs", 3) == 0) { //   absolute value
        pos += 3;
        return fabs(parseF());
    } else if (strncmp(&str[pos], "round", 5) == 0) { // round
        pos += 5;
        return round(parseF());    
    } else if (strncmp(&str[pos], "sin", 3) == 0) { //   sine
        pos += 3;
        return sin(parseF());
    } else if (strncmp(&str[pos], "cos", 3) == 0) { //   cosine
        pos += 3;
        return cos(parseF());
    } else if (strncmp(&str[pos], "tan", 3) == 0) { //   tangent
        pos += 3;
        return tan(parseF());
    } else if (strncmp(&str[pos], "csc", 3) == 0) { //   cosecant
        pos += 3;
        return csc(parseF());
    } else if (strncmp(&str[pos], "cot", 3) == 0) { //   cotangent
        pos += 3;
        return cot(parseF());
    } else if (strncmp(&str[pos], "asin", 4) == 0) { //  arcsine
        pos += 4;
        return asin(parseF());
    } else if (strncmp(&str[pos], "acos", 4) == 0) { //  arcosine
        pos += 4;
        return acos(parseF());
    } else if (strncmp(&str[pos], "atan", 4) == 0) { //  arcotangent
        pos += 4;
        return atan(parseF());
    } else if (strncmp(&str[pos], "asec", 4) == 0) { //  arcsecant
        pos += 4;
        return asec(parseF());
    } else if (strncmp(&str[pos], "acsc", 4) == 0) { //  arcosecant
        pos += 4;
        return acsc(parseF());
    } else if (strncmp(&str[pos], "acot", 4) == 0) { //  arcotangent
        pos += 4;
        return acot(parseF());
    } else {
        return result;
    }
}

double parsePrimary() { // Parenthesis + implied multiplication

    if (str[pos] == '(') {
        pos++;  // skip '('
        double result = parseAdd(); 
        pos++;  // skip ')'
        return result;
    }
    return parseNumber();
}

double parseNumber() {
    
    if (strncmp(&str[pos], "e", 1) == 0 && !isalnum(str[pos + 1])) { //  e
        pos += 1;
        return M_E;
    }
    
    if (strncmp(&str[pos], "pi", 2) == 0 && !isalnum(str[pos + 2])) { // pi
        pos += 2;
        return M_PI;
    }    
    
    while (isspace(str[pos])) pos++; 
    
    if (strncmp(&str[pos], "ans", 3) == 0) {
        pos += 3;
        return lastResult;
    }
    
    double num = 0; // initalize num at 0
    
    while (isdigit(str[pos])) {
        num = num * 10 + (str[pos] - '0');
        pos++;
    }
    
    if (str[pos] == '.') {
        double decimal = 0.1;
        pos++;

        while (isdigit(str[pos])) {
            num += (str[pos++] - '0') * decimal;
            decimal *= 0.1; // 0.01 0.001 0.0001 ...
        }
    }
    return num;
}

//    Main
int main() {
    char input[999]; 
    
    while (1) { 
        // Prompt, fgets
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // remove newline
        str = input;
        
        // Commands
        if (strcmp(input, "help") == 0) { // help
            printf("\nCommands:\nhelp\tPrint this message again.\nclear\tClear the screen.\nexit\tExit the program.\t (aliases: quit, bye)\n\nfun\tShow list of supported math functions & operators.\n\n");
            continue;
        } else if (strcmp(input, "clear") == 0) { // clear
            crossClear(); // clear or cls 
            continue;
        } else if (strcmp(input, "fun") == 0) {
            printf("\nFunction List:\n\nans\n\nsqrt\tcbrt\n\nabs\tfact\tround\n\nexp\tlog\tln\n\nsin\tcos\ttan\nsec\tcsc\tcot\nasin\tacos\tatan\nasec\tacsc\tacot\n\n\nOperator List:\n\n+\t-\n\n*\t()\n\n/\t%\n\n^\n\n\n");
            continue;
        } else if (strcmp(input, "exit") == 0 || strcmp(input, "quit") == 0 || strcmp(input, "bye") == 0) { // exit (quit, bye)
            printf("peace :-)\n\n");
            break;
        }
        
        // Math Output
        double output = parseAdd(); 
        lastResult = output; //        for ans
        printf("= %g\n", output);
        pos = 0; // reset position for next input
        
    }
    
}

