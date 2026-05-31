#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "options.h"
#include "malloccp.h"

#define DEFAULT_SEED 1u
#define DEFAULT_ORDER 1u
#define DEFAULT_LIMIT 100u
#define DEFAULT_WORD_SIZE 63u

#define VERSION "27.05"
#define MAX_WIDTH 255
#define MAX_SIZE 255
#define MAX_ORDER 100

//  output_mode : type énuméré représentant le mode de fonctionnement choisi
//    pour randtext.
//  - MODE_GENERATE : génération normale d’un texte aléatoire ;
//  - MODE_TABLE : affichage de la table des transitions ;
//  - MODE_WORDS : affichage des différents mots du texte source ;
//  - MODE_USAGE : affichage d’un court mode d’emploi ;
//  - MODE_OPTIONS : affichage des options courantes ;
//  - MODE_HELP : affichage d’une aide détaillée ;
//  - MODE_MAN : affichage d’une page de manuel.
typedef enum {
  MODE_GENERATE,
  MODE_TABLE,
  MODE_WORDS,
  MODE_USAGE,
  MODE_OPTIONS,
  MODE_HELP,
  MODE_MAN
} output_mode;

struct options {
  unsigned int seed;
  size_t order;
  size_t limit;
  size_t word_size;
  output_mode mode;
  bool keep_end_of_lines;
  size_t width;
  bool display_options;
  const char *filename;
  bool dash_operand_is_stdin;
};

options *options_init() {
  options *opt = malloc(sizeof *opt);
  if (opt == nullptr) {
    return nullptr;
  }
  opt->seed = DEFAULT_SEED;
  opt->order = DEFAULT_ORDER;
  opt->limit = DEFAULT_LIMIT;
  opt->word_size = DEFAULT_WORD_SIZE;
  opt->mode = MODE_GENERATE;
  opt->filename = nullptr;
  opt->keep_end_of_lines = false;
  opt->width = 0;
  opt->display_options = false;
  opt->dash_operand_is_stdin = false;
  return opt;
}

void options_dispose(options **optptr) {
  if (*optptr == nullptr) {
    return;
  }
  free(*optptr);
  *optptr = nullptr;
}

bool options_display_options_value(const options *opt) {
  return opt->display_options;
}

bool options_is_usage(const options *opt) {
  return opt->mode == MODE_USAGE;
}

bool options_is_help(const options *opt) {
  return opt->mode == MODE_HELP;
}

bool options_is_man(const options *opt) {
  return opt->mode == MODE_MAN;
}

bool options_is_words(const options *opt) {
  return opt->mode == MODE_WORDS;
}

bool options_is_table(const options *opt) {
  return opt->mode == MODE_TABLE;
}

const char *options_filename(const options *opt) {
  return opt->filename;
}

bool options_dash_operand_is_stdin(const options *opt) {
  return opt->dash_operand_is_stdin;
}

unsigned int options_seed(const options *opt) {
  return opt->seed;
}

size_t options_order(const options *opt) {
  return opt->order;
}

size_t options_word_size(const options *opt) {
  return opt->word_size;
}

bool options_keep_end_of_lines(const options *opt) {
  return opt->keep_end_of_lines;
}

size_t options_limit(const options *opt) {
  return opt->limit;
}

size_t options_width(const options *opt) {
  return opt->width;
}

void options_usage(FILE *stream, const char *progname) {
  (void) progname;
  fprintf(stream,
      "Usage: randtext [-Ltw?MOUV] [-l LIMIT] [-o ORDER] "
      "[-r FEATURE] [-s SEED] [-S SIZE]\n"
      "    [-W WIDTH] [--limit=LIMIT] [--keep-end-of-lines] "
      "[--order=ORDER] [--reveal=FEATURE]\n"
      "    [--seed=SEED] [--size=SIZE] [--table] [--words] "
      "[--width=WIDTH] [--help] [--man]\n"
      "    [--options] [--usage] [--version] [-] [--] [FILE]\n");
}

