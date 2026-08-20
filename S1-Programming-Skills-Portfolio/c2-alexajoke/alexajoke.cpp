#include <iostream> // Need this for cin and cout
#include <string>   // Needed for using text strings
#include <fstream>  // Needed for reading from a text file
#include <vector>   // Needed for storing the jokes in a list
#include <string>   // Needed for using text strings
#include <cstdlib>  // Needed for random number generation
#include <ctime>    // Needed for seeding the random number generator

using namespace std;

// Function to grab the jokes from the text file and put them in a list
bool fetchJokes(string fileName, vector<pair<string, string>>& jokeContainer) {
    ifstream myFile(fileName);
    
    // Stop if the file didn't open right
    if (!myFile.is_open()) {
        cout << "Error, couldn't open the text file!" << endl;
        return false;
    }

    string currentLine;
    
    // Reads through the text file line by line
    while (getline(myFile, currentLine)) {
        // Finds the position of the question mark
        size_t splitIndex = currentLine.find('?');
        
        // If it actually found a question mark, it then splits the sentence
        if (splitIndex != string::npos) {
            // Get everything up to and including the question mark
            string part1 = currentLine.substr(0, splitIndex + 1);
            // Get everything after the question mark
            string part2 = currentLine.substr(splitIndex + 1);
            
            // Save them together in the vector
            jokeContainer.push_back(make_pair(part1, part2));
        }
    }
    return true; // Successfully loaded!
}

// Function to pick a joke and show it to the user
void playJoke(vector<pair<string, string>>& jokeContainer) {
    // Picks a random number between 0 and the total number of jokes
    int pick = rand() % jokeContainer.size();          
    
    // Prints the setup (the first part of the pair)
    cout << "\n" << jokeContainer[pick].first << endl; 

    cout << "(Press Enter to see the punchline)";
    
    // Waits for them to press enter
    string pause;
    getline(cin, pause);                         

    // Prints the punchline (the second part of the pair)
    cout << jokeContainer[pick].second << "\n\n"; 
}

int main() {
    // Starts the randomizer using the current clock time
    srand(time(0));

    // Creates the vector to hold the pairs of setups and punchlines
    vector<pair<string, string>> myJokes;

    // Tries to load the file, and quit if it fails
    if (!fetchJokes("randomJokes.txt", myJokes)) {
        cout << "Exiting programne because jokes didn't load." << endl;
        return 1;
    }

    cout << "Alexa Joke Bot is ready!" << endl;
    cout << "Type 'Alexa, tell me a joke' or type 'quit' to close.\n" << endl;
    
    string userInput;
    
    // Keeps asking until they type quit
    while (true) {
        cout << "> ";
        getline(cin, userInput);

        if (userInput == "quit") {
            cout << "Goodbye!" << endl;
            break; 
        } else if (userInput == "Alexa, tell me a joke") {
            // Triggers the joke function
            playJoke(myJokes);
        } else {
            cout << "I didn't understand that. Try again.\n\n";
        }
    }

    return 0; 
}
