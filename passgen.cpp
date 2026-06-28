#include <iostream>
#include <ctime>
#include <cmath>
#include <fstream>
using namespace std;

int main(int argc, char* argv[]) {
ifstream urandom("/dev/urandom");
string weak;
string medium;
string strong;
int length;
for (int i = 1; i < argc; i++) {
    if (string(argv[i]) == "-l" && i+1 < argc) {
    length = stoi(argv[i+1]);
}
}
string lower="abcdefghijklmnopqrstuvwxyz";
string upper="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
string digits="0123456789";
string pool = lower + upper + digits;
int seed;
urandom >> seed;
srand(seed);
string password = "";
for (int i=0; i<length; i++) {
    password += pool[rand() % pool.length()];
}
double entropy = log2(pool.size()) * length;
cout << password << endl;
cout << "Entropy: " << entropy << " bits" << endl;
cout << "Your password is ";
if (entropy < 28) {
    cout << "weak" << endl;
} else if (entropy < 36) {
    cout << "medium" << endl;
} else {
    cout << "strong" << endl;
}


return 0;
}


