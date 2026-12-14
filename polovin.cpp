#include <iostream>
#include <cmath>

using namespace std;

double func(double x)
{
    return 0.25 * pow(x, 3) + x - 1.2502;
}

void decision(double& x0, double& x1)
{
    if (func(x0)*func((x1+x0)/2) < 0) x1 = (x1+x0)/2;
    else x0 = (x1+x0)/2;
}

int main()
{
    double x0,x1,e=0.000001;
    cin >> x0 >> x1;
    while (x1 - x0 > e) decision(x0, x1);
    cout << x0 << ' ' <<  x1;
    return 0;
}

