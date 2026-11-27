#include <stdio.h>
#include <iostream>
#include <string>
#include <string_view>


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
    END_OF_FILE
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
    size_t currentIndex = 0;

    bool hasEnded() const;

    char peek() const;
    char advance();
    void skipWhitespace();

public:
    Lexer(const std::string_view input);
    Token nextToken();
};

bool Lexer::hasEnded() const
{

    return currentIndex >= input.size();
}

Token Lexer::nextToken()
{
    Token token;
    if (hasEnded())
    {
        token.type = TokenType::END_OF_FILE;
        token.value = '\0';
        token.index = currentIndex;
        return token;
    }

    char sign = peek();

    

    token.index = currentIndex;
    return token;
}


Lexer::Lexer(const std::string_view input)
{
    this->input = input;
}

int main(int argc, char *argv[])
{ 
    if (argc > 1){
        Lexer lexer = Lexer(argv[1]);
        lexer.nextToken();
    }
    return 0;
}