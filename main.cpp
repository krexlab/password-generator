#include <iostream>
#include <random>
#include <string>
using namespace std;

class PasswordGenerator {
private:
  string lowercase = "abcdefghijklmnopqrstuvwxyz";
  string uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  string numbers = "0123456789";
  string symbols = "!@#$%^&*()_+-=[]{}|;:,.<>?";

  random_device rd;
  mt19937 gen;

public:
  PasswordGenerator() : gen(rd()) {}

  string generate(int length, bool includeUpper = true,
                  bool includeNumbers = true, bool includeSymbols = true) {

    string charset = lowercase;
    if (includeUpper)
      charset += uppercase;
    if (includeNumbers)
      charset += numbers;
    if (includeSymbols)
      charset += symbols;

    uniform_int_distribution<> dis(0, charset.size() - 1);

    string password;
    for (int i = 0; i < length; ++i) {
      password += charset[dis(gen)];
    }

    return password;
  }
};

int main() {
  PasswordGenerator generator;
  int length;
  cout << "Enter the desired password length: ";
  cin >> length;

  bool includeUpper, includeNumbers, includeSymbols;
  cout << "Include uppercase letters? (1 for yes, 0 for no): ";
  cin >> includeUpper;
  cout << "Include numbers? (1 for yes, 0 for no): ";
  cin >> includeNumbers;
  cout << "Include symbols? (1 for yes, 0 for no): ";
  cin >> includeSymbols;

  string password =
      generator.generate(length, includeUpper, includeNumbers, includeSymbols);
  cout << "Generated password: " << password << endl;

  return 0;
}