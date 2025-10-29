#ifndef PARSER_H
#define PARSER_H

#define _GNU_SOURCE

#include <unistd.h>

int getopt(int argc, char *const argv[], const char *optstring);

extern char *optarg;
extern int optind, opterr, optopt;

typedef struct {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int f;
  int o;
} config;

int parser_options(int argc, char *argv[], char *short_options, config *conf);

#endif