#include <iostream> // Need this for cin and cout
#include <string>   // Needed for using text strings
#include <cctype>   // Using this for toupper() so 'd' becomes 'D'
#include <iomanip>  // Added later to format the output to 2 decimal places

using namespace std;

// Function to ask the user how far they drove
double getDistance() {
    double distance;
    cout << "Enter the distance travelled in miles: ";
    
    // Keeps asking if they type a letter or a negative number
    while (!(cin >> distance) || distance < 0) {
        cout << "Invalid input. Please enter a positive number: ";
        cin.clear(); // Clears the error flag
        cin.ignore(1000, '\n'); // Clears the bad input so it doesn't loop forever
    }
    return distance; // Sends the acceptable number back
}

// Function to ask if they used petrol or diesel
char getFuelType() {
    char fuel;
    cout << "Enter fuel type (D for Diesel, P for Petrol): ";
    
    // Loop until response gets a 'D' or a 'P'
    while (cin >> fuel) {
        fuel = toupper(fuel); // Accepts lowercase letters and convert to uppercase
        
        if (fuel == 'D' || fuel == 'P') {
            break; // Stops the loop if they entered a valid fuel type
        }
        cout << "Invalid fuel type. Please enter D or P: "; // Asks again if they didn't enter a valid fuel type
    }
    return fuel; 
}

// Calculates the actual CO2 pollution
double calcEmissions(double distance, char fuel) {
    // First figure out how many litres of fuel was burned
    // As per instructions, fuel use is 9.66 litres per 100 miles
    double litresUsed = (distance / 100.0) * 9.66;
    
    // Multiply by the right pollution factor based on the fuel they picked based on predefined conditions
    if (fuel == 'D') {
        return litresUsed * 2.68; // Diesel creates 2.68kg of CO2
    } else {
        return litresUsed * 2.31; // Petrol creates 2.31kg of CO2
    }
}

int main() {
    // Print a title for the app
    cout << "CO2 Emissions Calculator\n";
    cout << "------------------------\n";
    
    // Get the variables from the functions above
    double dist = getDistance();
    char fuel = getFuelType();
    
    // Do the math
    double emissions = calcEmissions(dist, fuel);
    
    // Show the user the final answer
    cout << "The emission for your journey is " << fixed << setprecision(2) << emissions << " kg CO2.\n";
    
    return 0; // End of programme
}