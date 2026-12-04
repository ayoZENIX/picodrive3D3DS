#ifndef _3DSTHEME_H_
#define _3DSTHEME_H_

// Thèmes de couleurs du menu (couleurs au format 0xRRGGBB).
typedef struct
{
    const char *name;

    int barBack;            // barres du haut (onglets) et du bas
    int barText;            // texte de la barre du bas, onglet actif
    int tabInactive;        // texte des onglets inactifs
    int tabIndicator;       // soulignement de l'onglet actif
    int battery;            // contour/remplissage de la batterie

    int bodyBack;           // fond de la liste
    int selBack;            // fond de la ligne sélectionnée
    int selText;            // texte de la ligne sélectionnée
    int selDesc;            // description (ligne sélectionnée)
    int checked;            // (réservé) texte d'un élément coché
    int normal;             // texte normal
    int normalDesc;         // description (ligne non sélectionnée)
    int disabled;           // texte désactivé / case décochée
    int header;             // titres de section
    int subtitle;           // sous-titre (dossier courant)
} STheme;

#define THEME_COUNT 5

void            theme3dsSet(int index);
int             theme3dsGetIndex();
const STheme    *theme3dsGet();

#endif
