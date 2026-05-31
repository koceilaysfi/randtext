//  ring_ip.h : précisions sur l'implantation du module ring.

//  L'implantation utilise un tableau dynamique circulaire de références.
//  Tous les emplacements sont initialisés à la même référence fournie lors de
//    l'appel à ring_init, donc le ring est toujours plein.
//  L'ajout d'une référence remplace systématiquement la plus ancienne.

//  Les coûts sont exprimés en fonction de la capacité du ring.

//  ring_init     : temps linéaire en la longueur ; espace linéaire en la
//                  longueur.
//  ring_dispose  : temps constant ; espace constant.
//  ring_add      : temps constant ; espace constant.
//  ring_value    : temps constant ; espace constant.
//  ring_compar   : temps linéaire en la longueur; espace constant (hors temps
//                  de compar).
//  ring_clone    : temps linéaire en la longueur ; espace linéaire en la
//                  longueur.
//  ring_capacity : temps constant ; espace constant.
//  ring_set_all  : temps linéaire en la longueur ; espace constant.
//  ring_display  : temps linéaire en la longueur ; espace constant.
