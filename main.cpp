#include <iostream>
#include <fstream>
#include <map>
#include <ctime>
#include <sstream>

using namespace std;

// Function to convert string to lowercase
string toLower(string str) {
    for (char &c : str) c = tolower(c);
    return str;
}

// Load learned responses from file
void loadResponses(map<string, string> &responses) {
    ifstream file("responses.txt");
    string question, answer;

    while (getline(file, question) && getline(file, answer)) {
        responses[question] = answer;
    }
    file.close();
}

// Save new response to file
void saveResponse(string question, string answer) {
    ofstream file("responses.txt", ios::app);
    file << question << endl;
    file << answer << endl;
    file.close();
}

// Get current date and time
void showDateTime() {
    time_t now = time(0);
    char *dt = ctime(&now);
    cout << "Current Date & Time: " << dt << endl;
}

// Simple calculator
void calculator(string input) {
    stringstream ss(input);
    double a, b;
    char op;

    ss >> a >> op >> b;

    if (ss.fail()) {
        cout << "❌ Invalid calculation format (try: 5 + 3)\n";
        return;
    }

    switch (op) {
        case '+': cout << "Result: " << a + b << endl; break;
        case '-': cout << "Result: " << a - b << endl; break;
        case '*': cout << "Result: " << a * b << endl; break;
        case '/':
            if (b != 0) cout << "Result: " << a / b << endl;
            else cout << "❌ Division by zero!\n";
            break;
        default:
            cout << "❌ Unknown operator!\n";
    }
}

// Tell a joke
void tellJoke() {
    cout << "😂 Why do programmers prefer dark mode?\n";
    cout << "Because light attracts bugs!\n";
}

int main() {
    map<string, string> responses;

    // Predefined responses
    responses["hello"] = "Hi there! 👋";
    responses["hi"] = "Hello! 😊";
    responses["how are you"] = "I'm just code, but I'm doing great!";
    responses["your name"] = "I'm TalkBuddy, your chatbot friend!";

    loadResponses(responses);

    string input;

    cout << "🤖 TalkBuddy Chatbot Started! (type 'exit' to quit)\n";

    while (true) {
        cout << "\nYou: ";
        getline(cin, input);

        string lowerInput = toLower(input);

        if (lowerInput == "exit") {
            cout << "👋 Goodbye!\n";
            break;
        }

        // Check for date/time
        if (lowerInput.find("time") != string::npos ||
            lowerInput.find("date") != string::npos) {
            showDateTime();
            continue;
        }

        // Check for joke
        if (lowerInput.find("joke") != string::npos) {
            tellJoke();
            continue;
        }

        // Check for calculation
        if (lowerInput.find("+") != string::npos ||
            lowerInput.find("-") != string::npos ||
            lowerInput.find("*") != string::npos ||
            lowerInput.find("/") != string::npos) {
            calculator(lowerInput);
            continue;
        }

        // Check in learned responses
        if (responses.find(lowerInput) != responses.end()) {
            cout << "Bot: " << responses[lowerInput] << endl;
        } else {
            cout << "🤖 I don't know how to respond to that.\n";
            cout << "Can you teach me? (yes/no): ";

            string choice;
            getline(cin, choice);

            if (toLower(choice) == "yes") {
                cout << "Enter response: ";
                string answer;
                getline(cin, answer);

                responses[lowerInput] = answer;
                saveResponse(lowerInput, answer);

                cout << "✅ Learned something new!\n";
            } else {
                cout << "No problem! 😊\n";
            }
        }
    }

    return 0;
}


