#include "s21_grep.h"

int main(int argc, char* argv[]) {
  grep(argc, argv);
  return 0;
}

void grep(int argc, char* argv[]) {
  if (argc > 2) {
    config conf = {0};
    char* short_options = "e:ivclnhsf:o";
    int error = parser_options(argc, argv, short_options, &conf);
    process_files(argc, argv, &conf, error);
  }
}

int get_index(char* argv[], char* required_flag) {
  int index = 0;
  int founded = 0;
  for (int i = 1; i < optind; i++) {
    if ((strstr(argv[i], required_flag) != NULL) && (!founded) &&
        (argv[i][0] == ASCII_MINUS)) {
      index = i;
      founded = 1;
    }
  }
  return index;
}

void start_log(char* argv[]) {
  printf("|optind|: %d\n", optind);
  printf("|index of f: %d|\n", get_index(argv, "f"));
  printf("|index of e: %d|\n", get_index(argv, "e"));
}

void process_files(int argc, char* argv[], config* conf, int error) {
  // start_log(argv);
  if (error) {
    fprintf(stderr,
            "Usage: grep [OPTION]... PATTERNS [FILE]...\nTry 'grep --help' for "
            "more information.\n");
  } else {
    for (int file_index = optind + ((!conf->e) && (!conf->f));
         file_index < argc; file_index++) {
      file_open(argc, argv, conf, file_index);
    }
  }
}

void file_open(int argc, char* argv[], config* conf, int file_index) {
  FILE* fp = fopen(argv[file_index], "r");
  if (fp == NULL) {
    if (!conf->s)
      fprintf(stderr, "grep: %s: No such file or directory\n",
              argv[file_index]);
    return;
  }
  find_patterns(argc, argv, conf, fp, file_index);
}

void flag_f(char* argv[], config* conf, FILE* fp, int index_f, int* was_line,
            int* lines_counter, int* lines_ptr, int* lines_founded, char* line,
            int file_index, int multi_files, int* was_default_line) {
  FILE* pp = fopen(argv[index_f + 1], "r");
  if (pp == NULL) {
    if (!conf->s)
      fprintf(stderr, "grep: %s: No such file or directory\n",
              argv[index_f + 1]);
  }
  ssize_t read_p;
  char* line_p = NULL;
  size_t length_p = 0;
  while ((read_p = getline(&line_p, &length_p, pp)) != -1) {
    regex_t regex = find_one_pattern(argv, fp, conf, was_line, lines_counter,
                                     lines_ptr, lines_founded, line, line_p,
                                     file_index, multi_files, was_default_line);
    regfree(&regex);
  }
  fclose(pp);
  free(line_p);
}

void find_patterns(int argc, char* argv[], config* conf, FILE* fp,
                   int file_index) {
  regex_t regex;
  ssize_t read;
  char* line = NULL;
  size_t length = 0;
  int lines_ptr = 0, lines_counter = 0, lines_founded = 0, was_line = 0,
      was_default_line = 0;
  int multi_files = (!!((argc - optind - 1) ^ (!(conf->e || conf->f))));
  int index_e = get_index(argv, "e");
  int index_f = get_index(argv, "f");
  if (conf->v) conf->o = 0;
  while ((read = getline(&line, &length, fp)) != -1) {
    was_line = 0;
    was_default_line = 0;
    if ((index_e == index_f) && (index_e != 0)) {
      fclose(fp);
      return;
    }
    if ((!conf->e) && (!conf->f)) {
      regex = find_one_pattern(argv, fp, conf, &was_line, &lines_counter,
                               &lines_ptr, &lines_founded, line, argv[optind],
                               file_index, multi_files, &was_default_line);
      regfree(&regex);
    } else if ((!conf->f) && (conf->e)) {
      for (int patt = index_e + 1; patt < optind; patt += 2) {
        regex = find_one_pattern(argv, fp, conf, &was_line, &lines_counter,
                                 &lines_ptr, &lines_founded, line, argv[patt],
                                 file_index, multi_files, &was_default_line);
        regfree(&regex);
      }
    } else if ((!conf->e) && (conf->f)) {
      flag_f(argv, conf, fp, index_f, &was_line, &lines_counter, &lines_ptr,
             &lines_founded, line, file_index, multi_files, &was_default_line);
    } else if ((conf->e) && (conf->f) && (index_e < index_f)) {
      for (int patt = index_e + 1; patt < index_f; patt += 2) {
        regex = find_one_pattern(argv, fp, conf, &was_line, &lines_counter,
                                 &lines_ptr, &lines_founded, line, argv[patt],
                                 file_index, multi_files, &was_default_line);
        regfree(&regex);
      }
      flag_f(argv, conf, fp, index_f, &was_line, &lines_counter, &lines_ptr,
             &lines_founded, line, file_index, multi_files, &was_default_line);
    } else if ((conf->e) && (conf->f) && (index_f < index_e)) {
      flag_f(argv, conf, fp, index_f, &was_line, &lines_counter, &lines_ptr,
             &lines_founded, line, file_index, multi_files, &was_default_line);
      for (int patt = index_e + 1; patt < optind; patt += 2) {
        regex = find_one_pattern(argv, fp, conf, &was_line, &lines_counter,
                                 &lines_ptr, &lines_founded, line, argv[patt],
                                 file_index, multi_files, &was_default_line);
        regfree(&regex);
      }
    }
  }
  flag_l(argv[file_index], conf, lines_founded);
  flag_c(argv[file_index], conf, lines_founded, multi_files);
  fclose(fp);
  free(line);
}

