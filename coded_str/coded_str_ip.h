//  coded_str.h : précisions sur l'implantation du module coded_str.

//  Le module représente une chaîne de caractères associée à un code entier.
//  La chaîne n'est pas copiée lors de l'initialisation : seul le pointeur
//  vers la chaîne est conservé.
//  L'objet contient un pointeur vers la chaîne et un entier représentant son
//  code.

//  L’allocation mémoire de la structure est explicite et doit être libérée via
//  coded_str_dispose.

//  Les coûts sont exprimés en fonction de la taille de la chaîne.

//  coded_str_init    : temps constant ; espace constant.
//  coded_str_dispose : temps constant ; espace constant.
//  coded_str_value   : temps constant ; espace constant.
//  coded_str_code    : temps constant ; espace constant.
//  coded_str_compar  : temps constant ; espace constant.
//  coded_str_display : temps linéaire ; espace constant.
