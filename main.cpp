#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

// Function prototypes
string getVisionName(int visionType);
string getColorAppearance(int colorChoice, int visionType);
bool isHardToTellApart(int visionType, int firstColor, int secondColor);
void saveComparison(string visionName, string firstColorName, string secondColorName, bool difficult,int& comparisonsSaved);

int main() {
    vector<string> colorNames = {
        "Red", "Blue", "Green", "Yellow", "Orange", "Purple"
        // Color Red:#FF0000, //Blue:#0000FF, //Green:#008000, //Yellow:#FFFF00, //Orange:#FFA500, //Purple:#9D00FF 
    };

    int playerDecision = 0;
    int firstColor = 0;
    int secondColor = 0;
    int comparisonsSaved = 0;
    char differentResponse = 'N'; 

    do {
        do {
            //Pic of the Color Vision Deficiency Palette 
            cout << "Pic of the Color Vision Deficiency Palette " << endl;
            cout << "1 = Original" << endl;
            cout << "2 = Prot" << " (Protanopia) " << endl;
            cout << "3 = Deut" << " (Deuteranopia) " << endl;
            cout << "4 = Tryt" << " (Tritanopia) " << endl;
            cout << "Input the number you chose: " << endl;

            if (!(cin >> playerDecision)) {
                cin.clear(); // Clears the input error
                cin.ignore(1000, '\n');// Removes invalid input
                playerDecision = 0; // Marks the choice as invalid
            }
        } while (playerDecision < 1 || playerDecision > 4);

        //First Option
        do {
            cout << " " << endl; // I added this code to making more visually pleasing when you run 
            cout << "Pick your first color!" << endl;
            for (int i = 0; i < static_cast<int>(colorNames.size()); i++) {
                cout << i + 1 << " = " << colorNames[i] << endl;
            }
            cout << "Enter the Color of your choice by entering the number: " << endl;

            if (!(cin >> firstColor)) {
                cin.clear();
                cin.ignore(1000, '\n');
                firstColor = 0;
            }
        } while (firstColor < 1 || firstColor > 6);

        //Second Option 
        do {
            cout << " " << endl;
            cout << "Pick your second color!" << endl;
            for (int i = 0; i < static_cast<int>(colorNames.size()); i++) {
                cout << i + 1 << " = " << colorNames[i] << endl;
            }
            cout << "Enter the Color of your choice by entering the number : " << endl;

            if (!(cin >> secondColor)) {
                cin.clear();
                cin.ignore(1000, '\n');
                secondColor = 0;
            }
        } while (secondColor < 1 || secondColor > 6);

        // Display color descriptions based for First color,Second color 
        cout << " " << endl; 
        cout << "You selected " << getVisionName(playerDecision) << "." << "This is what they see." << endl;

        //First 
        cout << " " << endl; 
        cout << "First color: " << colorNames[firstColor - 1] << endl;
        cout << "Original: " << getColorAppearance(firstColor, 1) << endl;
        cout << "Prot: " << getColorAppearance(firstColor, 2) << endl;
        cout << "Deut: " << getColorAppearance(firstColor, 3) << endl;
        cout << "Tryt: " << getColorAppearance(firstColor, 4) << endl;
        
        //Second 
        cout << " " << endl;
        cout << "Second color: " << colorNames[secondColor - 1] << endl;
        cout << "Original: " << getColorAppearance(secondColor, 1) << endl;
        cout << "Prot: " << getColorAppearance(secondColor, 2) << endl;
        cout << "Deut: " << getColorAppearance(secondColor, 3) << endl;
        cout << "Tryt: " << getColorAppearance(secondColor, 4) << endl;
      

        // Pass choices by value; bool returns true or false.
        bool difficult = isHardToTellApart(playerDecision, firstColor, secondColor);

        cout << " " << endl;
        cout << "Color comparison result: " << endl;
        if (difficult == true) {
            cout << "These colors may be difficult to distinguish." << endl;
            cout << "Tip: Add labels or patterns so color is not the only clue." << endl;
        }
        else {
            cout << "This combination is not flagged by the current rules." << endl;
        }
        cout << "These are sample rules, not a verified accessibility test." << endl;

        // Save the result and update comparisonsSaved by reference.
        saveComparison(getVisionName(playerDecision),colorNames[firstColor - 1],colorNames[secondColor - 1],difficult, comparisonsSaved);

        cout << " " << endl;
        
        do {
            cout << "Would you like to pick a different option of seeing color? (y)es or (n)o: ";
            cin >> differentResponse;

            if (differentResponse >= 'a' && differentResponse <= 'z') {
                differentResponse = differentResponse - 'a' + 'A';
            }

            if (differentResponse != 'Y' && differentResponse != 'N') {
                cout << "Please choose y or n" << endl;
            }
        } while (differentResponse != 'Y' && differentResponse != 'N');

        cout << endl;
    } while (differentResponse == 'Y');

    cout << "Total comparisons saved: " << comparisonsSaved << endl;
    return 0;
}

