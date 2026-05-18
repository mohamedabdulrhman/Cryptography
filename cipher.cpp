#include <iostream>
#include <string>

using namespace std;

char key[26];

void readKey(string k)
{
    for (int i = 0; i < 26; i++)
    {
        key[i] = tolower(k[i]);
    }
}

string encrypt(string text)
{
    string result = "";

    for (int i = 0; i < text.length(); i++)
    {
        char c = tolower(text[i]);

        if (c >= 'a' && c <= 'z')
        {
            int index = c - 'a';
            result += key[index];
        }
        else
        {
            result += text[i];
        }
    }

    return result;
}

string decrypt(string cipher)
{
    string result = "";

    for (int i = 0; i < cipher.length(); i++)
    {
        char c = tolower(cipher[i]);

        if (c >= 'a' && c <= 'z')
        {
            for (int j = 0; j < 26; j++)
            {
                if (key[j] == c)
                {
                    result += char('a' + j);
                    break;
                }
            }
        }
        else
        {
            result += cipher[i];
        }
    }

    return result;
}

int main()
{
    string k;
    string text;

    cout << "enter key:";
    cin >> k;

    readKey(k);

    cin.ignore();

    cout << "enter text:";
    getline(cin, text);

    string cipher = encrypt(text);
    cout << "cipher:" << cipher << endl;
    string dec = decrypt(cipher);
    cout << "decrypt:" << dec << endl;

    return 0;
}