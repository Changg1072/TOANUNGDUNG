#include <iostream>
#include <cmath>
using namespace std;

double f(double x) 
{
    double fx = exp(4 * x) - 2 * x*x - 5 * x*x*x;
    return fx * fx + 2 * x*x*x*x;
}

double gradient(double x) 
{
    double fx = exp(4 * x) - 2 * x*x - 5 * x*x*x;
    double dfx = 4 * exp(4 * x) - 4 * x - 15 * x*x;
    return 2 * fx * dfx + 8 * x*x*x;
}

void gradientDescent(double x, double learningRate, int iterations) 
{
    for (int i = 0; i < iterations; i++) 
    {
        if (isnan(x) || isinf(x)) break;
        double grad = gradient(x);
        if (abs(grad) < 1e-6) break;
        x -= learningRate * grad;

        cout << "Iteration " << i + 1 
             << ": x = " << x 
             << ", f(x) = " << f(x) 
             << ", f'(x) = " << grad << endl;
    }
}

void MomentumGradientDescent(double x, double learningRate, int iterations, double momentum) 
{
    double velocity = 0.0;
    for (int i = 0; i < iterations; i++) 
    {
        if (isnan(x) || isinf(x)) break;
        double grad = gradient(x);
        if (abs(grad) < 1e-6) break;
        velocity = momentum * velocity - learningRate * grad;
        x += velocity;

        cout << "Iteration " << i + 1 
             << ": x = " << x 
             << ", f(x) = " << f(x) 
             << ", f'(x) = " << grad << endl;
    }
}

void stochasticGradientDescent(double x, double learningRate, int iterations) 
{
    for (int i = 0; i < iterations; i++) 
    {
        if (isnan(x) || isinf(x)) break;
        double grad = gradient(x);
        if (abs(grad) < 1e-6) break;
        x -= learningRate * grad;

        cout << "Iteration " << i + 1 
             << ": x = " << x 
             << ", f(x) = " << f(x) 
             << ", f'(x) = " << grad << endl;
    }
}

int main() 
{
    double initialX = 1.0;
    double learningRate = 1e-5;
    int iterations = 200;

    cout << "Gradient Descent:" << endl;
    gradientDescent(initialX, learningRate, iterations);
    cout << "Momentum Gradient Descent:" << endl;
    MomentumGradientDescent(initialX, learningRate, iterations, 0.9);
    cout << "Stochastic Gradient Descent:" << endl;
    stochasticGradientDescent(initialX, learningRate, iterations);
}