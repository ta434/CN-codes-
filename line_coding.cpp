#include <bits/stdc++.h>
using namespace std;

int main()
{
    cout << "Enter the number of bits: ";
    int n;
    cin >> n;

    vector<int> bits(n);
    for (int i = 0; i < n; i++)
    {
        cin >> bits[i];
    }

    // Unipolar NRZ
    cout << "1. Unipolar NRZ: ";
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == 1)
        {
            cout << 1 << " ";
        }
        else
        {
            cout << 0 << " ";
        }
    }

    // Polar NRZ
    cout << "\n2. Polar NRZ: ";
    for (int i = 0; i < n; i++)
    {
        cout << (bits[i] == 1 ? 1 : -1) << " ";
    }

    // NRZ-L
    cout << "\n3. NRZ-L: ";
    for (int i = 0; i < n; i++)
    {
        cout << (bits[i] == 1 ? 1 : -1) << " ";
    }

    cout << "\n4. NRZ-I: ";
    int level = -1;
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == 1)
        {
            level = -level;
        }
        cout << level << " ";
    }

    cout << "\n5. Bipolar AMI: ";
    int polarity = 1;
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == 0)
        {
            cout << "0 ";
        }
        else
        {
            cout << polarity << " ";
            polarity = -polarity;
        }
    }

    cout << "\n6. Manchester Encoding: ";
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == 0)
        {
            cout << "+1 -1 ";
        }
        else
        {
            cout << "-1 +1 ";
        }
    }

    cout << "\n7. Differential Manchester: ";
    int prev = 1;
    for (int i = 0; i < n; i++)
    {
        if (bits[i] == 0)
        {
            prev = -prev;
        }

        cout << prev << " ";
        prev = -prev;
        cout << prev << " ";
    }

    cout << endl;
    return 0;
}