//  ring.h : interface du module ring (buffer circulaire)

//  Un ring (anneau) mémorise un nombre fixe de références d’objets quelconques
//    dans un ordre circulaire. Tous les emplacements sont initialisés à la
//    même référence fournie lors de la création, donc le ring est toujours
//    plein.
//  Lorsqu'une nouvelle référence est ajoutée, elle remplace systématiquement
//    une référence existante (la plus ancienne).

//  Fonctionnement général :
//  - le ring stocke uniquement des références (void *), jamais les objets
//      eux-mêmes ;
//  - la capacité du ring est fixe lors de son initialisation ;
//  - les fonctions qui manipulent un ring ont un comportement indéterminé si le
//      pointeur fourni n’a pas été renvoyé par ring_init ou a été libéré ;

#include <stdlib.h>

//  struct ring : type de contrôleur regroupant les informations nécessaires
//    pour gérer le buffer circulaire.
typedef struct ring ring;

//  ring_init : renvoie un pointeur nul si ref est un pointeur nul ou si
//    capacity vaut 0. Sinon, crée un ring de capacité capacity, initialisé
//    avec la référence ref (tous les emplacements contiennent cette
//    référence). Renvoie un pointeur nul en cas de dépassement de capacité
//    ou d’échec d’allocation, sinon la référence du ring créé.
extern ring *ring_init(size_t capacity, const void *ref);

//  ring_dispose : sans effet si *rptr vaut un pointeur nul. Libère sinon les
//    ressources associées au ring pointé par *rptr puis affecte un pointeur nul
//    à *rptr.
extern void ring_dispose(ring **rptr);

//  ring_add : renvoie un pointeur nul si ref est nul, sinon, ajoute la
//    référence ref dans le ring r, en remplaçant systématiquement la référence
//    la plus ancienne et renvoie la référence remplacée.
extern void *ring_add(ring *r, const void *ref);

//  ring_value : renvoie la référence à l'indice dans le ring r (la plus
//    ancienne référence est à l'indice 0). Renvoie un pointeur nul si k est
// supérieur ou égal à la capacité du ring.
extern void *ring_value(ring *r, size_t k);

//  ring_compar : compare les références présentes dans r1 et r2 au sens de la
//    fonction de comparaison compar, en commençant par les références les plus
//    anciennes.
//    Le résultat correspond au premier indice où les références diffèrent au
//    sens de compar :
//      - renvoie une valeur strictement négative si la référence de r1 est
//      strictement inférieure à celle de r2,
//      - renvoie une valeur strictement positive si elle est strictement
//      supérieure,
//      - renvoie zéro si toutes les références comparées sont égales.
extern int ring_compar(ring *r1, ring *r2,
    int (*compar)(const void *, const void *));

//  ring_clone : crée et renvoie un nouveau ring qui contient les mêmes
//    références que le ring r, dans le même ordre (des plus anciennes aux plus
//    récentes). Renvoie un pointeur nul si l’allocation du nouveau ring échoue.
extern ring *ring_clone(ring *r);

//  ring_capacity : renvoie la capacité du ring r
extern size_t ring_capacity(ring *r);

//  ring_set_all : sans effet si ref est un pointeur nul. Sinon, remplace toutes
//    les valeurs du ring r par la référence ref.
extern void ring_set_all(ring *r, const void *ref);

//  ring_display : affiche sur la sortie standard toutes les références stockées
//    dans le ring r. La fonction put fournie doit pouvoir afficher correctement
//    sur la sortie standard chacune de ces références.
extern void ring_display(ring *r, void (*put)(const void *ref));
