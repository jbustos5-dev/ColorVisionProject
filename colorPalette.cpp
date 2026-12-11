#include "colorPalette.h"


// Classes: Constructor definition initializes data members
ColorPalette::ColorPalette()
  : visionType(1),

  // Arrays/Vectors: Vector initialization
  colorNames({"Red", "Blue", "Green", "Yellow", "Orange", "Purple"}) {}

 // Passed by value: changing newVisionType would not change the caller's choice.
 // -- Functions: Pass-by-value and bool return type
 bool ColorPalette::setVisionType(int newVisionType) {
  if (newVisionType < 1 || newVisionType > 4) {
   return false;
  }

  visionType = newVisionType;
  return true;
 }

 // Functions: String return type
 std::string ColorPalette::getVisionName() const {
 // Decisions: Switch statement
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

// Functions: Integer return type
int ColorPalette::getColorCount() const {
 return static_cast<int>(colorNames.size());
}

// Functions: Pass-by-value
std::string ColorPalette::getColorName(int colorChoice) const {
  if (colorChoice < 1 || colorChoice > getColorCount()) {
   return "Invalid color";
  }

  // Arrays/Vectors: Accessing vector elements
  return colorNames[colorChoice - 1];
}

// version 2.
bool ColorPalette::isHardToTellApart(int firstColor, int secondColor) const {
  if (firstColor == secondColor) {
    return true;
  }

  // Style: Descriptive variable names
  bool redAndGreen = (firstColor == 1 && secondColor == 3) || (firstColor == 3 && secondColor == 1);  
  bool blueAndPurple = (firstColor == 2 && secondColor == 6) || (firstColor == 6 && secondColor == 2);
  bool yellowAndOrange = (firstColor == 4 && secondColor == 5) || (firstColor == 5 && secondColor == 4);
  
  // Decisions: If and else if statements
  if (visionType == 2 || visionType == 3) {
    return redAndGreen || blueAndPurple;
  }
  else if (visionType == 4) {
    return yellowAndOrange;
  }

  return false;
}

// Functions: Vector return type
std::vector<int> ColorPalette::getAlternatives(int firstColor) const {
  //Arrays/Vectors: Creating a vector
  std::vector<int> alternatives;


  if (firstColor < 1 || firstColor > getColorCount()) {
   return alternatives;
  }
   //Iteration: For loop
  for (int candidate = 1; candidate <= getColorCount(); candidate++) {
    if (!isHardToTellApart(firstColor, candidate)) {
      alternatives.push_back(candidate);
    }
  }
  
  return alternatives;
}
