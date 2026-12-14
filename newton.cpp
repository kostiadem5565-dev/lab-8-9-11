#include <iostream>
#include <cmath>

using namespace std;

double func(double x)
{
    return 0.25 * pow(x, 3) + x - 1.2502;
}
double funcP(double x)
{
    return 0.75 * pow(x,2) + 1;
}
double funcPP(double x) 
{
    return 1.5 * x;
}
double rand(double a, double b)
{
    for (double i = a; i < b; i++)
    {
        if (func(i) * funcPP(i) > 0) return i;
    }
    return a;
}

int main()
{
    double x0, x1, e = 0.000001;
    cin >> x0 >> x1;
    x0 = rand(x0, x1);
    do 
    {
    x0 = x1;
    x1 = x0 - func(x0) / funcP(x0);
    } while (abs(x1 - x0) > e);

    cout << x0;
    return 0;
}