#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

int solveQuartic(double a, double b, double c, double x[]) {
    if (a == 0 && b == 0 && c == 0) return -1;
    if (a == 0 && b == 0) return 0;

    if (a == 0) {
        double y = -c / b;
        if (y < 0) return 0;
        x[0] = sqrt(y);
        x[1] = -sqrt(y);
        return 2;
    }

    double delta = b * b - 4 * a * c;
    if (delta < 0) return 0;

    double y1 = (-b + sqrt(delta)) / (2 * a);
    double y2 = (-b - sqrt(delta)) / (2 * a);

    int count = 0;
    if (y1 >= 0) {
        x[count++] = sqrt(y1);
        x[count++] = -sqrt(y1);
    }
    if (y2 >= 0 && y2 != y1) {
        x[count++] = sqrt(y2);
        x[count++] = -sqrt(y2);
    }
    return count;
}

struct TestCase {
    double a, b, c;
    int expectedCount; // số nghiệm kỳ vọng (-1 = vô số nghiệm)
};

int main() {
     vector<TestCase> tests = {
        {0, 0, 0, -1},   // Vô số nghiệm
        {0, 0, 5, 0},    // Vô nghiệm
        {0, 2, 3, 0},    // Bậc nhất, nghiệm âm
        {0, 2, -8, 2},   // Bậc nhất, nghiệm dương
        {1, 0, 1, 0},    // Δ < 0
        {1, -2, 1, 2},   // Δ = 0
        {1, -5, 4, 4},   // Δ > 0, 2 nghiệm dương
        {1, 1, -6, 2}    // Δ > 0, 1 nghiệm âm, 1 nghiệm dương
    };

    for (size_t i = 0; i < tests.size(); i++) {
        double x[4];
        int result = solveQuartic(tests[i].a, tests[i].b, tests[i].c, x);
        if (result == tests[i].expectedCount) {
            cout << "Test case " << i + 1 << " passed." << endl;
        } else {
            cout << "Test case " << i + 1 << " FAILED: expected "
                 << tests[i].expectedCount << " but got " << result << endl;
        }
    }
    return 0;
}
