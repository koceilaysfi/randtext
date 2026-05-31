//  vec_ip.h : précisions sur l'implantation du module vec.

//  L'implantation repose sur un tableau dynamique de références.
//  La capacité du tableau est augmentée par réallocation lorsque nécessaire,
//    selon un facteur multiplicatif constant.

//  Lorsqu'ils ne sont pas constants, les coûts sont exprimés en fonction du
//    nombre d'insertions effectuées avec succès dans le vecteur depuis sa
//    création.

//  vec_empty : temps constant ; espace constant.
//  vec_dispose : temps constant ; espace constant.
//  vec_is_empty : temps constant ; espace constant.
//  vec_put : temps amorti constant, temps linéaire dans le pire cas lors
//    d'un redimensionnement ; espace amorti constant.
//  vec_count : temps constant ; espace constant.
//  vec_rand : temps constant ; espace constant.
//  vec_display : temps linéaire ; espace constant, sans compter le temps
//    nécessaire à l'exécution de la fonction put passée en paramètre.
