#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iterator>
#include <cctype>

// Shared token definition used by both the scanner and the parser.
#include "Token.h"

using namespace std;

string src;
int pos = 0;

Token scanIdentifier() {
    string out="",outsmall="";
    while(pos<src.size()&&
            ((src[pos]>='a'&& src[pos]<='z') ||(src[pos]>='A'&& src[pos]<='Z')))
    {
        out+=src[pos];
        outsmall+=((src[pos]>='a')? (src[pos]):(src[pos]-32));
        pos++;
    }
    //Assuming Reserved words are always given small, Identifiers can be small or capital but cannot contain numbers
    if (outsmall=="if") return{IF,out};
    else if (outsmall=="else") return {ELSE,out};
    else if (outsmall=="then") return {THEN,out};
    else if (outsmall=="repeat") return {REPEAT,out};
    else if (outsmall=="until") return {UNTIL,out};
    else if (outsmall=="end") return {END,out};
    else if (outsmall=="read") return {READ,out};
    else if (outsmall=="write") return {WRITE,out};
    else if (pos<src.size()&& (src[pos]>='0'&& src[pos]<='9')) {
        while (pos<src.size()&& ((src[pos]>='0'&& src[pos]<='9') || (src[pos]>='a'&& src[pos]<='z') ||(src[pos]>='A'&& src[pos]<='Z'))) {
            out+=src[pos];
            pos++;
        }
        return {ERROR, out}; // what to return as value with the error
    }
    else return {IDENTIFIER, out};
    //Test abc, abc123, then123, if, IF
}

Token scanNumber() {
    int start = pos;
    bool hasDecimalPoint = false;
    while (pos < (int)src.size() && (isdigit((unsigned char)src[pos])||src[pos]=='.')){
        if(src[pos] == '.') {hasDecimalPoint = true;}
        pos++;
    }
    if (hasDecimalPoint) {
        return {ERROR, src.substr(start, pos - start)};
    }
    else return {NUMBER, src.substr(start, pos - start)};
}

Token scanSpecial() {

    if (pos >= src.length())
        return {ENDOFFILE, ""};

    char c = src[pos];

    //check for :=
    if (c==':'&& pos+1<src.length() && src[pos+1]=='=') {
        pos+=2;
        return {ASSIGN, ":="};
    }
    pos++;
    //check for the rest special characters
    switch (c) {

        case ';':
            return {SEMICOLON, ";"};

        case '<':
            return {LESSTHAN, "<"};

        case '=':
            return {EQUAL, "="};

        case '+':
            return {PLUS, "+"};

        case '-':
            return {MINUS, "-"};

        case '*':
            return {MULT, "*"};

        case '/':
            return {DIV, "/"};

        case '(':
            return {OPENBRACKET, "("};

        case ')':
            return {CLOSEDBRACKET, ")"};

        default:
            return {ERROR,string(1,c)};
    }
}

bool skipComment() {
    int brackets = 0;

    while (pos < src.size()) {
        if (src[pos] == '{')
            brackets++;
        else if (src[pos] == '}') {
            brackets--;
            if (brackets == 0) {
                pos++;
                return true ;
            }
        }
        pos++;
    }

    return false;
}
// IBRAHIM
Token getToken() {
    Token res;

    char specialChars[] = {'=', '<', ':',';', '/', '(', ')', '+', '-', '*'};

    bool next = 1;
    while (next) {
        next = 0;
        if (pos >= src.size())
            return {ENDOFFILE, ""};
        bool sChar = 0;
        for (char c : specialChars)
            if (src[pos] == c)
                sChar = 1;
        if ((src[pos] >= 'a' && src[pos] <= 'z') ||
            (src[pos] >= 'A' && src[pos] <= 'Z'))
            res = scanIdentifier();
        else if (src[pos] >= '0' && src[pos] <= '9')
            res = scanNumber();
        else if (sChar)
            res = scanSpecial();
        else if (src[pos] == '{') {
            if (skipComment())
                next = 1;
            else
                res = {ERROR, "Syntax error"};
        }
        else if (src[pos] == ' ' || src[pos] == '\n' ||
                 src[pos] == '\t' || src[pos] == '\r')
            next = 1, pos++;
        else{
            res = {ERROR, string(1, src[pos])};
            pos++;
        }
    }
    return res;
}

vector<Token> scanner() {
    vector<Token> parsedString;
    pos = 0;
    while (true) {
        Token t = getToken();
        if (t.type == ENDOFFILE) break;
        parsedString.push_back(t);
    }
    return parsedString;
}


int main(int argc, char** argv) {
    string inName  = argc > 1 ? argv[1] : "input.txt";
    string outName = argc > 2 ? argv[2] : "output.txt";

    ifstream in(inName);

    if (!in) {
        cerr << "Cannot open " << inName << "\n";
        return 1;
    }

    src.assign((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());

    vector<Token> tokens = scanner();

    ofstream out(outName);
    for (const Token& t : tokens) {
        out << t.value << ", " << tokenName(t.type) << "\n";
        //cout << t.value << ", " << tokenName(t.type) << "\n";
    }
    return 0;
}