void options_version(FILE *stream) {
  fprintf(stream, "randtext - " VERSION "\n");
}

static int invalid_argument(const char *opt) {
  fprintf(stderr,
      "randtext: Invalid argument in option '%s'.\n",
      opt);
  fprintf(stderr,
      "Try 'randtext --help' for more information.\n");
  return -1;
}

void options_help(FILE *stream) {
  fprintf(stream,
      "Usage: randtext [OPTION...] [FILE]\n\n"
      "Generate a random text from a source text.\n"
      "If FILE is not given, the source text is read from standard input.\n\n"
      "Options:\n"
      "  -l, --limit=LIMIT\n"
      "      Set the maximum number of produced words.\n"
      "      LIMIT must be in [0, 4294967295].\n"
      "      Default: 100.\n\n"
      "  -L, --keep-end-of-lines\n"
      "      Preserve end-of-line characters immediately following words.\n\n"
      "  -o, --order=ORDER\n"
      "      Set the generation order.\n"
      "      ORDER must be in [1, 100].\n"
      "      Default: 1.\n\n"
      "  -r, --reveal=FEATURE\n"
      "      Suppress normal output. FEATURE may be \n"
      "      'table' to display the transition table, or\n"
      "      'words' to display the different words occurring in the source.\n"
      "      With '-L', preserved end-of-line indicators are displayed using\n"
      "      'L' characters.\n\n"
      "  -s, --seed=SEED\n"
      "      Set the random seed used by rand().\n"
      "      SEED must be in [0, 4294967295].\n"
      "      Default: 1.\n\n"
      "  -S, --size=SIZE\n"
      "      Set the maximum size of stored word prefixes.\n"
      "      SIZE must be in [1, 255].\n"
      "      Default: 63.\n\n"
      "  -t, --table\n"
      "      Same as '-r table'.\n\n"
      "  -w, --words\n"
      "      Same as '-r words'.\n\n"
      "  -W, --width=WIDTH\n"
      "      Set the normal output width.\n"
      "      WIDTH must be in [0, 255].\n"
      "      0 means no width limit.\n"
      "      Default: 0.\n\n"
      "  -?, --help\n"
      "      Display this help and exit.\n\n"
      "  -M, --man\n"
      "      Display the manual and exit.\n\n"
      "  -O, --options\n"
      "      Display current options and exit.\n\n"
      "  -U, --usage\n"
      "      Display short usage and exit.\n\n"
      "  -V, --version\n"
      "      Display version information and exit.\n\n"
      "Exit status:\n"
      "  0   success\n"
      "  1   execution error\n"
      "  64  command-line error\n");
}

