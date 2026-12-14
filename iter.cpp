#include <iostream>
#include <cmath>

using namespace std;

double fi(double x)
{
    return 1.2502 - 0.25 * pow(x, 3);
}

int main()
{
    double x0, x1, e = 0.000001;
    cin >> x0 >> x1;
    x1 = (x0 + x1) / 2;
    do 
    {
        x0 = x1;
        x1 = fi(x0);
    } while (abs(x1 - x0) > e);

    cout << x1;
    return 0;
}
