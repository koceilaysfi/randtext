#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "options.h"
#include "hashtable.h"
#include "holdall.h"
#include "ring.h"
#include "vec.h"
#include "coded_str.h"
#include "malloccp.h"

#define EXIT_SYNTAX_ERROR 64
#define HASH_MULTIPLIER 37

//  str_hashfun : l'une des fonctions de pré-hachage conseillées par Kernighan
//    et Pike pour les chaines de caractères.
static size_t str_hashfun(const char *s);

//  ring_hashfun : calcule une valeur de hachage représentant le contenu
//    d’un anneau (ring) en fonction de ses éléments.
static size_t ring_hashfun(ring *r);

//  ring_cmp : compare deux rings contenant des coded_str, en s’appuyant sur
//    ring_compar avec coded_str_compar comme fonction de comparaison.
//    Renvoie une valeur négative si r1 est inférieur à r2, une valeur positive
//    si r1 est supérieur à r2, et zéro s’ils sont égaux.
static int ring_cmp(ring *r1, ring *r2);

//  rcoded_str_dispose : libère la chaîne contenue dans cs, puis libère la
//    structure coded_str associée. Sans effet si cs vaut nullptr.
//    Renvoie toujours zéro.
static int rcoded_str_dispose(coded_str *cs);

//  rring_dispose : libère les ressources associées au ring pointé par r.
//    Renvoie toujours zéro.
static int rring_dispose(ring *r);

//  rvec_dispose : libère les ressources associées au vecteur pointé par v.
//    Renvoie toujours zéro.
static int rvec_dispose(vec *v);

//  read_word : lit dans le flux input le prochain mot non vide et le copie
//    dans word.
//    Les séparateurs d’espacement initiaux sont ignorés.
//    La lecture s’arrête au premier caractère d’espacement rencontré ou à la
//    fin du fichier.
//    Si keep_eol vaut true, les caractères '\n' immédiatement consécutifs au
//    mot sont également ajoutés à la fin du mot lu.
//    Au plus size caractères (hors caractère nul terminal) sont copiés dans
//    word. Si le mot est tronqué, un message d’avertissement est affiché sur
//    la sortie d’erreur.
//    Le tableau pointé par word contient toujours une chaîne correctement
//    terminée par '\0'.
//    Renvoie :
//      - 1 si un mot a été lu avec succès ;
//      - 0 si la fin du fichier est atteinte sans erreur avant lecture d’un
//          mot ;
//      - -1 en cas d’erreur de lecture.
static int read_word(FILE *input, char *word, size_t size, bool keep_eol);

//  word_display_length : renvoie le nombre de caractères affichables du mot s.
//    Le calcul s'arrête au premier caractère '\n' ou au caractère nul '\0'.
//    Les caractères '\n' finaux éventuels ne sont pas comptés.
static size_t word_display_length(const char *s);

//  put_generated_word : affiche le mot word sur la sortie standard en tenant
//    compte d’une largeur maximale de ligne width.
//    Si *need_space vaut true, un espace est affiché avant le mot.
//    Si width vaut 0, aucun contrôle de largeur n’est effectué.
//    Sinon, si l’ajout du mot dépasserait la largeur maximale, des espaces
//    sont ajoutés jusqu’à la fin de la ligne avant de poursuivre l’affichage
//    sur une nouvelle ligne logique.
//    Si le mot se termine par '\n', l’état d’affichage est réinitialisé.
//    La fonction met à jour *need_space selon qu’un espace devra être affiché
//    avant le prochain mot.
//    Renvoie la largeur courante de la ligne après affichage du mot.
static size_t put_generated_word(const char *word, bool *need_space,
    size_t width, size_t current_width);

//  put_visible_word : affiche sur la sortie standard le mot s jusqu’au
//    premier caractère '\n' ou au caractère nul '\0'.
//    Les caractères '\n' consécutifs en fin de mot ne sont pas affichés
//    directement : ils sont remplacés par un espace suivi d’autant de
//    caractères 'L' qu’il y avait de caractères '\n'.
static void put_visible_word(const char *s);