void options_man(FILE *stream) {
  fprintf(stream,
      "NAME\n"
      "    randtext - generate a random text from a source text\n\n"
      "SYNOPSIS\n"
      "    randtext [OPTION...] [FILE]\n\n"
      "DESCRIPTION\n"
      "    randtext reads a source text and builds a statistical model\n"
      "    based on sequences of words.\n\n"
      "    The generation depends on an order n. The generated text\n"
      "    starts with the first n words of the source text. Then,\n"
      "    each new generated word is randomly chosen among the words\n"
      "    that immediately follow the previous n words in the source.\n\n"
      "    Generation stops when one of the following conditions is met:\n"
      "      - the required number of words has been generated;\n"
      "      - no successor exists for the current sequence.\n\n"
      "    With no FILE, or when FILE is '-', standard input is used.\n"
      "    The first '--' argument marks the end of command-line options.\n\n"
      "OPTIONS\n"
      "    -l, --limit=LIMIT\n"
      "        Set the maximum number of generated words.\n"
      "        LIMIT must belong to the interval [0, 4294967295].\n"
      "        A value of 0 produces no generated words.\n"
      "        Default value: 100.\n\n"
      "    -L, --keep-end-of-lines\n"
      "        Preserve end-of-line characters immediately following\n"
      "        words in the source text.\n"
      "        Preserved line endings are considered part of words\n"
      "        during generation and reveal modes.\n\n"
      "    -o, --order=ORDER\n"
      "        Set the order of generation.\n"
      "        ORDER determines the number of previous words used\n"
      "        to choose the next generated word.\n"
      "        ORDER must belong to the interval [1, 100].\n"
      "        Default value: 1.\n\n"
      "    -r, --reveal=FEATURE\n"
      "        Suppress normal random text generation and display\n"
      "        internal information instead.\n\n"
      "        FEATURE may be:\n"
      "          table : display the transition table associating\n"
      "                  each n-uple with its successors.\n"
      "          words : display all different words found in the\n"
      "                  source text.\n\n"
      "        When used with '-L', preserved line endings are shown\n"
      "        after words using one space followed by one 'L'\n"
      "        character for each preserved end-of-line.\n\n"
      "    -s, --seed=SEED\n"
      "        Set the seed used by the pseudo-random generator.\n"
      "        Using the same SEED produces the same generated text.\n"
      "        SEED must belong to the interval [0, 4294967295].\n"
      "        Default value: 1.\n\n"
      "    -S, --size=SIZE\n"
      "        Set the maximum size of stored word prefixes.\n"
      "        SIZE is expressed in single-byte characters.\n"
      "        Words longer than SIZE are truncated.\n"
      "        SIZE must belong to the interval [1, 255].\n"
      "        Default value: 63.\n\n"
      "    -t, --table\n"
      "        Same as '-r table'.\n\n"
      "    -w, --words\n"
      "        Same as '-r words'.\n\n"
      "    -W, --width=WIDTH\n"
      "        Set the output width used during normal generation.\n"
      "        WIDTH must belong to the interval [0, 255].\n"
      "        A value of 0 disables width limitation.\n"
      "        Default value: 0.\n\n"
      "    -?, --help\n"
      "        Display a detailed help message and exit.\n\n"
      "    -M, --man\n"
      "        Display this manual page and exit.\n\n"
      "    -O, --options\n"
      "        Display the current option values and exit.\n\n"
      "    -U, --usage\n"
      "        Display a short usage message and exit.\n\n"
      "    -V, --version\n"
      "        Display program version information and exit.\n\n"
      "EXIT STATUS\n"
      "    0\n"
      "        Successful execution.\n\n"
      "    1\n"
      "        Execution error.\n\n"
      "    64\n"
      "        Command-line syntax or option error.\n\n"
      "AUTHOR\n"
      "    Project developed for the ALGO3 course.\n\n"
      "VERSION\n"
      "    randtext - " VERSION "\n");
}

void options_display(FILE *stream, const options *opt) {
  fprintf(stream, "Current options: randtext -l %zu", opt->limit);
  if (opt->keep_end_of_lines) {
    fprintf(stream, " -L");
  }
  fprintf(stream, " -o %zu", opt->order);
  if (opt->mode == MODE_TABLE) {
    fprintf(stream, " -r table");
  } else if (opt->mode == MODE_WORDS) {
    fprintf(stream, " -r words");
  }
  fprintf(stream, " -s %u -S %zu -W %zu\n",
      opt->seed, opt->word_size, opt->width);
}

static int parse_size(const char *s, size_t *value) {
  char *endptr = nullptr;
  unsigned long n;
  if (s == nullptr || *s == '\0' || *s == '-') {
    return -1;
  }
  errno = 0;
  n = strtoul(s, &endptr, 10);
  if (errno == ERANGE || *endptr != '\0') {
    return -1;
  }
  if (n > SIZE_MAX) {
    return -1;
  }
  *value = (size_t) n;
  return 0;
}

static int parse_uint(const char *s, unsigned int *value) {
  size_t n;
  if (parse_size(s, &n) != 0 || n > UINT_MAX) {
    return -1;
  }
  *value = (unsigned int) n;
  return 0;
}