// Return type: string. The vision type is passed by value.
string getVisionName(int visionType) {
    switch (visionType) {
        case 1:
            return "Original";
            
        case 2:
            return "Protanopia";

        case 3:
            return "Deuteranopia";

        case 4:
            return "Tritanopia";

        default:
            return "Unknown";
    }
}

string getColorAppearance(int colorChoice, int visionType) {
    vector<string> originalColors = {
        "Red", "Blue", "Green", "Yellow", "Orange", "Purple" 
    };
    vector<string> protColors = {
        "light brown", "darker blue", "Grey Broen", "Bossy Glossy", "warm, medium-light shade of yellow-orange", "slightly darkest blue" 
    };
    vector<string> deutColors = {
        "brown", "darker blue", "Brown", "Bossy Glossy","Slightly dark orange", "slightly darkest blue"
    };
    vector<string> trytColors = {
        "light red", "greenish gray fusion", "Dark Teal", "Very light pink","Light Pink", "Brown" 
    };

    // User choices start at 1; vector indexes start at 0.
    if (colorChoice < 1 || colorChoice > 6) {
        return "Invalid color";
    }
    if (visionType == 1) {
        return originalColors[colorChoice - 1];
    }
    else if (visionType == 2) {
        return protColors[colorChoice - 1];
    }
    else if (visionType == 3) {
        return deutColors[colorChoice - 1];
    }
    else if (visionType == 4) {
        return trytColors[colorChoice - 1];
    }

    return "Invalid vision type";
}

// Return type: bool. All three int parameters are passed by value.
bool isHardToTellApart(int visionType, int firstColor, int secondColor) {
    if (firstColor == secondColor) {
        return true;
    }

    bool redAndGreen = (firstColor == 1 && secondColor == 3) || (firstColor == 3 && secondColor == 1);
    bool blueAndPurple = (firstColor == 2 && secondColor == 6) ||  (firstColor == 6 && secondColor == 2);
    bool yellowAndOrange = (firstColor == 4 && secondColor == 5) ||  (firstColor == 5 && secondColor == 4);

    if (visionType == 2 || visionType == 3) {
        if (redAndGreen || blueAndPurple) {
            return true;
        }
    }
    else if (visionType == 4) {
        if (yellowAndOrange) {
            return true;
        }
    }

    return false;
}

// 111  Save the result and update comparisonsSaved by reference.
void saveComparison(string visionName, string firstColorName, string secondColorName, bool difficult,int& comparisonsSaved) {
    fstream file;
    file.open("colorPairs.txt", ios::out | ios::app);

    if (file.is_open()) {
        file << "Vision type: " << visionName << endl;
        file << "Colors: " << firstColorName << " and " << secondColorName << endl;

        if (difficult == true) {
            file << "Result: May be difficult to distinguish" << endl;
        }
        else {
            file << "Result: Not flagged by current rules" << endl;
        }

        file.close();
        file << endl;
        comparisonsSaved++;
        cout << "Comparison saved to colorPairs.txt" << endl;
    }

    else {
        cout << "Could not save the comparison." << endl;
    }
}

