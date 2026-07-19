# randtext

Programme en C qui génère du texte aléatoire à partir d'un texte source en utilisant un modèle de Markov. Il analyse les enchaînements de mots du texte d'entrée pour produire un nouveau texte dont la structure suit une distribution similaire.

---

## Fonctionnalités

- Génération de texte aléatoire par chaîne de Markov d'ordre configurable
- Lecture depuis un fichier ou l'entrée standard
- Contrôle de la longueur du texte généré et de la largeur des lignes
- Graine aléatoire configurable (résultats reproductibles)
- Mode affichage des mots distincts (`--words`)
- Mode affichage de la table des transitions (`--table`)
- Gestion des fins de lignes (`--keep-eol`)

---

## Stack technique

| Élément | Détail |
|--------|--------|
| Langage | C (standard C2x) |
| Compilation | GCC avec `-Wall -Wextra -Werror -Wpedantic` |
| Build | Make |
| Architecture | Modules indépendants avec interfaces publiques/privées |

---

## Architecture

```
randtext/
├── makefile                  # Build global (dist, clean)
├── doc/
│   └── randtext.pdf          # Documentation du programme
├── randtext/
│   ├── main.c                # Programme principal
│   └── makefile              # Build de l'exécutable
├── hashtable/
│   ├── hashtable.h           # Interface publique
│   ├── hashtable_ip.h        # Interface privée
│   └── hashtable.c           # Implémentation (non versionnée)
├── holdall/
│   ├── holdall.h
│   ├── holdall_ip.h
│   └── holdall.c             # Implémentation (non versionnée)
├── malloccp/
│   ├── malloccp.h
│   └── malloccp.c            # Implémentation (non versionnée)
├── ring/
│   ├── ring.h
│   ├── ring_ip.h
│   └── ring.c
├── vec/
│   ├── vec.h
│   ├── vec_ip.h
│   └── vec.c
├── coded_str/
│   ├── coded_str.h
│   ├── coded_str_ip.h
│   └── coded_str.c
└── options/
    ├── options.h
    └── options.c
```

### Modules

| Module | Rôle |
|--------|------|
| `hashtable` | Table de hachage générique |
| `holdall` | Conteneur générique pour stocker des pointeurs |
| `malloccp` | Allocation mémoire sécurisée |
| `ring` | Anneau circulaire (représente le contexte de Markov) |
| `vec` | Vecteur dynamique (liste des successeurs) |
| `coded_str` | Chaîne de caractères avec code entier associé |
| `options` | Parsing et gestion des options en ligne de commande |

> **Note :** Les fichiers `holdall.c`, `hashtable.c` et `malloccp.c` ne sont pas versionnés — ils doivent être fournis séparément et placés dans leurs dossiers respectifs avant compilation.

---

## Compilation

```bash
cd randtext
make
```

L'exécutable `randtext` est généré dans le dossier `randtext/`.

Pour nettoyer les fichiers objets :

```bash
make clean
```

---

## Utilisation

```bash
# Générer du texte à partir d'un fichier
./randtext [options] fichier.txt

# Lire depuis l'entrée standard
./randtext [options]

# Afficher l'aide
./randtext --help

# Afficher le manuel complet
./randtext --man
```

### Options principales

| Option | Description |
|--------|-------------|
| `--seed=N` | Graine du générateur aléatoire (résultats reproductibles) |
| `--order=N` | Ordre du modèle de Markov (nombre de mots de contexte) |
| `--limit=N` | Nombre maximum de mots générés |
| `--width=N` | Largeur maximale des lignes en sortie |
| `--words` | Afficher les mots distincts du texte source |
| `--table` | Afficher la table des transitions |
| `--keep-eol` | Conserver les fins de lignes dans les mots |
| `--usage` | Afficher le court mode d'emploi |
| `--help` | Afficher l'aide détaillée |

### Exemple
  
```bash
# Générer 200 mots à partir de moby_dick.txt avec un contexte d'ordre 2
./randtext --order=2 --limit=200 --seed=42 moby_dick.txt
```
