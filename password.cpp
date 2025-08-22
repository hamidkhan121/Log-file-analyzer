#include <iostream>
#include <fstream>
#include <regex>
#include <string>
using namespace std;

int calculateScore(const string& password)
{
    int score = 0;

    // Length conditions
    if (password.length() >= 6) score++;
    if (password.length() >= 10) score++;
    if (password.length() >= 12) score += 2;

    // Character diversity
    if (regex_search(password, regex("[A-Z]"))) score++;       // Uppercase
    if (regex_search(password, regex("[a-z]"))) score++;       // Lowercase
    if (regex_search(password, regex("[0-9]"))) score++;       // Digit
    if (regex_search(password, regex("[^A-Za-z0-9]"))) score++; // Special char

    // Weak patterns
    if (regex_search(password, regex("password", regex_constants::icase))) score -= 2;
    if (regex_search(password, regex("1234"))) score -= 2;

    // Sequential common patterns
    if (regex_search(password, regex("abc|1234|qwerty", regex_constants::icase))) score -= 2;

    // Repeated characters (3+ same in a row)
    if (regex_search(password, regex("(.)\\1{2,}"))) score -= 2;

    return score;
}

string classifyStrength(int score)
{
    if (score < 3) return "Weak";
    else if (score <= 6) return "Medium";
    else return "Strong";
}

int main()
{
    string password;

    cout << "Enter the password: ";
    getline(cin, password);

    int score = calculateScore(password);
    string strength = classifyStrength(score);

    cout << "Password: " << password << endl;
    cout << "Score: " << score << endl;
    cout << "Strength: " << strength << endl;

    return 0;
}