int options_parse(int argc, char *argv[], options *opt) {
  int c;
  int option_index = 0;
  const char *bad_option = nullptr;
  static const struct option long_options[] = {
    { "seed", required_argument, nullptr, 's' },
    { "table", no_argument, nullptr, 't' },
    { "words", no_argument, nullptr, 'w' },
    { "usage", no_argument, nullptr, 'U' },
    { "limit", required_argument, nullptr, 'l' },
    { "order", required_argument, nullptr, 'o' },
    { "size", required_argument, nullptr, 'S' },
    { "version", no_argument, nullptr, 'V' },
    { "keep-end-of-lines", no_argument, nullptr, 'L' },
    { "reveal", required_argument, nullptr, 'r' },
    { "options", no_argument, nullptr, 'O' },
    { "width", required_argument, nullptr, 'W' },
    { "help", no_argument, nullptr, '?' },
    { "man", no_argument, nullptr, 'M' },
    { nullptr, 0, nullptr, 0 }
  };
  opterr = 0;
  optind = 1;
  while ((c = getopt_long(argc, argv,
        "s:twUl:o:r:S:VLW:O?M",
        long_options, &option_index)) != -1) {
    bad_option = argv[optind - 1];
    switch (c) {
      case 's':
        if (parse_uint(optarg, &opt->seed) != 0) {
          return invalid_argument("-s");
        }
        break;
      case 't':
        opt->mode = MODE_TABLE;
        break;
      case 'w':
        opt->mode = MODE_WORDS;
        break;
      case 'U':
        opt->mode = MODE_USAGE;
        break;
      case 'l':
        if (parse_size(optarg, &opt->limit) != 0
            || opt->limit > UINT_MAX) {
          return invalid_argument("-l");
        }
        break;
      case 'o':
        if (parse_size(optarg, &opt->order) != 0
            || opt->order == 0 || opt->order > MAX_ORDER) {
          return invalid_argument("-o");
        }
        break;
      case 'S':
        if (parse_size(optarg, &opt->word_size) != 0
            || opt->word_size == 0
            || opt->word_size > MAX_SIZE) {
          return invalid_argument("-S");
        }
        break;
      case 'V':
        options_version(stdout);
        exit(EXIT_SUCCESS);
      case 'L':
        opt->keep_end_of_lines = true;
        break;
      case 'r':
        if (strcmp(optarg, "table") == 0) {
          opt->mode = MODE_TABLE;
        } else if (strcmp(optarg, "words") == 0) {
          opt->mode = MODE_WORDS;
        } else {
          return invalid_argument("-r");
        }
        break;
      case 'W':
        if (parse_size(optarg, &opt->width) != 0
            || opt->width > MAX_WIDTH) {
          return invalid_argument("-W");
        }
        break;
      case 'O':
        opt->display_options = true;
        break;
      case '?':
        if (strcmp(argv[optind - 1], "-?") == 0
            || strcmp(argv[optind - 1], "--help") == 0) {
          opt->mode = MODE_HELP;
          break;
        }
        fprintf(stderr,
            "randtext: Unrecognized option in '%s'.\n",
            bad_option);
        fprintf(stderr,
            "Try 'randtext --help' for more information.\n");
        return -1;
      case 'M':
        opt->mode = MODE_MAN;
        break;
      default:
        fprintf(stderr,
            "randtext: Invalid option.\n");
        fprintf(stderr,
            "Try 'randtext --help' for more information.\n");
        return -1;
    }
  }
  if (optind < argc) {
    opt->filename = argv[optind];
    if (strcmp(opt->filename, "-") == 0
        && optind > 0 && strcmp(argv[optind - 1], "--") != 0) {
      opt->dash_operand_is_stdin = true;
    }
    ++optind;
  }
  if (optind < argc) {
    fprintf(stderr,
        "randtext: Extra operand '%s'.\n",
        argv[optind]);
    fprintf(stderr,
        "Try 'randtext --help' for more information.\n");
    return -1;
  }
  return 0;
}
