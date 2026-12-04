#include <stdio.h>
#include <iostream>
#include <string_view>
#include <fstream>
#include <cctype>

enum TokenType
{
    LEFT_BRACE,
    RIGHT_BRACE,
    LEFT_BRACKET,
    RIGHT_BRACKET,
    COLON,
    COMMA,
    STRING,
    NUMBER,
    TRUE,
    FALSE,
    NULL_VALUE,
    END_OF_FILE,
    ERROR,
};

struct Token
{
    TokenType type;
    std::string value;
    size_t index;
};


class Lexer
{
private:
    std::string_view input;
    size_t current_index = 0;

    bool hasEnded() const;

    char peek() const;
    char advance();
    void skipWhitespace();

    Token readString();
    Token readNumber();
    Token readLiteral();
    Token readSingleChar(TokenType token_type);
    std::string readDigits();

public:
    Lexer(const std::string_view input);
    Token nextToken();
};

char Lexer::peek() const
{
    return input.at(current_index);
}

char Lexer::advance()
{
    char sign = peek();
    current_index++;
    return sign;
}

void Lexer::skipWhitespace()
{
    while (!hasEnded() && std::isspace(peek()))
    {
        current_index++;
    }
}

bool Lexer::hasEnded() const
{
    return current_index >= input.size();
}

Token Lexer::readString()
{
    Token token;
    token.index = current_index;
    token.type = TokenType::STRING;
    advance();
    while (!hasEnded() && peek() != '"')
    {
        token.value += advance();
    }
    advance();
    return token;
}


std::string Lexer::readDigits()
{
    std::string value;
    while (!hasEnded() && isdigit(peek()))
    {
        value += advance();
    }
    return value;
}

Token Lexer::readNumber()
{
    Token token;
    token.index = current_index;
    token.type = TokenType::NUMBER;
    bool leading_zero = false;
    if (peek() == '-')
    {
        token.value += advance();
    }
    if(!hasEnded() && isdigit(peek()))
    {
        if(peek() == '0')
        {
            leading_zero = true;
        }
        token.value += advance();
    }
    else
    {
        token.type = TokenType::ERROR;
        return token;
    }
    while (!hasEnded() && isdigit(peek()))
    {
        if(leading_zero)
        {
            token.type = TokenType::ERROR;
            return token;
        }
        token.value += advance();
    }
    if (!hasEnded() && peek() == '.')
    {
        token.value += advance();
        std::string digits = readDigits();
        if(!digits.empty())
        {
            token.value += digits;
        }
        else
        {
            token.type = TokenType::ERROR;
            return token;
        }
    }
    if (!hasEnded() && (peek() == 'e' || peek() == 'E'))
    {
        token.value += advance();
        if(!hasEnded() && (peek() == '-' || peek() == '+'))
        {
            token.value += advance();
        }
        std::string digits = readDigits();
        if(!digits.empty())
        {
            token.value += digits;
        }
        else
        {
            token.type = TokenType::ERROR;
            return token;
        }
    }
    return token;
}

Token Lexer::readLiteral()
{
    Token token;
    token.index = current_index;
    std::string value;
    while (!hasEnded() && std::islower(peek()))
    {
        value += advance();
    }
    token.value = value;
    if (value == "false")
    {
        token.type = TokenType::FALSE;
    }
    else if (value == "true")
    {
        token.type = TokenType::TRUE;
    }
    else if (value == "null")
    {
        token.type = TokenType::NULL_VALUE;
    }
    else
    {
        token.type = TokenType::ERROR;
    }
    return token;
}

Token Lexer::readSingleChar(TokenType type)
{
    Token token;
    token.type = type;
    token.index = current_index;
    token.value = advance();
    return token;
}

Token Lexer::nextToken()
{
    skipWhitespace();
    if (hasEnded())
    {
         return Token{TokenType::END_OF_FILE, "", current_index};
    }
    switch (peek())
    {
        case '"':
            return readString();
        case '-':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return readNumber();
        case 'f':
        case 't':
        case 'n':
            return readLiteral();
        case '{':
            return readSingleChar(TokenType::LEFT_BRACE);
        case '}':
            return readSingleChar(TokenType::RIGHT_BRACE);
        case '[':
            return readSingleChar(TokenType::LEFT_BRACKET);
        case ']':
            return readSingleChar(TokenType::RIGHT_BRACKET);
        case ',':
            return readSingleChar(TokenType::COMMA);
        case ':':
            return readSingleChar(TokenType::COLON);
        default:
            Token token;
            token.type = TokenType::ERROR;
            return token;
    }
}


Lexer::Lexer(const std::string_view input)
{
    this->input = input;
}

int main(int argc, char *argv[])
{
    bool has_file = false;
    std::string path;
    std::string raw_text;
    if (argc > 1)
    {
        for (size_t i = 1; i < argc; i++)
        {
            if (std::string_view(argv[i]) == "--file")
            {
                has_file = true;
                if(i+1 <= argc){
                    path = argv[i + 1];
                }
            }
        }
    }
    else if(argc > 0)
    {
        raw_text = argv[1];
    }
    if(has_file)
    {
        std::ifstream file(path);
        std::string text;
        while (std::getline(file, text))
        {
            raw_text += text;
        }
    }

    Lexer lexer = Lexer(raw_text);
    Token current_token;
    do
    {
        current_token = lexer.nextToken();
        std::cout << current_token.value << std::endl;
    }
    while (current_token.type != TokenType::END_OF_FILE && current_token.type != TokenType::ERROR);
    return 0;
}