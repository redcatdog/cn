
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    // 1. Unipolar NRZ
    cout << "\n1. Unipolar NRZ: ";
    for (char bit : data)
    {
        if (bit == '1')
            cout << "+V ";
        else
            cout << "0 ";
    }

    // 2. Polar NRZ
    cout << "\n2. Polar NRZ: ";
    for (char bit : data)
    {
        if (bit == '1')
            cout << "+V ";
        else
            cout << "-V ";
    }

    // 3. NRZ Inverted (NRZ-I)
    cout << "\n3. NRZ Inverted: ";
    int level = 0;

    for (char bit : data)
    {
        if (bit == '1')
            level = !level;

        if (level == 1)
            cout << "+V ";
        else
            cout << "-V ";
    }

    // 4. Bipolar Encoding (AMI)
    cout << "\n4. Bipolar Encoding: ";
    int last = -1;

    for (char bit : data)
    {
        if (bit == '0')
            cout << "0 ";
        else
        {
            last = -last;

            if (last == 1)
                cout << "+V ";
            else
                cout << "-V ";
        }
    }

    // 5. Manchester Encoding
    cout << "\n5. Manchester Encoding: ";
    for (char bit : data)
    {
        if (bit == '1')
            cout << "L-H ";
        else
            cout << "H-L ";
    }

    // 6. Differential Manchester Encoding
    cout << "\n6. Differential Manchester: ";
    int current = 1;  // Initial level High

    for (char bit : data)
    {
        if (bit == '0')
            current = !current;

        cout << (current ? "H" : "L") << "-";

        current = !current;

        cout << (current ? "H " : "L ");
    }

    cout << endl;

    return 0;
}
