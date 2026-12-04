// Exercise 1-14. Write a program to print a histogram of the frequencies of
// different characters in its input.
#include <stdio.h>

#define BUFFER 256

int main(void) {
  int char_count[BUFFER] = {0};
  int c = 0;

  while ((c = getchar()) != EOF) {
    if (c >= 'a' && c <= 'z') // Counts only letters
      ++char_count[c];
    if (c >= '0' && c <= '9') // Counts only nums
      ++char_count[c];
  }

  // draws histogram
  for (int row = 0; row < BUFFER; ++row) {
    int current_count = char_count[row];

    // Skip characters with zero aparitions
    if (current_count == 0)
      continue;

    // y-axis current char indicator
    printf("%c | ", row);

    // x-axis asterisk
    int j = 0;
    for (; j < current_count; ++j) {
      printf("*");
    }

    // total asterisks for clearance
    printf(" (%d)", j);

    printf("\n");
  }
}