//  put_successor_tab : affiche sur la sortie standard une représentation
//    visible du mot s via put_visible_word, puis affiche un caractère de
//    tabulation.
static void put_successor_tab(const char *s);

//  put_coded_str : affiche sur la sortie standard une représentation visible
//    de la chaîne contenue dans cs.
static void put_coded_str(coded_str *cs);

//  put_word_tab : affiche sur la sortie standard une représentation visible
//    de la chaîne contenue dans cs via put_coded_str, puis affiche un
//    caractère de tabulation.
static void put_word_tab(coded_str *cs);

//  put_word_line : affiche sur la sortie standard une représentation visible
//    de la chaîne contenue dans cs via put_coded_str, suivie d’un retour à
//    la ligne. Renvoie toujours 0.
static int put_word_line(coded_str *cs);

//  put_table_line : affiche sur la sortie standard une ligne représentant
//    l’association entre le contexte key et ses successeurs value.
//    Les éléments du ring key sont affichés via put_word_tab.
//    Les éléments du vecteur value sont affichés via put_successor_tab.
//    La ligne se termine par un retour à la ligne. Renvoie toujours 0.
static int put_table_line(ring *key, vec *value);

//  search_value : recherche dans la table de hachage context la valeur
//    associée à la clé key.
//    Renvoie la valeur associée à key si elle existe, sinon un pointeur nul.
static void *search_value(void *context, void *key);

