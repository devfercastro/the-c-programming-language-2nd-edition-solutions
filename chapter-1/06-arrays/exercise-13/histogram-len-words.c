// Exercise 1-13. Write a program to print a histogram of the lengths of words
// in its input. It is easy to draw the histogram with the bars horizontal; a
// vertical orientation is more challenging.
#include <stdio.h>
#define IN 1
#define OUT 0
#define MAX_WORD_LENGTH 20

int main(void) {
  int lengths_arr[MAX_WORD_LENGTH] = {0};
  int c, state, word_length;

  word_length = 0;
  state = OUT;

  while ((c = getchar()) != EOF) {
    if (c == ' ' || c == '\n' || c == '\t') {
      if (state == IN) {
        state = OUT;

        // ignore word if it's too long
        if (word_length <= MAX_WORD_LENGTH)
          // words of length 1 increase arr at index 0 and so on...
          lengths_arr[word_length - 1]++;

        word_length = 0;
      }
    } else {
      state = IN;

      word_length++;
    }
  }

  // If input finishes on a word, the above while loop will not execute the
  // logic to update `lengths_arr`
  if (state == IN && word_length > 0 && word_length <= MAX_WORD_LENGTH) {
    lengths_arr[word_length - 1]++;
  }

  printf("\nHORIZONTAL HISTOGRAM:\n");
  printf("Lengths | Count\n");
  // outer loop y-axis
  for (int i = 0; i < MAX_WORD_LENGTH; i++) {
    printf("  %2d    | ", i + 1);

    // inner loop x-axis
    for (int j = 0; j < lengths_arr[i]; j++) {
      printf("*");
    }
    printf("\n");
  }

  printf(
      "\nVERTICAL HISTOGRAM:\n\n**y-axis word count and x-axis lengths**\n\n");

  // get max for histogram height
  int max_length = 0;
  for (int i = 0; i < MAX_WORD_LENGTH; i++) {
    if (lengths_arr[i] > max_length)
      max_length = lengths_arr[i];
  }

  int columns = MAX_WORD_LENGTH; // histogram width
  int rows = max_length;

  // histogram is draw from top-left to bottom-right row by row
  // outer loop from top row to bottom row
  for (int i = rows; i > 0; i--) {
    // inner loop from left column to right column
    for (int j = 0; j < columns; j++) {
      if (j == 0)
        printf("%2d |", i); // y-axis current height indicator

      // asterisk for word length j+1 reaches row i
      if (lengths_arr[j] >= i)
        printf(" * ");

      else
        printf("   ");
    }
    printf("\n");
  }

  // x-axis separator line
  printf("    ");
  for (int i = 0; i < columns; i++) {
    printf("---");
  }

  // x-axis word length indicators
  printf("\n    ");
  for (int i = 0; i < columns; i++) {
    printf("%2d ", i + 1);
  }
}
