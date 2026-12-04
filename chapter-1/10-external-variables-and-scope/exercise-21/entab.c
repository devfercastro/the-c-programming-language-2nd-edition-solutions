// Exercise 1-21. Write a program entab that replaces strings of blanks by the
// minimum number of tabs and blanks to achieve the same spacing. Use the same
// tab stops as for detab. When either a tab or a single blank would suffice to
// reach a tab stop, which should be given preference?
// idk
//
// I have no idea of how to solve this, copy and paste from "C Answer Book"
#include <stdio.h>

#define TABINC 4

int main(void) {
  setvbuf(stdout, NULL, _IONBF, 0);
  int c, nb, nt, pos;

  nb = nt = 0;
  for (pos = 1; (c = getchar()) != EOF; ++pos) {
    if (c == ' ') {
      // count spaces unless it lands at the end of a tabstop
      if (pos % TABINC != 0)
        ++nb;
      // at the end of a tabstop convert spaces on tabs and reset spaces count
      else
        nb = 0, ++nt;
    } else {
      // insert tabs first
      for (; nt > 0; --nt)
        putchar('\t');

      // if tab follows spaces, discard them
      if (c == '\t') /* forget the blank(s) */
        nb = 0;
      else /* output blank(s) */
        // then insert the remaining spaces
        for (; nb > 0; --nb)
          putchar(' ');

      // and finally insert the normal char
      putchar(c);

      // on newline reset
      if (c == '\n')
        pos = 0;

      // edge case to not screw the current position tracking when a
      // literal tab is encounter
      // (pos - 1) % TABINC get how far past the prev stop are we
      // (TABINC - piece1) get how many positions to jump forward
      // piece2 - 1 compensates the for..loop position increment
      else if (c == '\t')
        pos += (TABINC - (pos - 1) % TABINC) - 1;
    }
  }
}
