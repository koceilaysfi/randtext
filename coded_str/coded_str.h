//  coded_str.h : partie interface d'un module pour la spécification
//    du TDA coded_str (chaîne associée à un code entier).

//  Fonctionnement général :
//  - la structure coded_str encapsule une chaîne de caractères et un entier ;
//  - la chaîne n'est pas copiée lors de l'initialisation : seul le pointeur
//      vers la chaîne est conservé ;
//  - l'appelant reste responsable de la gestion mémoire de la chaîne ;
//  - les fonctions qui prennent un paramètre de type « coded_str * » ou
//      « coded_str ** » ont un comportement indéterminé si ce paramètre n'est
//      pas issu d'un appel réussi à coded_str_init ou a été révoqué par
//      coded_str_dispose ;
//  - aucune fonction n'accepte un pointeur nul sauf mention explicite ;
//  - les fonctions retournant un pointeur renvoient nullptr en cas d'échec.

#include <stdlib.h>

//  struct coded_str : type et nom de type d'un contrôleur regroupant une chaîne
//    de caractères et un code entier.
typedef struct coded_str coded_str;

//  coded_str_init : tente d'allouer et d'initialiser un nouvel objet coded_str
//    contenant le pointeur s et la valeur code.
//    La chaîne pointée par s n'est pas copiée : seul le pointeur est conservé.
//    L'appelant doit garantir la validité de la chaîne pendant toute la durée
//    de vie de l'objet.
//    Renvoie nullptr si s est nullptr ou en cas d'échec d'allocation.
//    Renvoie sinon un pointeur vers le nouvel objet.
extern coded_str *coded_str_init(const char *s, int code);

//  coded_str_dispose : sans effet si *csptr vaut nullptr. Libère uniquement
//    la structure coded_str (pas la chaîne, dont la libération incombe à
//    l'appelant) puis affecte nullptr à *csptr.
extern void coded_str_dispose(coded_str **csptr);

//  coded_str_value : renvoie le pointeur vers la chaîne contenue dans cs.
extern char *coded_str_value(coded_str *cs);

//  coded_str_code : renvoie la valeur entière associée à cs.
extern int coded_str_code(coded_str *cs);

//  coded_str_compar : compare deux coded_str en fonction de leur code.
//    Renvoie une valeur négative si le code de cs1 est strictement inférieur
//    à celui de cs2, zéro si les deux codes sont égaux, et une valeur
//    positive sinon.
extern int coded_str_compar(coded_str *cs1, coded_str *cs2);

//  coded_str_display : écrit la chaîne contenue dans cs sur la sortie
//    standard.
extern void coded_str_display(coded_str *cs);
