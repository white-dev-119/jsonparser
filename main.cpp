#include <stdio.h>
#include <iostream>
#include <string_view>
#include <fstream>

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

    friend std::ostream& operator<<(std::ostream &os, const Token &a);
};

std::ostream& operator<<(std::ostream& os, const Token& a){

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
    Lexer(const std::string input);
    Token nextToken();
};

char Lexer::peek() const
{
    return 'a';
}

char Lexer::advance()
{

}

void Lexer::skipWhitespace()
{
}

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


Lexer::Lexer(const std::string input)
{
    this->input = std::string_view(input);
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
        std::cout << raw_text << std::endl;
    }

    Lexer lexer = Lexer(raw_text);
    lexer.nextToken();
    return 0;
}