regex_t find_one_pattern(char* argv[], FILE* fp, config* conf, int* was_line,
                         int* lines_counter, int* lines_ptr, int* lines_founded,
                         char* line, char* pattern, int file_index,
                         int multi_files, int* was_default_line) {
  regex_t regex;
  int comp_status = flag_i(conf, &regex, pattern);
  int flag_exit = 1;
  if (comp_status != 0) {
    fclose(fp);
    flag_exit = 0;
  }
  if (!(*was_default_line)) {
    (*lines_counter) += 1;
    (*was_default_line) += 1;
  }
  if (!conf->o && flag_exit) {
    if ((!regexec(&regex, line, 0, NULL, 0)) ^ (conf->v)) {
      if (*(was_default_line) == 1) {
        (*lines_founded) += 1;
        (*lines_ptr) = (*lines_counter);
      }
      if (!(*was_line)) {
        flag_h(argv[file_index], conf, multi_files);
        flag_n(conf, (*lines_counter));
        output_line(conf, line);
        last_line(conf, line, (*lines_ptr), (*lines_counter));
      }
      (*was_line) = 1;
    }
  } else if (conf->o && flag_exit) {
    regmatch_t match;
    int offset = 0;
    if ((!regexec(&regex, line, 0, NULL, 0)) ^ (conf->v)) {
      (*lines_founded) += 1;
      (*lines_ptr) = (*lines_counter);
    }
    while (!regexec(&regex, line + offset, 1, &match, 0)) {
      flag_h(argv[file_index], conf, multi_files);
      flag_n(conf, (*lines_counter));
      output_o(conf, match, line, offset);
      offset += match.rm_eo;
    }
  }
  return regex;
}

void flag_h(char* filename, config* conf, int multi_files) {
  if ((multi_files) && (!conf->c) && (!conf->l) && (!conf->h)) {
    printf("%s%c", filename, ASCII_COLON);
  }
}

void flag_n(config* conf, int lines_counter) {
  if ((!conf->c) && (!conf->l) && (conf->n)) {
    printf("%d%c", lines_counter, ASCII_COLON);
  }
}

int flag_i(config* conf, regex_t* regex, char* pattern) {
  return ((!conf->i) ? regcomp(regex, pattern, REG_EXTENDED)
                     : regcomp(regex, pattern, REG_ICASE));
}

void flag_l(char* filename, config* conf, int lines_founded) {
  if ((conf->l) && (lines_founded > 0)) {
    printf("%s%c", filename, ASCII_NEWLINE);
  }
}

void flag_c(char* filename, config* conf, int lines_founded, int multi_files) {
  if (!conf->l) {
    if (conf->c) {
      if ((multi_files) && (!conf->h)) {
        printf("%s%c", filename, ASCII_COLON);
      }
      printf("%d%c", lines_founded, ASCII_NEWLINE);
    }
  }
}

void last_line(config* conf, char* line, int lines_ptr, int lines_counter) {
  if ((line[strlen(line) - 1] != ASCII_NEWLINE) && (!conf->l) && (!conf->c) &&
      (lines_ptr == lines_counter)) {
    printf("%c", ASCII_NEWLINE);
  }
}

void output_line(config* conf, char* line) {
  if ((!conf->l) && (!conf->c)) {
    printf("%s", line);
  }
}

void output_o(config* conf, regmatch_t match, char* line, int offset) {
  if (!(conf->l) && (!conf->c)) {
    printf("%.*s%c", (int)(match.rm_eo - match.rm_so),
           line + offset + match.rm_so, ASCII_NEWLINE);
  }
}