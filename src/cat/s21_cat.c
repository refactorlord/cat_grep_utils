#include "s21_cat.h"

int main(int argc, char* argv[]) {
  int flags_status[FLAGS] = {0};
  if (argc == 1) {
    ;
  } else if (argc == 2) {
    single_arg(argv);
  } else {
    action(argc, argv, flags_status);
  }
  return 0;
}

void action(int argc, char* argv[], int* flags_status) {
  FILE* fp;
  int opts_count = 0;
  for (int j = 1; j < argc; j++) {
    fp = fopen(argv[j], "r");
    if (fp) {
      fp = flags_logic(fp, flags_status);
      fclose(fp);
    } else {
      int temp = set_flags(argv[j], flags_status);
      opts_count += temp;
      if (temp == 0) {
        char* slice = slice_from_index_1(argv[j]);
        fprintf(stderr,
                "cat: invalid option -- '%s'\nTry 'cat --help' for more "
                "information.\n",
                slice);
        free(slice);
        break;
      }
    }
  }
}

void single_arg(char* argv[]) {
  char* filename = argv[1];
  FILE* fp;
  fp = fopen(filename, "r");
  if (!fp) {
    fprintf(stderr, "cat: %s: No such file or directory\n", filename);
  } else {
    fp = file_output(fp);
    fclose(fp);
  }
}

int set_flags(char* arg, int* flags_status) {
  int res = 1;
  if ((strcmp(arg, "-b") * strcmp(arg, "--number-nonblank")) == 0) {
    flags_status[0] = 1;
  } else if (strcmp(arg, "-E") == 0) {
    flags_status[1] = 1;
  } else if ((strcmp(arg, "-n") * strcmp(arg, "--number")) == 0) {
    flags_status[2] = 1;
  } else if ((strcmp(arg, "-s") * strcmp(arg, "--squeeze-blank")) == 0) {
    flags_status[3] = 1;
  } else if (strcmp(arg, "-T") == 0) {
    flags_status[4] = 1;
  } else if (strcmp(arg, "-e") == 0) {
    flags_status[5] = 1;
  } else if ((strcmp(arg, "-t") == 0)) {
    flags_status[6] = 1;
  } else if ((strcmp(arg, "-v") == 0)) {
    flags_status[7] = 1;
  } else {
    res = 0;
  }
  return res;
}

FILE* file_output(FILE* fp) {
  char temp = fgetc(fp);
  while (temp != EOF) {
    printf("%c", temp);
    temp = fgetc(fp);
  }
  return fp;
}

FILE* flags_logic(FILE* fp, int* flags_status) {
  int in_line = 1, new_line = 1, end_n = 1;
  int counter = 0, flag = 0, start_n = 0;
  char ch;
  while ((ch = fgetc(fp)) != EOF) {
    if (flags_status[0]) {
      flag_b(ch, &flag, &counter);
    } else if (flags_status[1]) {
      flag_E(ch);
    } else if (flags_status[2]) {
      flag_n(ch, &counter, &in_line, &new_line);
    } else if (flags_status[3]) {
      counter = count_empty(ch, &start_n, &end_n, &counter);
      flag_s(ch, counter);
    } else if (flags_status[4]) {
      flag_T(ch);
    } else if (flags_status[5]) {
      flag_e(ch);
    } else if (flags_status[6]) {
      flag_t_low(ch);
    } else if (flags_status[7]) {
      flag_v(ch);
    }
  }
  return fp;
}

int count_empty(char ch, int* start_n, int* end_n, int* counter) {
  if (ch == ASCII_NEWLINE) {
    if (!(*end_n) && !(*start_n)) {
      *start_n = 1;
    } else if ((*end_n) && (*start_n)) {
      (*counter)++;
    } else if ((*start_n) && !(*end_n)) {
      *end_n = 1;
      (*counter)++;
    }
  } else {
    (*start_n) = 0;
    (*end_n) = 0;
    (*counter) = 0;
  }
  return (*counter);
}

