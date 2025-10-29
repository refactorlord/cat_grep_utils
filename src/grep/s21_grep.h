#ifndef S21_GREP_H
#define S21_GREP_H

#define ASCII_MINUS 45
#define ASCII_COLON 58
#define ASCII_NEWLINE 10

#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
ssize_t getline(char** lineptr, size_t* n, FILE* stream);
void grep(int argc, char* argv[]);

void start_log(char* argv[]);
int get_index(char* argv[], char* required_flag);
void process_files(int argc, char* argv[], config* conf, int error);

void flag_h(char* filename, config* conf, int multi_files);
void flag_n(config* conf, int lines_counter);
int flag_i(config* conf, regex_t* regex, char* pattern);
void flag_l(char* filename, config* conf, int lines_founded);
void flag_c(char* filename, config* conf, int lines_founded, int multi_files);
void last_line(config* conf, char* line, int lines_ptr, int lines_counter);

void output_line(config* conf, char* line);
void output_o(config* conf, regmatch_t match, char* line, int offset);

void flag_f(char* argv[], config* conf, FILE* fp, int index_f, int* was_line,
            int* lines_counter, int* lines_ptr, int* lines_founded, char* line,
            int file_index, int multi_files, int* was_default_line);
void file_open(int argc, char* argv[], config* conf, int file_index);
void find_patterns(int argc, char* argv[], config* conf, FILE* fp,
                   int file_index);
regex_t find_one_pattern(char* argv[], FILE* fp, config* conf, int* was_line,
                         int* lines_counter, int* lines_ptr, int* lines_founded,
                         char* line, char* pattern, int file_index,
                         int multi_files, int* was_default_line);

#endif