// Exercise 1-20. Write a program detab that replaces tabs in the input with the
// proper number of blanks to space to the next tab stop. Assume a fixed set of
// tab stops, say every n columns. Should n be a variable or a symbolic
// parameter?
// I don't understand this shit, copy and paste from "C Answer Book"
#include <stdio.h>

// Should n be a variable or a symbolic parameter?
// idk
#define TABINC 4

int main(void) {
  int c, nb, pos;
  pos = 1;

  while ((c = getchar()) != EOF) {
    // detab
    if (c == '\t') {
      // from current colum get proper number of spaces to the next tabstop
      nb = TABINC - (pos - 1) % TABINC;
      // insert spaces
      while (nb--)
        putchar(' '), ++pos;
    }
    // reset on newline
    else if (c == '\n') {
      putchar(c);
      pos = 1;
    }
    // normal chars
    else
      putchar(c), ++pos;
  }
}
