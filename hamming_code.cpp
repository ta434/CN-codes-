
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    cin >> s;              // Receive the Hamming codeword

    int n = s.size();      // Total number of bits

    char type;
    cin >> type;           // E = Even parity, O = Odd parity

    int syndrome = 0;      // Stores the error position

    // Parity positions are powers of 2:
    // P1 = position 1
    // P2 = position 2
    // P4 = position 4
    // P8 = position 8
    // P16 = position 16, and so on.

    for(int p = 1; p <= n; p *= 2)
    {
        int x = 0;         // Stores XOR result for this parity group

        // Check every position in the received codeword
        for(int i = 1; i <= n; i++)
        {
            // Select positions belonging to the current parity group.
            // i & p checks whether the corresponding binary bit is 1.
            //
            // For Hamming(7,4):
            // If p = 1 (P1), XOR positions 1, 3, 5, 7
            // If p = 2 (P2), XOR positions 2, 3, 6, 7
            // If p = 4 (P4), XOR positions 4, 5, 6, 7
            //
            // For larger codes, the same rule automatically
            // selects positions for P8, P16, etc.

            if(i & p)
            {
                x ^= (s[i-1] - '0');
                // Convert character '0'/'1' into integer 0/1
                // Then XOR it with the current result.
            }
        }

        // Expected XOR result:
        // Even parity -> 0
        // Odd parity  -> 1

        int expected = (type == 'E') ? 0 : 1;

        // If actual XOR does not match expected parity,
        // this parity check has failed.
        if(x != expected)
        {
            syndrome += p;
        }
    }

    // Syndrome = 0 means no error was detected.
    if(syndrome == 0)
    {
        cout << "No error detected";
    }

    // Otherwise, syndrome gives the position of the single-bit error.
    else if(syndrome <= n)
    {
        cout << "Error at position: " << syndrome << endl;

        // Flip the incorrect bit:
        // 0 becomes 1, and 1 becomes 0.
        s[syndrome-1] =
            (s[syndrome-1] == '0') ? '1' : '0';

        cout << "Corrected codeword: " << s;
    }
    else
    {
        cout << "Invalid syndrome";
    }

    return 0;
}
