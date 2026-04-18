#ifndef CINEMANIA_H
#define CINEMANIA_H

#include "Chaine.h"
#include "Tableau.h"

//////////////////////////////////////////////////////
// Entités nommées : Acteur / Genre / Réalisateur    //
//////////////////////////////////////////////////////

#define ElementNomme_ComparaisonNom 0

typedef struct { TChaine _Nom; } TActeur;
typedef struct { TChaine _Nom; } TGenre;
typedef struct { TChaine _Nom; } TRealisateur;

//////////////////////////////////////////////////////
// Récompenses                                       //
//////////////////////////////////////////////////////

typedef enum
{
	RecompenseCible_Film = 0,
	RecompenseCible_Realisateur = 1,
	RecompenseCible_Acteur = 2
} TRecompenseCible;

typedef struct
{
	TChaine _Nom;
	TRecompenseCible _Cible;
	long _IndiceActeur; // si cible=Acteur sinon -1
} TRecompense;

//////////////////////////////////////////////////////
// RefActeur (acteur dans un film)                   //
//////////////////////////////////////////////////////

#define RefActeur_ComparaisonIndice 0

typedef struct
{
	long _IndiceActeur;
} TRefActeur;

//////////////////////////////////////////////////////
// Prototypes Acteur / Genre / Réalisateur           //
//////////////////////////////////////////////////////

char Acteur_NombreComparaisons();
bool Acteur_ComparaisonPourUnicite(char modaliteComparaison);
void Acteur_Initialiser(TActeur& e);
void Acteur_Detruire(TActeur& e);
bool Acteur_Cloner(TActeur& c, const TActeur& s);
bool Acteur_EstValide(const TActeur& e);
int  Acteur_Comparer(const void* a, const void* b, const void* ctx);
int  Acteur_Comparer(const TActeur& a, const TActeur& b, char m);
bool Acteur_Definir(TActeur& e, const char* nom);
const char* Acteur_Nom(const TActeur& e);

char Genre_NombreComparaisons();
bool Genre_ComparaisonPourUnicite(char modaliteComparaison);
void Genre_Initialiser(TGenre& e);
void Genre_Detruire(TGenre& e);
bool Genre_Cloner(TGenre& c, const TGenre& s);
bool Genre_EstValide(const TGenre& e);
int  Genre_Comparer(const void* a, const void* b, const void* ctx);
int  Genre_Comparer(const TGenre& a, const TGenre& b, char m);
bool Genre_Definir(TGenre& e, const char* nom);
const char* Genre_Nom(const TGenre& e);

char Realisateur_NombreComparaisons();
bool Realisateur_ComparaisonPourUnicite(char modaliteComparaison);
void Realisateur_Initialiser(TRealisateur& e);
void Realisateur_Detruire(TRealisateur& e);
bool Realisateur_Cloner(TRealisateur& c, const TRealisateur& s);
bool Realisateur_EstValide(const TRealisateur& e);
int  Realisateur_Comparer(const void* a, const void* b, const void* ctx);
int  Realisateur_Comparer(const TRealisateur& a, const TRealisateur& b, char m);
bool Realisateur_Definir(TRealisateur& e, const char* nom);
const char* Realisateur_Nom(const TRealisateur& e);

//////////////////////////////////////////////////////
// Prototypes RefActeur / Recompense                 //
//////////////////////////////////////////////////////

char RefActeur_NombreComparaisons();
bool RefActeur_ComparaisonPourUnicite(char modaliteComparaison);
void RefActeur_Initialiser(TRefActeur& e);
void RefActeur_Detruire(TRefActeur& e);
bool RefActeur_Cloner(TRefActeur& c, const TRefActeur& s);
bool RefActeur_EstValide(const TRefActeur& e);
int  RefActeur_Comparer(const void* a, const void* b, const void* ctx);
int  RefActeur_Comparer(const TRefActeur& a, const TRefActeur& b, char m);
bool RefActeur_Definir(TRefActeur& e, long indiceActeur);

char Recompense_NombreComparaisons();
bool Recompense_ComparaisonPourUnicite(char modaliteComparaison); // pas d'unicité
void Recompense_Initialiser(TRecompense& e);
void Recompense_Detruire(TRecompense& e);
bool Recompense_Cloner(TRecompense& c, const TRecompense& s);
bool Recompense_EstValide(const TRecompense& e);
int  Recompense_Comparer(const void* a, const void* b, const void* ctx);
int  Recompense_Comparer(const TRecompense& a, const TRecompense& b, char m);
bool Recompense_Definir(TRecompense& e, const char* nom, TRecompenseCible cible, long indiceActeur = -1);
const char* Recompense_Nom(const TRecompense& e);
TRecompenseCible Recompense_Cible(const TRecompense& e);
long Recompense_IndiceActeur(const TRecompense& e);

