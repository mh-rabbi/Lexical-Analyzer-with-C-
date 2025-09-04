#include<bits/stdc++.h>
using namespace std;

//Here I am creating all user defined function to check tokens
bool isSeparator(char ch)
{
    string s1 = " ,;(){}[]";

    for(int i=0; i<s1.size(); i++)
    {
        if(ch==s1[i]) return true;
    }
    return false;
}

bool isOperator(char ch)
{
    string s1 = "+-=";

    for(int i=0; i<s1.size(); i++)
    {
        if(ch==s1[i]) return true;
    }
    return false;
}

bool isZorOr(char ch)
{
    string s1 = "^|";

    for(int i=0; i<s1.size(); i++)
    {
        if(ch==s1[i]) return true;
    }
    return false;
}

bool isPunctuation(string s)
{
    string punc[]={">>","<<"};

    for(int i=0; i<(sizeof(punc)/sizeof(string)); i++)
    {
        if(s==punc[i]) return true;
    }
    return false;
}

bool isKeyword(string s)
{
    string keyword[]={"int","float","void","while","if","else","auto","return","break","continue","for"};

    for(int i=0; i<(sizeof(keyword)/sizeof(string)); i++)
    {
        if(s==keyword[i]) return true;
    }
    return false;
}

bool isIdentifier(string s)
{
    bool valid=true;

    if(isKeyword(s)) valid=false;

    if(valid)
    {
        if((s[0]>='0') and (s[0]<='9')) valid=false;
    }

    if(valid)
    {
        for(int i=0; i<s.size(); i++)
        {
            if((isalnum(s[i])) or (isdigit(s[i])) or (s[i]=='_')) continue;
            else
            {
                valid=false;
                break;
            }
        }
    }
    return valid;

}

//First of all parsing the lexemes
void parse(string s)
{
    vector<string>tokens;

    string t="";

    for(int i=0; i<s.size(); i++)
    {
        if(isSeparator(s[i]))
        {
            if(t!="") tokens.push_back(t);

            t="";
        }
        else if(isOperator(s[i]))
        {
            if(t!="")
            {
                tokens.push_back(t);
                t="";
            }
            t.push_back(s[i]);
            tokens.push_back(t);
            t="";
        }
        else t.push_back(s[i]);
    }
    if(t!="")
    {
        tokens.push_back(t);
        t="";
    }

    //Output of mine tokens
    for(int i=0; i<tokens.size(); i++)
    {
        if(isKeyword(tokens[i])) cout<<"Keyword : "<<tokens[i]<<endl;
        else if(isIdentifier(tokens[i])) cout<<"Identifier : "<<tokens[i]<<endl;
        else if(isOperator(tokens[i][0])) cout<<"Operator : "<<tokens[i]<<endl;
        else if(isPunctuation(tokens[i])) cout<<"Punctuation : "<<tokens[i]<<endl;
        else if(isZorOr(tokens[i][0])) cout<<"ZorOr : "<<tokens[i]<<endl;
      
    }
}

int main()
{
    ifstream file;
    string line,filename;

    getline(cin,filename);
    file.open(filename, ios::in);

    while(file)
    {
        getline(file, line);
        parse(line);
    }
    file.close();
    return 0;
}