int main(int argc, char *argv[]) {
  options *opt = options_init();
  if (opt == nullptr) {
    fprintf(stderr, "*** Error: Not enough memory\n");
    return EXIT_FAILURE;
  }
  FILE *input = stdin;
  if (options_parse(argc, argv, opt) != 0) {
    options_dispose(&opt);
    return EXIT_SYNTAX_ERROR;
  }
  if (options_display_options_value(opt)) {
    options_display(stdout, opt);
    options_dispose(&opt);
    return EXIT_SUCCESS;
  }
  if (options_is_usage(opt)) {
    options_usage(stdout, argv[0]);
    options_dispose(&opt);
    return EXIT_SUCCESS;
  }
  if (options_is_help(opt)) {
    options_help(stdout);
    options_dispose(&opt);
    return EXIT_SUCCESS;
  }
  if (options_is_man(opt)) {
    options_man(stdout);
    options_dispose(&opt);
    return EXIT_SUCCESS;
  }
  if (options_filename(opt) != nullptr && !options_dash_operand_is_stdin(opt)) {
    input = fopen(options_filename(opt), "r");
    if (input == nullptr) {
      fprintf(stderr,
          "randtext: Impossible to open file '%s'.\n",
          options_filename(opt));
      options_dispose(&opt);
      return EXIT_FAILURE;
    }
  }
  srand(options_seed(opt));
  int r = EXIT_SUCCESS;
  holdall *hacs = holdall_empty();
  holdall *hakeys = holdall_empty();
  holdall *havalues = holdall_empty();
  hashtable *hts = hashtable_empty(
        (int (*)(const void *, const void *)) strcmp,
        (size_t (*)(const void *)) str_hashfun, 1.0);
  hashtable *ht = hashtable_empty(
        (int (*)(const void *, const void *)) ring_cmp,
        (size_t (*)(const void *)) ring_hashfun, 1.0);
  char w[options_word_size(opt) + 1];
  strcpy(w, "");
  ring *current_key = nullptr;
  if (hacs == nullptr || hakeys == nullptr || havalues == nullptr
      || hts == nullptr || ht == nullptr) {
    goto error_capacity;
  }
  char *empty_s = malloc(1);
  if (empty_s == nullptr) {
    goto error_capacity;
  }
  *empty_s = '\0';
  coded_str *empty_cs = coded_str_init(empty_s, 0);
  if (empty_cs == nullptr) {
    free(empty_s);
    goto error_capacity;
  }
  if (holdall_put(hacs, empty_cs) != 0) {
    free(empty_s);
    coded_str_dispose(&empty_cs);
    goto error_capacity;
  }
  if (hashtable_add(hts, empty_s, empty_cs) == nullptr) {
    goto error_capacity;
  }
  current_key = ring_init(options_order(opt), empty_cs);
  if (current_key == nullptr) {
    goto error_capacity;
  }
  int next_code = 1;
  vec *value;
  do {
    value = hashtable_search(ht, current_key);
    if (value == nullptr) {
      ring *key = ring_clone(current_key);
      if (key == nullptr || holdall_put(hakeys, key) != 0) {
        ring_dispose(&key);
        goto error_capacity;
      }
      value = vec_empty();
      if (value == nullptr || holdall_put(havalues, value) != 0) {
        vec_dispose(&value);
        goto error_capacity;
      }
      if (hashtable_add(ht, key, value) == nullptr) {
        goto error_capacity;
      }
    }
    int rr = read_word(input, w, options_word_size(opt),
          options_keep_end_of_lines(opt));
    if (rr < 0) {
      goto error_read;
    }
    coded_str *cs = hashtable_search(hts, w);
    if (cs == nullptr) {
      char *s = malloc(1 + strlen(w));
      if (s == nullptr) {
        goto error_capacity;
      }
      strcpy(s, w);
      cs = coded_str_init(s, next_code);
      if (cs == nullptr) {
        free(s);
        goto error_capacity;
      }
      ++next_code;
      if (holdall_put(hacs, cs) != 0) {
        free(s);
        coded_str_dispose(&cs);
        goto error_capacity;
      }
      if (hashtable_add(hts, s, cs) == nullptr) {
        goto error_capacity;
      }
    }
    if (vec_put(value, coded_str_value(cs)) == nullptr) {
      goto error_capacity;
    }
    ring_add(current_key, cs);
  } while (strcmp(w, "") != 0);
  if (options_is_words(opt)) {
    holdall_apply(hacs, (int (*)(void *)) put_word_line);
    goto dispose;
  }
  if (options_is_table(opt)) {
    holdall_apply_context(hakeys, ht, search_value,
        (int (*)(void *, void *)) put_table_line);
    goto dispose;
  }
  ring_set_all(current_key, empty_cs);
  value = hashtable_search(ht, current_key);
  const char *next = vec_rand(value);
  if (next == nullptr || next[0] == '\0') {
    putchar('\n');
    goto dispose;
  }
  strcpy(w, next);
  size_t k = 0;
  bool need_space = false;
  size_t current_width = 0;
  while (strcmp(w, "") != 0 && k < options_limit(opt)) {
    current_width = put_generated_word(w, &need_space, options_width(opt),
          current_width);
    ring_add(current_key, hashtable_search(hts, w));
    value = hashtable_search(ht, current_key);
    const char *next_word = vec_rand(value);
    if (next_word == nullptr) {
      break;
    }
    strcpy(w, next_word);
    ++k;
  }
  if (k > 0) {
    putchar('\n');
  }
  goto dispose;
error_capacity:
  fprintf(stderr, "*** Error: Not enough memory\n");
  r = EXIT_FAILURE;
  goto dispose;
error_read:
  fprintf(stderr, "*** Error: A read error occurs\n");
  r = EXIT_FAILURE;
  goto dispose;
dispose:
  options_dispose(&opt);
  ring_dispose(&current_key);
  hashtable_dispose(&ht);
  hashtable_dispose(&hts);
  if (hacs != nullptr) {
    holdall_apply(hacs, (int (*)(void *)) rcoded_str_dispose);
  }
  holdall_dispose(&hacs);
  if (hakeys != nullptr) {
    holdall_apply(hakeys, (int (*)(void *)) rring_dispose);
  }
  holdall_dispose(&hakeys);
  if (havalues != nullptr) {
    holdall_apply(havalues, (int (*)(void *)) rvec_dispose);
  }
  holdall_dispose(&havalues);
  if (input != stdin) {
    fclose(input);
  }
  return r;
}

size_t str_hashfun(const char *s) {
  size_t h = 0;
  for (const unsigned char *p = (const unsigned char *) s; *p; ++p) {
    h = HASH_MULTIPLIER * h + *p;
  }
  return h;
}