void flag_s(char ch, int count) {
  if (count) {
    if (count == 1) {
      printf("%c", ASCII_NEWLINE);
    }
  } else {
    printf("%c", ch);
  }
}

void flag_n(char ch, int* counter, int* in_line, int* new_line) {
  if (ch == ASCII_NEWLINE && !(*new_line)) {
    *new_line = 1;
  } else if (ch != 0 && *new_line) {
    *in_line = 1;
  }
  if ((*in_line) && (*new_line)) {
    (*counter) += 1;
    printf("%6d\t%c", *counter, ch);
    *in_line = 0;
    if (ch == ASCII_NEWLINE) {
      *new_line = 1;
    } else {
      *new_line = 0;
    }
  } else {
    printf("%c", ch);
  }
}

void flag_b(char ch, int* flag, int* counter) {
  if (ch == ASCII_NEWLINE) {
    printf("%c", ASCII_NEWLINE);
    *flag = 0;
  } else {
    if (*flag) {
      printf("%c", ch);
    } else {
      (*counter) += 1;
      printf("%6d\t%c", *counter, ch);
      *flag = 1;
    }
  }
}

void flag_v(char ch) {
  if (ch < ASCII_INVIS && ch != ASCII_NEWLINE && ch != ASCII_TAB) {
    ch += ASCII_SHIFT;
    printf("%c%c", ASCII_RS, ch);
  } else if (ch > (ASCII_INVIS - 1) && ch != ASCII_QN) {
    printf("%c", ch);
  } else if (ch == ASCII_QN) {
    printf("%c%c", ASCII_RS, '?');
  } else if (ch == ASCII_TAB) {
    printf("%c", ASCII_TAB);
  } else if (ch == ASCII_NEWLINE) {
    printf("%c", ASCII_NEWLINE);
  }
}

void flag_E(char ch) {
  if (ch == ASCII_NEWLINE) {
    printf("%c%c", ASCII_DOLLAR, ASCII_NEWLINE);
  } else {
    printf("%c", ch);
  }
}

void flag_T(char ch) {
  if (ch == ASCII_TAB) {
    printf("%c%c", ASCII_RS, ASCII_I);
  } else {
    printf("%c", ch);
  }
}

void flag_e(char ch) {
  if (ch < ASCII_INVIS && ch != ASCII_NEWLINE && ch != ASCII_TAB) {
    ch += ASCII_SHIFT;
    printf("%c%c", ASCII_RS, ch);
  } else if (ch > ASCII_INVIS - 1 && ch != ASCII_QN) {
    printf("%c", ch);
  } else if (ch == ASCII_QN) {
    printf("%c%c", ASCII_RS, '?');
  } else if (ch == ASCII_TAB) {
    printf("%c", ASCII_TAB);
  } else if (ch == ASCII_NEWLINE) {
    printf("%c%c", ASCII_DOLLAR, ASCII_NEWLINE);
  }
}

void flag_t_low(char ch) {
  if (ch < ASCII_INVIS && ch != ASCII_NEWLINE && ch != ASCII_TAB) {
    ch += ASCII_SHIFT;
    printf("%c%c", ASCII_RS, ch);
  } else if (ch > ASCII_INVIS - 1 && ch != ASCII_QN) {
    printf("%c", ch);
  } else if (ch == ASCII_QN) {
    printf("%c%c", ASCII_RS, '?');
  } else if (ch == ASCII_TAB) {
    printf("%c%c", ASCII_RS, ASCII_I);
  } else if (ch == ASCII_NEWLINE) {
    printf("%c", ASCII_NEWLINE);
  }
}

char* slice_from_index_1(char* input) {
  if (input == NULL || input[0] == '\0') {
    return NULL;
  }
  size_t input_length = strlen(input);
  size_t slice_length = input_length - 1;
  char* slice = (char*)malloc(slice_length + 1);
  if (slice == NULL) {
    return NULL;
  }
  strncpy(slice, input + 1, slice_length);
  slice[slice_length] = '\0';
  return slice;
}
