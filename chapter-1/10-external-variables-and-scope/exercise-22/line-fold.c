// Exercise 1-22. Write a program to ``fold'' long input lines into two or more
// shorter lines after the last non-blank character that occurs before the n-th
// column of input. Make sure your program does something intelligent with very
// long lines, and if there are no blanks or tabs before the specified column.
#include <bits/posix2_lim.h>
#include <stdio.h>

#define MAX_LINE 1000
#define MAX_COLUMNS 10
#define TAB_WIDTH 8

int get_line(char[], int);
void fold_line(char[], int, char[], int);

int main(void) {
  setvbuf(stdout, NULL, _IONBF, 0);

  int len = 0;
  char org_ln[MAX_LINE] = {'\0'};
  // increse size for folded line to accomodate the maximum of newline chars for
  // the line limit
  char fold_ln[MAX_LINE + MAX_LINE / MAX_COLUMNS + 1] = {'\0'};

  while ((len = get_line(org_ln, MAX_LINE))) {
    fold_line(org_ln, len, fold_ln, MAX_COLUMNS);
    printf("%s", fold_ln);
  }
}

int get_line(char ln[], int limit) {
  int i;
  int c = '\0';

  i = 0;
  for (; i < limit - 1 && (c = getchar()) != '\n' && c != EOF; ++i)
    ln[i] = (char)c;

  // limit was reached discard the rest of the line
  if (c != '\n' && c != EOF) {
    while ((c = getchar()) != '\n' && c != EOF)
      ;
  }

  if (c == '\n') {
    ln[i] = '\n';
    ++i;
  }

  ln[i] = '\0';

  return i;
}

void fold_line(char org_ln[], int org_ln_len, char fold_ln[], int p_fold) {
  int i,   // tracks the index on the original line
      j,   // tracks the index of the destination
      col; // tracks the column for the fold line (0 indexed)

  int last_blank = -1; // tracks last blank index on original line

  i = j = col = 0;

  while (i < org_ln_len) {
    char c = org_ln[i];

    // start by handling newlines
    if (c == '\n') {
      // insert it and move to pointer to next char on org line
      fold_ln[j++] = '\n', ++i;

      // fresh start for next char
      col = 0;
      last_blank = -1;
      continue;
    }

    // width of current character to insert
    int char_width = 1;
    if (c == '\t')
      // in case of tab get number of column span until a tabstop
      char_width = TAB_WIDTH - (col % TAB_WIDTH);

    // then continue handling folds
    // if the char push col past fold position it's time to fold
    if (col + char_width > p_fold) {
      // blank found
      if (last_blank != -1) {
        // fold will be past the last blank
        int insert_fold = last_blank + 1;
        // before inserting the newline move all chars after the last blank one
        // step forward
        for (int k = j; k > insert_fold; --k)
          fold_ln[k] = fold_ln[k - 1];

        // insert newline and compesate
        fold_ln[insert_fold] = '\n';
        ++j;

        // recalculate the column start on next iteration specially if the
        // shifted chars includes a tab
        col = 0;
        for (int k = insert_fold + 1; k < j; ++k) {
          if (fold_ln[k] == '\t')
            col += TAB_WIDTH - (col % TAB_WIDTH);
          else
            ++col;
        }

        // reset last blank otherwise in the next "time to fold" the line might
        // me folded at the same position as the previous fold
        last_blank = -1;
      }
      // there's no blank (a really long word will be splitted)
      else
        fold_ln[j++] = '\n', col = 0;

      // continue without incrementing i, current char on original line wasn't
      // inserted
      continue;
    }

    // finally normal insertion
    // except for tabs they're going to be expanded as spaces
    if (c == '\t') {
      for (int s = 0; s < char_width; ++s)
        fold_ln[j++] = ' ';
      last_blank = j - 1; // make last space a fold candidate
      col += char_width;
    } else {
      fold_ln[j++] = c;
      if (c == ' ')
        last_blank = j - 1; // fold candidate
      ++col;
    }

    ++i; // move to next char in org line
  }

  fold_ln[j] = '\0';
}