//////////////////////////////////////////////////////
// Déclarations tableaux (IMPORTANT: AVANT Film !)   //
//////////////////////////////////////////////////////

DECLARATION_TABLEAU_ENTITES(TabActeurs, Acteur);
DECLARATION_TABLEAU_ENTITES(TabGenres, Genre);
DECLARATION_TABLEAU_ENTITES(TabRealisateurs, Realisateur);
DECLARATION_TABLEAU_ENTITES(TabRecompenses, Recompense);
DECLARATION_TABLEAU_ENTITES(TabRefActeurs, RefActeur);

//////////////////////////////////////////////////////
// Film / Festival                                   //
//////////////////////////////////////////////////////

#define Film_ComparaisonTitre 0
#define Festival_ComparaisonNom 0

typedef struct
{
	TChaine _Titre;
	long _IndiceRealisateur;
	long _IndiceGenre;
	TTabRefActeurs _Acteurs;
	TTabRecompenses _Recompenses;
} TFilm;

char Film_NombreComparaisons();
bool Film_ComparaisonPourUnicite(char modaliteComparaison);
void Film_Initialiser(TFilm& e);
void Film_Detruire(TFilm& e);
bool Film_Cloner(TFilm& c, const TFilm& s);
bool Film_EstValide(const TFilm& e);
int  Film_Comparer(const void* a, const void* b, const void* ctx);
int  Film_Comparer(const TFilm& a, const TFilm& b, char m);
bool Film_DefinirTitre(TFilm& e, const char* titre);
const char* Film_Titre(const TFilm& e);
bool Film_DefinirGenre(TFilm& e, long indiceGenre);
bool Film_DefinirRealisateur(TFilm& e, long indiceRealisateur);
long Film_IndiceGenre(const TFilm& e);
long Film_IndiceRealisateur(const TFilm& e);
bool Film_AjouterActeur(TFilm& e, long indiceActeur);
bool Film_AjouterRecompense(TFilm& e, const TRecompense& r);
long Film_NombreRecompenses(const TFilm& e);
const TRecompense& Film_Recompense(const TFilm& e, long i);

DECLARATION_TABLEAU_ENTITES(TabFilms, Film);

typedef struct
{
	TChaine _Nom;
	TTabFilms _Films;
} TFestival;

char Festival_NombreComparaisons();
bool Festival_ComparaisonPourUnicite(char modaliteComparaison);
void Festival_Initialiser(TFestival& e);
void Festival_Detruire(TFestival& e);
bool Festival_Cloner(TFestival& c, const TFestival& s);
bool Festival_EstValide(const TFestival& e);
int  Festival_Comparer(const void* a, const void* b, const void* ctx);
int  Festival_Comparer(const TFestival& a, const TFestival& b, char m);
bool Festival_Definir(TFestival& e, const char* nom);
const char* Festival_Nom(const TFestival& e);
bool Festival_AjouterFilm(TFestival& e, const TFilm& f);
long Festival_NombreFilms(const TFestival& e);
const TFilm& Festival_Film(const TFestival& e, long i);

DECLARATION_TABLEAU_ENTITES(TabFestivals, Festival);

//////////////////////////////////////////////////////
// Racine                                            //
//////////////////////////////////////////////////////

typedef struct
{
	TTabFestivals _Festivals;
	TTabGenres _Genres;
	TTabRealisateurs _Realisateurs;
	TTabActeurs _Acteurs;
} TCinemania;

//////////////////////////////////////////////////////
// CCinemania : API                                  //
//////////////////////////////////////////////////////

void Cinemania_Initialiser(TCinemania& c);
void Cinemania_Detruire(TCinemania& c);

bool Cinemania_Charger(TCinemania& c, const char* nomFichier);

long Cinemania_TrouverOuAjouterActeur(TCinemania& c, const char* nom);
long Cinemania_TrouverOuAjouterGenre(TCinemania& c, const char* nom);
long Cinemania_TrouverOuAjouterRealisateur(TCinemania& c, const char* nom);
long Cinemania_TrouverOuAjouterFestival(TCinemania& c, const char* nom);

bool Cinemania_GenererTableauActeursRA(const TCinemania& c, const char* nomFichierHtml);
bool Cinemania_GenererTableauRealisateur(const TCinemania& c, long indiceRealisateur, const char* nomFichierHtml);

bool Cinemania_RealisateursAvecRecompenses(const TCinemania& c, long*& indices, long& n);

#endif
