

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, w;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> w;

    int i = 0;

    while(i < n)
    {
        cout << "\nSending frames: ";

        // Send all frames in the current window
        for(int j = i; j < min(i+w, n); j++)
        {
            cout << j << " ";
        }

        int ack;
        cout << "\nEnter last correctly received frame: ";
        cin >> ack;

        // Move forward if frames are acknowledged
        if(ack >= i && ack < min(i+w, n))
        {
            i = ack + 1;
        }
        else
        {
            cout << "Invalid ACK. Retransmitting window.";
        }
    }

    cout << "\nAll frames sent successfully!";

    return 0;
}

