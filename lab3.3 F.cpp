#include <iostream>
#include "Payment.h"

using namespace std;

int main() {
    Payment p;

    cin >> p;

    cout << "\n--- RESULT ---\n";
    cout << p;

    cout << "\nNet salary: " << p.calcNet() << endl;
    cout << "Experience: " << p.calcExperience() << " years\n";

    return 0;
}