size_t ring_hashfun(ring *r) {
  size_t h = 0;
  for (size_t k = 0; k < ring_capacity(r); ++k) {
    h = HASH_MULTIPLIER * h + (size_t) coded_str_code(ring_value(r, k));
  }
  return h;
}

int ring_cmp(ring *r1, ring *r2) {
  return ring_compar(r1, r2,
        (int (*)(const void *, const void *)) coded_str_compar);
}

int rcoded_str_dispose(coded_str *cs) {
  if (cs == nullptr) {
    return 0;
  }
  free(coded_str_value(cs));
  coded_str_dispose(&cs);
  return 0;
}

int rring_dispose(ring *r) {
  ring_dispose(&r);
  return 0;
}

int rvec_dispose(vec *v) {
  vec_dispose(&v);
  return 0;
}

static int read_word(FILE *input, char *word, size_t size,
    bool keep_eol);
static int read_word(FILE *input, char *word, size_t size, bool keep_eol) {
  int c;
  int sliced = 0;
  do {
    c = fgetc(input);
  } while (c != EOF && isspace(c));
  if (c == EOF) {
    word[0] = '\0';
    return feof(input) ? 0 : -1;
  }
  size_t k = 0;
  do {
    if (k < size) {
      word[k] = (char) c;
      ++k;
    } else {
      sliced = 1;
    }
    c = fgetc(input);
  } while (c != EOF && !isspace(c));
  if (keep_eol) {
    while (c == '\n') {
      if (k < size) {
        word[k] = '\n';
        ++k;
      } else {
        sliced = 1;
      }
      c = fgetc(input);
    }
  }
  if (c != EOF) {
    ungetc(c, input);
  }
  word[k] = '\0';
  if (sliced) {
    fprintf(stderr, "randtext: Word cut '%s...'.\n", word);
  }
  return 1;
}

static size_t word_display_length(const char *s) {
  size_t len = 0;
  while (*s != '\0' && *s != '\n') {
    ++len;
    ++s;
  }
  return len;
}

static size_t put_generated_word(const char *word, bool *need_space,
    size_t width, size_t current_width) {
  size_t len = word_display_length(word);
  size_t raw_len = strlen(word);
  size_t sep = *need_space ? 1 : 0;
  bool ends_with_newline = raw_len > 0 && word[raw_len - 1] == '\n';
  if (width == 0) {
    if (*need_space) {
      putchar(' ');
    }
    fputs(word, stdout);
    *need_space = !ends_with_newline;
    return ends_with_newline ? 0 : current_width + sep + len;
  }
  if (current_width + sep + len > width) {
    while (current_width < width) {
      putchar(' ');
      ++current_width;
    }
    current_width = 0;
  }
  if (sep != 0) {
    putchar(' ');
    ++current_width;
  }
  fputs(word, stdout);
  if (ends_with_newline) {
    current_width = 0;
  } else {
    current_width += len;
  }
  *need_space = !ends_with_newline;
  return current_width;
}

static void put_visible_word(const char *s) {
  size_t n = 0;
  while (*s != '\0' && *s != '\n') {
    putchar(*s);
    ++s;
  }
  while (*s == '\n') {
    ++n;
    ++s;
  }
  if (n > 0) {
    putchar(' ');
    for (size_t k = 0; k < n; ++k) {
      putchar('L');
    }
  }
}

static void put_successor_tab(const char *s) {
  put_visible_word(s);
  putchar('\t');
}

static void put_coded_str(coded_str *cs) {
  put_visible_word(coded_str_value(cs));
}

static void put_word_tab(coded_str *cs) {
  put_coded_str(cs);
  putchar('\t');
}

static int put_word_line(coded_str *cs) {
  put_coded_str(cs);
  putchar('\n');
  return 0;
}

static int put_table_line(ring *key, vec *value) {
  ring_display(key, (void (*)(const void *)) put_word_tab);
  vec_display(value, (void (*)(const void *)) put_successor_tab);
  putchar('\n');
  return 0;
}

static void *search_value(void *context, void *key) {
  return hashtable_search(context, key);
}
