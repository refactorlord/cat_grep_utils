#include "parser.h"

int parser_options(int argc, char *argv[], char *short_options, config *conf) {
  int result;
  int error = 0;
  while ((result = getopt(argc, argv, short_options)) != -1) {
    if (result == 'e') {
      conf->e = 1;
    } else if (result == 'i') {
      conf->i = 1;
    } else if (result == 'v') {
      conf->v = 1;
    } else if (result == 'c') {
      conf->c = 1;
    } else if (result == 'l') {
      conf->l = 1;
    } else if (result == 'n') {
      conf->n = 1;
    } else if (result == 'h') {
      conf->h = 1;
    } else if (result == 's') {
      conf->s = 1;
    } else if (result == 'f') {
      conf->f = 1;
    } else if (result == 'o') {
      conf->o = 1;
    } else {
      error = 1;
    }
  }
  return error;
}