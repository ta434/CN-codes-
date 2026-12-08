

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, w;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> w;

    vector<int> ack(n, 0);

    int i = 0;

    while(i < n)
    {
        cout << "\nSending frames: ";

        // Send unacknowledged frames in the window
        for(int j = i; j < min(i+w, n); j++)
        {
            if(ack[j] == 0)
                cout << j << " ";
        }

        // Take acknowledgement for each frame
        for(int j = i; j < min(i+w, n); j++)
        {
            if(ack[j] == 0)
            {
                int a;
                cout << "\nACK for Frame " << j
                     << " (1 = Yes, 0 = No): ";
                cin >> a;

                if(a == 1)
                    ack[j] = 1;
                else
                    cout << "Frame " << j
                         << " will be retransmitted.\n";
            }
        }

        // Slide window past consecutively acknowledged frames
        while(i < n && ack[i] == 1)
            i++;
    }

    cout << "\nAll frames sent successfully!";

    return 0;
}




