#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "colorPalette.h"

using namespace std;

// Function 
// Functions: Prototypes with int, bool, and void return types
int getNumber(string prompt, int minimum, int maximum);
bool askAgain();
void displayComparison(const ColorPalette& palette, int firstColor, int secondColor);
void saveComparison(const ColorPalette& palette, int firstColor, int secondColor, int& comparisonsSaved);

int main() {
// Classes: Creating a ColorPalette object
  ColorPalette palette;

// Variables: Multiple variables and data types (int and bool)
  int comparisonsSaved = 0;
  bool inputEnded = false;

// Console Output: Displays information using cout
  cout << "These are sample rules, not a verified accessibility test." << endl;
 
// Iteration: Do-while loop
 do {
  cout << "Choose a vision type:" << endl;
  cout << "1 = Original" << endl;
  cout << "2 = Protanopia (Definition:type of red-green color vision deficiency)" << endl;
  cout << "3 = Deuteranopia(Definition:type of red-green color vision deficiency )" << endl;
  cout << "4 = Tritanopia (Definition:rare type of blue-yellow color vision deficiency)" << endl;

 // Functions: Function call
  int visionChoice = getNumber("Enter your choice: ", 1, 4);
  if (visionChoice == -1) {
    break;
  }

  if (!palette.setVisionType(visionChoice)) {
   cout << "Could not select that vision type." << endl;
   continue;
  }
  
  // I added this code to making more visually pleasing when you run 
  cout << " " << endl; 

  cout << "Choose two colors:" << endl;

  // Functions: Function calls
  for (int i = 1; i <= palette.getColorCount(); i++) {
    cout << i << " = " << palette.getColorName(i) << endl;
  }

  int firstColor = getNumber("First color number: ", 1, palette.getColorCount());
  if (firstColor == -1) {
    break;
  }

  int secondColor = getNumber("Second color number: ", 1, palette.getColorCount());
  if (secondColor == -1) {
    break;
  }
  
  cout << " " << endl;

  // Functions: Function calls
  displayComparison(palette, firstColor, secondColor);
  saveComparison(palette, firstColor, secondColor, comparisonsSaved);
  
  if (palette.isHardToTellApart(firstColor, secondColor)) {
    vector<int> alternatives = palette.getAlternatives(firstColor);
   // Arrays/Vectors: Vector of integers
   cout << "Possible replacements for the second color:" << endl;
    cout << "Each listed pair is not flagged by the current rules." << endl;

    // Iteration: Range-based for loop
    for (int color : alternatives) {
     cout << color << " = " << palette.getColorName(color) << endl;
    }

   // Iteration: While loop
    while (true) {
      int replacement = getNumber( "Try a listed color number, or enter 0 to keep your pair: ",0, palette.getColorCount());

      if (replacement == -1) {
       inputEnded = true;
       break;
      }
      else if (replacement == 0) {
       break;
      }
      else if (palette.isHardToTellApart(firstColor, replacement)) {
        cout << "That pair is still flagged. Choose a listed color."<< endl;
      }
      else {
        cout << "Comparison using your replacement:" << endl;

        displayComparison(palette, firstColor, replacement);
        saveComparison(palette, firstColor, replacement, comparisonsSaved);
        break;
      }
    }
  }

  if (inputEnded) {
   break;
  }
 } while (askAgain());

 cout << "Total comparisons saved: " << comparisonsSaved << endl;

 cout << " " << endl;

 return 0;
}

// Passed by value: these parameters are local copies of the arguments.
// Returns -1 if input ends; otherwise returns a validated menu number.
// Functions: Definition, pass-by-value, and int return type

int getNumber(string prompt, int minimum, int maximum) {
// Variables: String, int, and char data types
    string line;
    int choice = 0;
    char extra = '\0';

  while (true) {
    cout << prompt;
    if (!getline(cin, line)) {
     return -1;
    }
    // Check the entire line so entries such as 2abc or 1.5 are rejected.
    istringstream input(line);
    if ((input >> choice) && !(input >> extra) && choice >= minimum && choice <= maximum) {
     return choice;
    }

   cout << "Please enter a whole number from " << minimum << " to " << maximum << "." << endl;
  }
}

// Functions: Definition with bool return type
bool askAgain() {
  string response;

  while (true) {
    cout << "\nWould you like another comparison? (y/n): ";

    if (!getline(cin, response)) {
       return false;
    }

    if (response == "y" || response == "Y") {
      return true;
    }
    else if (response == "n" || response == "N") {
     return false;
    }

    cout << "Please choose y or n." << endl;
  }
}

// const reference: reads the original object without copying or changing it.
// Functions: Pass-by-const-reference and void return type
void displayComparison(const ColorPalette& palette, int firstColor, int secondColor) {
  cout << "Vision type: " << palette.getVisionName() << endl;
  cout << "Colors: " << palette.getColorName(firstColor) << " and " << palette.getColorName(secondColor) << endl;

  if (palette.isHardToTellApart(firstColor, secondColor)) {
   cout << "Result: These colors may be difficult to distinguish." << endl;
  }
 else {
   cout << "Result: This pair is not flagged by the current rules." << endl;
  }

  cout << "Design option: Label the first item A and the second item B,"<< endl;
  cout << "or give them different patterns so color is not the only clue." << endl;
}

// Functions: Pass-by-reference allows comparisonsSaved to change
void saveComparison(const ColorPalette& palette, int firstColor, int secondColor, int& comparisonsSaved) {
  fstream file;
  file.open("colorPairs.txt", ios::out | ios::app);

  if (!file.is_open()) {
   cout << "Could not save the comparison." << endl;
   return;
  }

  file << "Vision type: " << palette.getVisionName() << endl;
  file << "Colors: " << palette.getColorName(firstColor) << " and " << palette.getColorName(secondColor) << endl;

  if (palette.isHardToTellApart(firstColor, secondColor)) {
   file << "Result: May be difficult to distinguish" << endl;
  }
  else {
    file << "Result: Not flagged by current rules" << endl;
  }

 file << "Design option: Use labels A/B or different patterns." << endl;
 file << "Sample rules only; not a verified accessibility test." << endl;
 file << endl; 
 file.close();

  if (!file) {
    cout << "Could not finish saving the comparison." << endl;
    return;
  }
  
  comparisonsSaved++;
  cout << "Comparison saved to colorPairs.txt" << endl;
}