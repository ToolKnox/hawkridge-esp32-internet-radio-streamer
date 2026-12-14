
// Class for creating custom character display renderings 
// in 4 digit, 7 segment LED displays
// 2024 Gord Payne
// define the display pins in main class

uint8_t data[] = { 0, 0, 0, 0 };// array for each digit display
// possible letters / numbers/ characters to be rendered
String letnum = " AbCcdEFfGHhIJLnOoPrStUuY1234567890-_";

// segment map values for each of the above characters.
int segVal[] = {
  0, 119, 124, 57, 88, 94,
  121,113, 113, 61, 118, 116,
  6, 14, 56, 84, 63, 92, 115, 80, 109, 120, 62, 28,
  102, 6, 91, 79, 102, 109, 125, 7, 255, 111, 63, 64, 8
};


void renderText(String textIn) {// create the display rendering of the string
  //reset the array to empty
  for (int j = 0; j < 4; j++) {// clear out the display
    data[j] = 0;
  }
  for (int i = 0; i < textIn.length(); i++) {
    int  ndx = letnum.indexOf(textIn.charAt(i));
    if (ndx >= 0) {
      data[i] = segVal[ndx]; 
    } else{
      data[i] = 0;// character is not renderable on LED segment
    }
  }
  display.clear();
  display.setSegments(data);
}
