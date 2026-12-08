#how the other person sees the color.

## Description

version 3.0 Updates
Version 3 adds a ColorPalette class to store the six color names, track the selected vision type, and apply the comparison rules. The vision menu now includes brief definitions of Protanopia, Deuteranopia, and Tritanopia. The program displays the result for the selected pair in place of the individual color descriptions.

If a pair is flagged, the program suggests replacements for the second color. Choose a listed color to see the new result or enter 0 to keep the original pair. For example, in Protanopia mode, you can replace Green with Blue after the program flags Red and Green. The program saves the original comparison and any replacement comparison to colorPairs.txt.

Version 3 fixes a bug that tried to write a blank line after closing the results file. The saved count now increases only after a successful save. The program also rejects invalid entries such as 2abc and exits cleanly when input ends.

## Developer

Jayro Bustos

## Example

To run the program, give the following commands: 

```
g++ --std=c++11 *.cpp -o cvp
./cvp
```

These are sample rules, not a verified accessibility test.
Choose a vision type:
1 = Original
2 = Protanopia (Definition:type of red-green color vision deficiency)
3 = Deuteranopia(Definition:type of red-green color vision deficiency )
4 = Tritanopia (Definition:rare type of blue-yellow color vision deficiency)
Enter your choice: 2

Choose two colors:
1 = Red
2 = Blue
3 = Green
4 = Yellow
5 = Orange
6 = Purple
First color number: 1
Second color number: 3

Vision type: Protanopia
Colors: Red and Green
Result: These colors may be difficult to distinguish.
Design option: Label the first item A and the second item B,
or give them different patterns so color is not the only clue.
Comparison saved to colorPairs.txt
Possible replacements for the second color:
Each listed pair is not flagged by the current rules.
2 = Blue
4 = Yellow
5 = Orange
6 = Purple
Try a listed color number, or enter 0 to keep your pair: 2
Comparison using your replacement:
Vision type: Protanopia
Colors: Red and Blue
Result: This pair is not flagged by the current rules.
Design option: Label the first item A and the second item B,
or give them different patterns so color is not the only clue.
Comparison saved to colorPairs.txt

Would you like another comparison? (y/n): n
Total comparisons saved: 2
```
Replace this with a copy-pasted example of the input/output of your program running.
```