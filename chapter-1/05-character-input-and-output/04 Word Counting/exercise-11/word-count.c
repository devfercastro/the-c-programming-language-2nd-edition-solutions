#include <stdio.h>

#define IN 1  /* inside a word */
#define OUT 0 /* outside a word */

/* count lines, words, and characters in input */
int main() {
  int c, nline, nwords, nchars, state;

  state = OUT;
  nline = nwords = nchars = 0;

  while ((c = getchar()) != EOF) {
    ++nchars;
    if (c == '\n')
      ++nline;
    if (c == ' ' || c == '\n' || c == '\t')
      state = OUT;
    else if (state == OUT) {
      state = IN;
      ++nwords;
    }
  }

  printf("New lines: %d, Words: %d, Characters: %d", nline, nwords, nchars);
}
