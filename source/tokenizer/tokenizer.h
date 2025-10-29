#pragma once

#include <iostream>

enum token_type
{
    STR,
    WORD,
    NUM
};

struct token
{
    std::string value;
    token_type type;
};

token tokenizer (std::istream& input)
{
     
    char temp;
    token str;
    str.type = STR;
    token word;
    word.type = WORD;
    token num;
    num.type = NUM;

    while(input.get(temp) && temp != '\n')
    {
        if(temp != ' ')
        {
            if(temp == '"')
            {
                while(input.get(temp) && temp != '"')
                {
                    if(temp == '\\')
                    {
                        input.get(temp);
                        while(temp == '\\')
                        {
                            str.value.push_back(temp);
                            input.get(temp);
                        }
                        switch (temp)
                        {
                            case '"':
                            str.value.push_back('"');
                            break;
                            case 'n':
                            str.value.push_back('\n');
                            break;
                            case 't':
                            str.value.push_back('\t');
                            break;
                            default:
                            str.value.push_back('\\');
                            str.value.push_back(temp);
                            break;
                        }
                    }
                    else
                        str.value.push_back(temp);
                }
                return str;
            }
            else
            {
                if(temp >= '0' && temp <= '9')
                {
                    num.value.push_back(temp);
                    while(input.get(temp) && (temp >= '0' && temp <= '9'))
                    {
                        num.value.push_back(temp);
                    }
                    if(temp == ' ' || temp == '\n')
                    {   
                        input.unget();
                        return num;
                    }
                    else
                    {
                        word.value = num.value;
                        num.value = "";
                    }
                }
                word.value.push_back(temp);
                while(input.get(temp) && temp != ' ' && temp != '\n')
                {
                    word.value.push_back(temp);
                }
                input.unget();
                return word;
            }
        }
    }
    return {"\n",WORD};
}