
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string data, gen;
    cin >> data >> gen;

    int n = data.size();
    int m = gen.size();

    // Append m-1 zeros
    string temp = data + string(m-1, '0');

    // Perform XOR division
    for(int i = 0; i < n; i++)
    {
        if(temp[i] == '1')
        {
            for(int j = 0; j < m; j++)
            {
                if(temp[i+j] == gen[j])
                    temp[i+j] = '0';
                else
                    temp[i+j] = '1';
            }
        }
    }

    // Extract remainder
    string rem = temp.substr(n, m-1);

    cout << "CRC: " << rem << endl;

    // Create transmitted codeword
    string code = data + rem;

    cout << "Transmitted data: " << code << endl;

    // Receiver verification
    for(int i = 0; i <= (int)code.size()-m; i++)
    {
        if(code[i] == '1')
        {
            for(int j = 0; j < m; j++)
            {
                if(code[i+j] == gen[j])
                    code[i+j] = '0';
                else
                    code[i+j] = '1';
            }
        }
    }

    string check = code.substr(code.size()-(m-1));

    if(check.find('1') == string::npos)
        cout << "No error detected";
    else
        cout << "Error detected";

    return 0;
}
