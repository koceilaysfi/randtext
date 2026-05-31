#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>

//  struct options, options : structure regroupant les paramètres nécessaires
//    au fonctionnement de randtext.
typedef struct options options;

//  options_init : tente d'allouer et d'initialiser une nouvelle structure
//    options avec les valeurs par défaut de randtext.
//    Le mode initial est la génération normale, aucun fichier n'est
// sélectionné,
//    et les options booléennes valent false.
//    Renvoie nullptr en cas d'échec d'allocation, sinon un pointeur vers la
//    structure créée.
extern options *options_init();

//  options_dispose : sans effet si *optptr vaut nullptr.
//    Libère la structure options pointée par *optptr puis affecte nullptr à
//    *optptr.
extern void options_dispose(options **optptr);

//  options_display_options_value : renvoie true si l'affichage des options
//    courantes a été demandé, false sinon.
extern bool options_display_options_value(const options *opt);

//  options_is_usage : renvoie true si le mode courant est l'affichage du court
//    mode d'emploi, false sinon.
extern bool options_is_usage(const options *opt);

//  options_is_help : renvoie true si le mode courant est l'affichage de l'aide
//    détaillée, false sinon.
extern bool options_is_help(const options *opt);

//  options_is_man : renvoie true si le mode courant est l'affichage de la page
//    de manuel, false sinon.
extern bool options_is_man(const options *opt);

//  options_is_words : renvoie true si le mode courant est l'affichage des mots
//    distincts, false sinon.
extern bool options_is_words(const options *opt);

//  options_is_table : renvoie true si le mode courant est l'affichage de la
//    table des transitions, false sinon.
extern bool options_is_table(const options *opt);

//  options_filename : renvoie le nom du fichier source sélectionné, ou nullptr
//    si aucun fichier n'a été fourni.
extern const char *options_filename(const options *opt);

//  options_dash_operand_is_stdin : renvoie true si l'opérande "-" désigne
//    l'entrée standard, false sinon.
extern bool options_dash_operand_is_stdin(const options *opt);

//  options_seed : renvoie la graine du générateur pseudo-aléatoire.
extern unsigned int options_seed(const options *opt);

//  options_order : renvoie l'ordre de génération.
extern size_t options_order(const options *opt);

//  options_word_size : renvoie la taille maximale des mots stockés.
extern size_t options_word_size(const options *opt);

//  options_keep_end_of_lines : renvoie true si les fins de ligne doivent être
//    conservées, false sinon.
extern bool options_keep_end_of_lines(const options *opt);

//  options_limit : renvoie le nombre maximal de mots à générer.
extern size_t options_limit(const options *opt);

//  options_width : renvoie la largeur maximale d'affichage.
extern size_t options_width(const options *opt);

//  options_usage : affiche sur stream un court mode d'emploi de randtext.
extern void options_usage(FILE *stream, const char *progname);

//  options_version : affiche sur stream la version de randtext.
extern void options_version(FILE *stream);

//  options_help : affiche sur stream une aide détaillée de randtext.
void options_help(FILE *stream);

//  options_man : affiche sur stream une page de manuel détaillée de randtext.
void options_man(FILE *stream);

//  options_display : affiche sur stream les valeurs courantes des options
//    contenues dans la structure pointée par opt.
extern void options_display(FILE *stream, const options *opt);

//  options_parse : analyse les paramètres argc et argv de la ligne de commande
//    et modifie la structure pointée par opt en conséquence. Renvoie zéro en
//    cas de succès. Renvoie une valeur non nulle si une option est inconnue,
//    si un argument d'option est invalide ou manquant, ou si plusieurs fichiers
//    sont donnés.
extern int options_parse(int argc, char *argv[], options *opt);
