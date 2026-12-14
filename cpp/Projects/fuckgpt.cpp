#include <iostream>
#include <string>
#include <thread>
#include <chrono>

void clear() {
        std::cout << "\033[2J\033[H" << std::flush;
}

int main() {
        using namespace std;

        clear();

        string input;
        string answer;

        cout << "Welcome to the FuckGPT" << endl << endl;
        cout << "Enter your question: " << endl << endl;
        getline(cin, input);

        clear();

        cout << "Before you use this app, please complete this little survey." << endl;
        cout << "You can use whatever you want after this survey." << endl << endl;
        cout << "Q1: " << input << endl << endl;
        cout << "Your answer: " << endl;
        getline(cin, answer);

        clear();

        cout << "Deep thinking..." << endl;
        this_thread::sleep_for(chrono::seconds(3));
        clear();

        cout << "You: " << input << endl << endl;
        cout << "----------------------------------------------------------------" << endl << endl;
        cout << "FuckGPT: " << answer << endl << endl;

        return 0;
}