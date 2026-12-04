// Exercise 1-17. Write a program to print all input lines that are longer than
// 80 characters.
#include <stdio.h>
#define MAXLINE 1000 /* maximum input line length */
#define TARGET 80

int getline_imp(char line[], int maxline);

/* print the longest input line */
int main(void) {
  int len;            /* current line length */
  char line[MAXLINE]; /* current input line */

  while ((len = getline_imp(line, MAXLINE)) > 0)
    if (len > TARGET) {
      printf("%s", line);
    }

  return 0;
}

/* getline: read a line into s, return length */
int getline_imp(char s[], int lim) {
  int c, i;
  c = '\0', i = 0;

  for (; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
    s[i] = c;

  // newline char is counted
  if (c == '\n') {
    s[i] = c;
    ++i;
  }

  s[i] = '\0';

  return i;
}
