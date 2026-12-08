
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cout << "Enter number of frames: ";
    cin >> n;

    int i = 0;

    while(i < n)
    {
        cout << "\nSending Frame " << i << endl;

        int ack;
        cout << "ACK received? (1 = Yes, 0 = No): ";
        cin >> ack;

        if(ack == 1)
        {
            cout << "ACK received for Frame " << i << endl;
            i++;
        }
        else
        {
            cout << "ACK lost! Retransmitting Frame "
                 << i << endl;
        }
    }

    cout << "\nAll frames sent successfully!";

    return 0;
}
