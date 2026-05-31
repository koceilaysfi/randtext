//  vec.h : partie interface du module vec (tableau dynamique générique)
//
//  Un vecteur permet la mémorisation d'une collection de références d'objets
//    quelconques, l'accès à certaines propriétés de cette collection ainsi
//    que l'exécution de fonctions sur les objets stockés.

//  Fonctionnement général :
//  - la structure de données ne stocke pas d'objets mais des références vers
//      ces objets. Les références sont du type générique « void * » ;
//  - les opérations d'allocation dynamique sont réalisées uniquement pour la
//      gestion interne du vecteur (redimensionnement du tableau), jamais pour
//      copier ou détruire les objets référencés ;
//  - les fonctions qui possèdent un paramètre de type « vec * » ou
//      « vec ** » ont un comportement indéterminé si ce paramètre ou sa
//      déréférence n'est pas l'adresse d'un vecteur préalablement renvoyée
//      avec succès par la fonction vec_empty et non révoquée depuis par
//      vec_dispose ;
//  - l'insertion d'une référence nulle est refusée ;
//  - les éléments sont stockés dans un tableau redimensionnable, l'ordre
//      correspond à l'ordre d'insertion.

#include <stdlib.h>

//  struct vec, vec : type et nom de type d'un contrôleur regroupant les
//    informations nécessaires pour gérer un vecteur dynamique.
typedef struct vec vec;

//  vec_empty : tente d'allouer les ressources nécessaires pour gérer un
//    nouveau vecteur initialement vide. Renvoie un pointeur nul en cas
//    d'échec d'allocation. Renvoie sinon un pointeur vers le contrôleur
//    associé au vecteur.
extern vec *vec_empty();

//  vec_dispose : sans effet si *vptr vaut un pointeur nul. Libère sinon
//    les ressources allouées pour la gestion du vecteur associé à *vptr
//    puis affecte un pointeur nul à *vptr.
extern void vec_dispose(vec **vptr);

//  vec_is_empty : renvoie true si le vecteur associé à v ne contient
//    aucune référence (est vide), et false sinon.
extern bool vec_is_empty(vec *v);

//  vec_put : tente d'insérer la référence ref dans le vecteur associé à v.
//    Si ref est nul ou en cas d'échec d'allocation lors du redimensionnement,
//    la fonction renvoie un pointeur nul. Sinon, la référence est ajoutée
//    à la fin du vecteur et la fonction renvoie ref.
extern void *vec_put(vec *v, const void *ref);

//  vec_count : renvoie le nombre de références actuellement stockées dans
//    le vecteur associé à v.
extern size_t vec_count(vec *v);

//  vec_rand : renvoie une référence choisie aléatoirement parmi celles
//    stockées dans le vecteur associé à v. Renvoie un pointeur nul si le
//    vecteur est vide.
extern void *vec_rand(vec *v);

//  vec_display : affiche sur la sortie standard toutes les références stockées
//    dans vecteur v. La fonction put fournie doit pouvoir afficher correctement
//    sur la sortie standard chacune de ces références.
extern void vec_display(vec *v, void (*put)(const void *ref));
