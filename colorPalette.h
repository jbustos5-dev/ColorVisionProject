#ifndef COLOR_PALETTE_H
#define COLOR_PALETTE_H

#include <string>
#include <vector>


// Stores the selected vision type and provides sample color-pair rules.
// Classes: User-created ColorPalette class

class ColorPalette {
// Classes: Encapsulation using private data members

private:
// Variables: Private data members

int visionType;
// Arrays/Vectors: Vector of strings

 std::vector<std::string> colorNames;
// Classes: Public access specifier

public:
// Classes: Constructor declaration

  ColorPalette();
// Functions: Member function prototypes

// Invalid choices leave the current vision type unchanged.
  bool setVisionType(int newVisionType);
  std::string getVisionName() const;
  int getColorCount() const;
  std::string getColorName(int colorChoice) const;

// Color numbers must come from the valid color menu.
  bool isHardToTellApart(int firstColor, int secondColor) const;
  std::vector<int> getAlternatives(int firstColor) const;
};

#endif
