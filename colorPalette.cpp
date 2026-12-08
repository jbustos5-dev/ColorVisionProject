#include "colorPalette.h"
ColorPalette::ColorPalette()
  : visionType(1),
  colorNames({"Red", "Blue", "Green", "Yellow", "Orange", "Purple"}) {}

// Passed by value: changing newVisionType would not change the caller's choice.
bool ColorPalette::setVisionType(int newVisionType) {
  if (newVisionType < 1 || newVisionType > 4) {
   return false;
  }

  visionType = newVisionType;
  return true;
}

std::string ColorPalette::getVisionName() const {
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

int ColorPalette::getColorCount() const {
 return static_cast<int>(colorNames.size());
}

std::string ColorPalette::getColorName(int colorChoice) const {
  if (colorChoice < 1 || colorChoice > getColorCount()) {
   return "Invalid color";
  }
  return colorNames[colorChoice - 1];
}

// version 2.
bool ColorPalette::isHardToTellApart(int firstColor, int secondColor) const {
  if (firstColor == secondColor) {
    return true;
  }

  bool redAndGreen = (firstColor == 1 && secondColor == 3) || (firstColor == 3 && secondColor == 1);  
  bool blueAndPurple = (firstColor == 2 && secondColor == 6) || (firstColor == 6 && secondColor == 2);
  bool yellowAndOrange = (firstColor == 4 && secondColor == 5) || (firstColor == 5 && secondColor == 4);

  if (visionType == 2 || visionType == 3) {
    return redAndGreen || blueAndPurple;
  }
  else if (visionType == 4) {
    return yellowAndOrange;
  }

  return false;
}

std::vector<int> ColorPalette::getAlternatives(int firstColor) const {
  std::vector<int> alternatives;

  if (firstColor < 1 || firstColor > getColorCount()) {
   return alternatives;
  }

  for (int candidate = 1; candidate <= getColorCount(); candidate++) {
    if (!isHardToTellApart(firstColor, candidate)) {
      alternatives.push_back(candidate);
    }
  }
  
  return alternatives;
}
