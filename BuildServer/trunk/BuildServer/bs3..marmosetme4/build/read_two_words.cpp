#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>
using namespace std;

int main()
{
    cout << "This program will add two odd positive nunbers." << endl;
    int x = 0, y = 0;
    
    cout << "Enter the first odd positive number: " << endl;
    cin >> x;
    while (x % 2 == 0 or x <=0)
    {
        cout << "Enter the first odd positive number" << endl;
        cin >> x;
    }
    while (y % 2 == 0 or y <=0)
    {
        cout << "Enter the second odd positive number" << endl;
        cin >> y;
    }
    cout << "The sum of the entered number is " << x + y << endl;
    return EXIT_SUCCESS;
    
}
