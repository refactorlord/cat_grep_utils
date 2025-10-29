#ifndef S21_CAT_H
#define S21_CAT_H

#define MAX_NAME 256  // max file name
#define FLAGS 8
#define SHIFT 8

#define ASCII_RS 94
#define ASCII_I 73
#define ASCII_DOLLAR 36
#define ASCII_NEWLINE 10
#define ASCII_TAB 9
#define ASCII_NULL 0

#define ASCII_SHIFT 64
#define ASCII_INVIS 32
#define ASCII_QN 127

#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void action(int argc, char* argv[], int* flags_status);

FILE* file_output(FILE* fp);
FILE* flags_logic(FILE* fp, int* flags_status);

void flag_s(char ch, int count);
void flag_v(char ch);
void flag_E(char ch);
void flag_T(char ch);
void flag_e(char ch);
void flag_t_low(char ch);
void flag_b(char ch, int* flag, int* counter);
void flag_n(char ch, int* counter, int* in_line, int* new_line);
int count_empty(char ch, int* start_n, int* end_n, int* counter);

void single_arg(char* argv[]);
int set_flags(char* arg, int* flags_status);
char* slice_from_index_1(char* input);

#endif