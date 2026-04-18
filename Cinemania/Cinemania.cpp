#include "BisConsole.h"
#include "ConsolePlus.h"
#include "TraitementsChaine.h"
#include "Fichier.h"
#include "Cinemania.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//////////////////////////////////////////////////////
// Macros pour éviter de répéter le même code        //
//////////////////////////////////////////////////////

static bool DefinirNom(TChaine& ch, const char* nom)
{
	return Chaine_Definir(ch, nom, 1);
}

static int ComparerNom(const TChaine& a, const TChaine& b, bool strict = false)
{
	return Chaine_Comparer(a, b, strict);
}

//////////////////////////////////////////////////////
// Acteur                                            //
//////////////////////////////////////////////////////

char Acteur_NombreComparaisons() { return 1; }
bool Acteur_ComparaisonPourUnicite(char m) { return (m == ElementNomme_ComparaisonNom); }

void Acteur_Initialiser(TActeur& e) { Chaine_Initialiser(e._Nom); }
void Acteur_Detruire(TActeur& e) { Chaine_Detruire(e._Nom); }
bool Acteur_Cloner(TActeur& c, const TActeur& s) { return Chaine_Cloner(c._Nom, s._Nom); }
bool Acteur_EstValide(const TActeur& e) { return Chaine_EstValide(e._Nom); }

int Acteur_Comparer(const void* a, const void* b, const void* ctx)
{
	return Acteur_Comparer(*((const TActeur*)a), *((const TActeur*)b), *((char*)ctx));
}
int Acteur_Comparer(const TActeur& a, const TActeur& b, char)
{
	return ComparerNom(a._Nom, b._Nom, false);
}
bool Acteur_Definir(TActeur& e, const char* nom) { return DefinirNom(e._Nom, nom); }
const char* Acteur_Nom(const TActeur& e) { return Chaine_Contenu(e._Nom); }

IMPLEMENTATION_TABLEAU_ENTITES(TabActeurs, Acteur);

//////////////////////////////////////////////////////
// Genre                                             //
//////////////////////////////////////////////////////

char Genre_NombreComparaisons() { return 1; }
bool Genre_ComparaisonPourUnicite(char m) { return (m == ElementNomme_ComparaisonNom); }

void Genre_Initialiser(TGenre& e) { Chaine_Initialiser(e._Nom); }
void Genre_Detruire(TGenre& e) { Chaine_Detruire(e._Nom); }
bool Genre_Cloner(TGenre& c, const TGenre& s) { return Chaine_Cloner(c._Nom, s._Nom); }
bool Genre_EstValide(const TGenre& e) { return Chaine_EstValide(e._Nom); }

int Genre_Comparer(const void* a, const void* b, const void* ctx)
{
	return Genre_Comparer(*((const TGenre*)a), *((const TGenre*)b), *((char*)ctx));
}
int Genre_Comparer(const TGenre& a, const TGenre& b, char)
{
	return ComparerNom(a._Nom, b._Nom, false);
}
bool Genre_Definir(TGenre& e, const char* nom) { return DefinirNom(e._Nom, nom); }
const char* Genre_Nom(const TGenre& e) { return Chaine_Contenu(e._Nom); }

IMPLEMENTATION_TABLEAU_ENTITES(TabGenres, Genre);

//////////////////////////////////////////////////////
// Réalisateur                                       //
//////////////////////////////////////////////////////

char Realisateur_NombreComparaisons() { return 1; }
bool Realisateur_ComparaisonPourUnicite(char m) { return (m == ElementNomme_ComparaisonNom); }

void Realisateur_Initialiser(TRealisateur& e) { Chaine_Initialiser(e._Nom); }
void Realisateur_Detruire(TRealisateur& e) { Chaine_Detruire(e._Nom); }
bool Realisateur_Cloner(TRealisateur& c, const TRealisateur& s) { return Chaine_Cloner(c._Nom, s._Nom); }
bool Realisateur_EstValide(const TRealisateur& e) { return Chaine_EstValide(e._Nom); }

int Realisateur_Comparer(const void* a, const void* b, const void* ctx)
{
	return Realisateur_Comparer(*((const TRealisateur*)a), *((const TRealisateur*)b), *((char*)ctx));
}
int Realisateur_Comparer(const TRealisateur& a, const TRealisateur& b, char)
{
	return ComparerNom(a._Nom, b._Nom, false);
}
bool Realisateur_Definir(TRealisateur& e, const char* nom) { return DefinirNom(e._Nom, nom); }
const char* Realisateur_Nom(const TRealisateur& e) { return Chaine_Contenu(e._Nom); }

IMPLEMENTATION_TABLEAU_ENTITES(TabRealisateurs, Realisateur);

//////////////////////////////////////////////////////
// RefActeur                                         //
//////////////////////////////////////////////////////

char RefActeur_NombreComparaisons() { return 1; }
bool RefActeur_ComparaisonPourUnicite(char m) { return (m == RefActeur_ComparaisonIndice); }

void RefActeur_Initialiser(TRefActeur& e) { e._IndiceActeur = -1; }
void RefActeur_Detruire(TRefActeur&) {}
bool RefActeur_Cloner(TRefActeur& c, const TRefActeur& s) { c._IndiceActeur = s._IndiceActeur; return true; }
bool RefActeur_EstValide(const TRefActeur& e) { return (e._IndiceActeur >= 0); }

int RefActeur_Comparer(const void* a, const void* b, const void* ctx)
{
	return RefActeur_Comparer(*((const TRefActeur*)a), *((const TRefActeur*)b), *((char*)ctx));
}
int RefActeur_Comparer(const TRefActeur& a, const TRefActeur& b, char)
{
	if (a._IndiceActeur < b._IndiceActeur) return -1;
	if (a._IndiceActeur > b._IndiceActeur) return 1;
	return 0;
}
bool RefActeur_Definir(TRefActeur& e, long indiceActeur)
{
	e._IndiceActeur = indiceActeur;
	return true;
}

IMPLEMENTATION_TABLEAU_ENTITES(TabRefActeurs, RefActeur);

//////////////////////////////////////////////////////
// Recompense                                        //
//////////////////////////////////////////////////////

char Recompense_NombreComparaisons() { return 1; }
bool Recompense_ComparaisonPourUnicite(char) { return false; } // pas d'unicité (on autorise les doublons)

void Recompense_Initialiser(TRecompense& e)
{
	Chaine_Initialiser(e._Nom);
	e._Cible = RecompenseCible_Film;
	e._IndiceActeur = -1;
}
void Recompense_Detruire(TRecompense& e)
{
	Chaine_Detruire(e._Nom);
}
bool Recompense_Cloner(TRecompense& c, const TRecompense& s)
{
	c._Cible = s._Cible;
	c._IndiceActeur = s._IndiceActeur;
	return Chaine_Cloner(c._Nom, s._Nom);
}
bool Recompense_EstValide(const TRecompense& e)
{
	return Chaine_EstValide(e._Nom);
}

int Recompense_Comparer(const void* a, const void* b, const void* ctx)
{
	return Recompense_Comparer(*((const TRecompense*)a), *((const TRecompense*)b), *((char*)ctx));
}
int Recompense_Comparer(const TRecompense& a, const TRecompense& b, char)
{
	// comparaison par nom uniquement (utile si on veut trier)
	return ComparerNom(a._Nom, b._Nom, false);
}
bool Recompense_Definir(TRecompense& e, const char* nom, TRecompenseCible cible, long indiceActeur)
{
	e._Cible = cible;
	e._IndiceActeur = indiceActeur;
	return DefinirNom(e._Nom, nom);
}
const char* Recompense_Nom(const TRecompense& e) { return Chaine_Contenu(e._Nom); }
TRecompenseCible Recompense_Cible(const TRecompense& e) { return e._Cible; }
long Recompense_IndiceActeur(const TRecompense& e) { return e._IndiceActeur; }

IMPLEMENTATION_TABLEAU_ENTITES(TabRecompenses, Recompense);

//////////////////////////////////////////////////////
// Film                                              //
//////////////////////////////////////////////////////

char Film_NombreComparaisons() { return 1; }
bool Film_ComparaisonPourUnicite(char m) { return (m == Film_ComparaisonTitre); }

void Film_Initialiser(TFilm& e)
{
	Chaine_Initialiser(e._Titre);
	e._IndiceRealisateur = -1;
	e._IndiceGenre = -1;
	TabRefActeurs_Initialiser(e._Acteurs);
	TabRecompenses_Initialiser(e._Recompenses);
}
void Film_Detruire(TFilm& e)
{
	TabRefActeurs_Detruire(e._Acteurs);
	TabRecompenses_Detruire(e._Recompenses);
	Chaine_Detruire(e._Titre);
}
bool Film_Cloner(TFilm& c, const TFilm& s)
{
	c._IndiceRealisateur = s._IndiceRealisateur;
	c._IndiceGenre = s._IndiceGenre;
	if (!Chaine_Cloner(c._Titre, s._Titre)) return false;
	if (!TabRefActeurs_Cloner(c._Acteurs, s._Acteurs)) return false;
	if (!TabRecompenses_Cloner(c._Recompenses, s._Recompenses)) return false;
	return true;
}
bool Film_EstValide(const TFilm& e)
{
	return Chaine_EstValide(e._Titre);
}

int Film_Comparer(const void* a, const void* b, const void* ctx)
{
	return Film_Comparer(*((const TFilm*)a), *((const TFilm*)b), *((char*)ctx));
}
int Film_Comparer(const TFilm& a, const TFilm& b, char)
{
	return ComparerNom(a._Titre, b._Titre, false);
}

bool Film_DefinirTitre(TFilm& e, const char* titre) { return DefinirNom(e._Titre, titre); }
const char* Film_Titre(const TFilm& e) { return Chaine_Contenu(e._Titre); }

bool Film_DefinirGenre(TFilm& e, long indiceGenre) { e._IndiceGenre = indiceGenre; return true; }
bool Film_DefinirRealisateur(TFilm& e, long indiceRealisateur) { e._IndiceRealisateur = indiceRealisateur; return true; }

long Film_IndiceGenre(const TFilm& e) { return e._IndiceGenre; }
long Film_IndiceRealisateur(const TFilm& e) { return e._IndiceRealisateur; }

bool Film_AjouterActeur(TFilm& e, long indiceActeur)
{
	TRefActeur ra;
	RefActeur_Initialiser(ra);
	RefActeur_Definir(ra, indiceActeur);

	// éviter doublons (unicité sur indice)
	long i = TabRefActeurs_Rechercher(e._Acteurs, ra, RefActeur_ComparaisonIndice);
	if (i >= 0) { RefActeur_Detruire(ra); return true; }

	bool ok = TabRefActeurs_Ajouter(e._Acteurs, ra);
	RefActeur_Detruire(ra);
	return ok;
}

bool Film_AjouterRecompense(TFilm& e, const TRecompense& r)
{
	return TabRecompenses_Ajouter(e._Recompenses, r);
}

long Film_NombreRecompenses(const TFilm& e) { return TabRecompenses_Nombre(e._Recompenses); }
const TRecompense& Film_Recompense(const TFilm& e, long i) { return TabRecompenses_Element(e._Recompenses, i); }

IMPLEMENTATION_TABLEAU_ENTITES(TabFilms, Film);

//////////////////////////////////////////////////////
// Festival                                          //
//////////////////////////////////////////////////////

char Festival_NombreComparaisons() { return 1; }
bool Festival_ComparaisonPourUnicite(char m) { return (m == Festival_ComparaisonNom); }

void Festival_Initialiser(TFestival& e)
{
	Chaine_Initialiser(e._Nom);
	TabFilms_Initialiser(e._Films);
}
void Festival_Detruire(TFestival& e)
{
	TabFilms_Detruire(e._Films);
	Chaine_Detruire(e._Nom);
}
bool Festival_Cloner(TFestival& c, const TFestival& s)
{
	if (!Chaine_Cloner(c._Nom, s._Nom)) return false;
	if (!TabFilms_Cloner(c._Films, s._Films)) return false;
	return true;
}
bool Festival_EstValide(const TFestival& e) { return Chaine_EstValide(e._Nom); }

int Festival_Comparer(const void* a, const void* b, const void* ctx)
{
	return Festival_Comparer(*((const TFestival*)a), *((const TFestival*)b), *((char*)ctx));
}
int Festival_Comparer(const TFestival& a, const TFestival& b, char)
{
	return ComparerNom(a._Nom, b._Nom, false);
}
bool Festival_Definir(TFestival& e, const char* nom) { return DefinirNom(e._Nom, nom); }
const char* Festival_Nom(const TFestival& e) { return Chaine_Contenu(e._Nom); }

bool Festival_AjouterFilm(TFestival& e, const TFilm& f) { return TabFilms_Ajouter(e._Films, f); }
long Festival_NombreFilms(const TFestival& e) { return TabFilms_Nombre(e._Films); }
const TFilm& Festival_Film(const TFestival& e, long i) { return TabFilms_Element(e._Films, i); }

IMPLEMENTATION_TABLEAU_ENTITES(TabFestivals, Festival);

//////////////////////////////////////////////////////
// CCinemania                                        //
//////////////////////////////////////////////////////

void Cinemania_Initialiser(TCinemania& c)
{
	TabFestivals_Initialiser(c._Festivals);
	TabGenres_Initialiser(c._Genres);
	TabRealisateurs_Initialiser(c._Realisateurs);
	TabActeurs_Initialiser(c._Acteurs);
}

void Cinemania_Detruire(TCinemania& c)
{
	TabFestivals_Detruire(c._Festivals);
	TabGenres_Detruire(c._Genres);
	TabRealisateurs_Detruire(c._Realisateurs);
	TabActeurs_Detruire(c._Acteurs);
}

long Cinemania_TrouverOuAjouterActeur(TCinemania& c, const char* nom)
{
	TActeur a; Acteur_Initialiser(a);
	Acteur_Definir(a, nom);
	long i = TabActeurs_Rechercher(c._Acteurs, a, ElementNomme_ComparaisonNom);
	if (i < 0)
	{
		if (TabActeurs_Ajouter(c._Acteurs, a)) i = TabActeurs_Nombre(c._Acteurs) - 1;
	}
	Acteur_Detruire(a);
	return i;
}

long Cinemania_TrouverOuAjouterGenre(TCinemania& c, const char* nom)
{
	TGenre g; Genre_Initialiser(g);
	Genre_Definir(g, nom);
	long i = TabGenres_Rechercher(c._Genres, g, ElementNomme_ComparaisonNom);
	if (i < 0)
	{
		if (TabGenres_Ajouter(c._Genres, g)) i = TabGenres_Nombre(c._Genres) - 1;
	}
	Genre_Detruire(g);
	return i;
}

long Cinemania_TrouverOuAjouterRealisateur(TCinemania& c, const char* nom)
{
	TRealisateur r; Realisateur_Initialiser(r);
	Realisateur_Definir(r, nom);
	long i = TabRealisateurs_Rechercher(c._Realisateurs, r, ElementNomme_ComparaisonNom);
	if (i < 0)
	{
		if (TabRealisateurs_Ajouter(c._Realisateurs, r)) i = TabRealisateurs_Nombre(c._Realisateurs) - 1;
	}
	Realisateur_Detruire(r);
	return i;
}

long Cinemania_TrouverOuAjouterFestival(TCinemania& c, const char* nom)
{
	TFestival f; Festival_Initialiser(f);
	Festival_Definir(f, nom);
	long i = TabFestivals_Rechercher(c._Festivals, f, Festival_ComparaisonNom);
	if (i < 0)
	{
		if (TabFestivals_Ajouter(c._Festivals, f)) i = TabFestivals_Nombre(c._Festivals) - 1;
	}
	Festival_Detruire(f);
	return i;
}

//////////////////////////////////////////////////////
// Chargement via callback (comme DD3)               //
//////////////////////////////////////////////////////

typedef struct
{
	TCinemania* cine;
	long iFestival;
	long iFilm;
} TContexteChargement;

static bool Cinemania_TraiterChamps(size_t n, char** champs, const void* ctx)
{
	TContexteChargement& c = *((TContexteChargement*)ctx);
	if (n < 2) return true;
	const char* code = champs[0];

	if (strcmp(code, "FE") == 0)
	{
		c.iFestival = Cinemania_TrouverOuAjouterFestival(*c.cine, champs[1]);
		c.iFilm = -1;
		return true;
	}

	if (strcmp(code, "FI") == 0)
	{
		if (c.iFestival < 0) return true;

		TFilm f; Film_Initialiser(f);
		if (Film_DefinirTitre(f, champs[1]))
		{
			TFestival& fest = *((TFestival*)&TabFestivals_Element(c.cine->_Festivals, c.iFestival)); // hack: on va réécrire
			// Comme TabFestivals_Element retourne const&, on passe par suppression/réinsertion (stable + simple)
			TFestival copie; Festival_Initialiser(copie);
			Festival_Cloner(copie, TabFestivals_Element(c.cine->_Festivals, c.iFestival));
			TabFestivals_Supprimer(c.cine->_Festivals, c.iFestival);
			Festival_AjouterFilm(copie, f);
			TabFestivals_Inserer(c.cine->_Festivals, copie, c.iFestival);
			Festival_Detruire(copie);

			// film courant = dernier ajouté
			c.iFilm = Festival_NombreFilms(TabFestivals_Element(c.cine->_Festivals, c.iFestival)) - 1;
		}
		Film_Detruire(f);
		return true;
	}

	// à partir d'ici: nécessite festival + film courant
	if ((c.iFestival < 0) || (c.iFilm < 0)) return true;

	// récupérer une copie du festival, modifier, puis réinsérer (pour contourner le const&)
	TFestival copieFest; Festival_Initialiser(copieFest);
	Festival_Cloner(copieFest, TabFestivals_Element(c.cine->_Festivals, c.iFestival));
	TFilm& film = *((TFilm*)&TabFilms_Element(copieFest._Films, c.iFilm)); // ici on a bien accès (copie modifiable)

	if (strcmp(code, "GE") == 0)
	{
		long ig = Cinemania_TrouverOuAjouterGenre(*c.cine, champs[1]);
		Film_DefinirGenre(film, ig);
	}
	else if (strcmp(code, "RE") == 0)
	{
		long ir = Cinemania_TrouverOuAjouterRealisateur(*c.cine, champs[1]);
		Film_DefinirRealisateur(film, ir);
	}
	else if (strcmp(code, "AC") == 0)
	{
		long ia = Cinemania_TrouverOuAjouterActeur(*c.cine, champs[1]);
		Film_AjouterActeur(film, ia);
	}
	else if (strcmp(code, "RF") == 0)
	{
		TRecompense r; Recompense_Initialiser(r);
		Recompense_Definir(r, champs[1], RecompenseCible_Film, -1);
		Film_AjouterRecompense(film, r);
		Recompense_Detruire(r);
	}
	else if (strcmp(code, "RR") == 0)
	{
		TRecompense r; Recompense_Initialiser(r);
		Recompense_Definir(r, champs[1], RecompenseCible_Realisateur, -1);
		Film_AjouterRecompense(film, r);
		Recompense_Detruire(r);
	}
	else if (strcmp(code, "RA") == 0)
	{
		if (n < 3) { Festival_Detruire(copieFest); return true; }
		long ia = Cinemania_TrouverOuAjouterActeur(*c.cine, champs[2]);

		TRecompense r; Recompense_Initialiser(r);
		Recompense_Definir(r, champs[1], RecompenseCible_Acteur, ia);
		Film_AjouterRecompense(film, r);
		Recompense_Detruire(r);
	}

	// réécriture du festival modifié dans le tableau principal
	TabFestivals_Supprimer(c.cine->_Festivals, c.iFestival);
	TabFestivals_Inserer(c.cine->_Festivals, copieFest, c.iFestival);
	Festival_Detruire(copieFest);

	return true;
}

bool Cinemania_Charger(TCinemania& c, const char* nomFichier)
{
	TContexteChargement ctx;
	ctx.cine = &c;
	ctx.iFestival = -1;
	ctx.iFilm = -1;
	return Fichier_Lire(nomFichier, Cinemania_TraiterChamps, &ctx, '\t');
}

//////////////////////////////////////////////////////
// Outils: nettoyage nom fichier                     //
//////////////////////////////////////////////////////

static void NettoyerNomFichier(char* s)
{
	if (s == NULL) return;
	for (; *s != 0; s++)
	{
		*s = EnMinusculeSansAccent(*s);
		if (!EstLettreMinusculeNonAccentuee(*s) && !EstChiffre(*s) && (*s != '.') && (*s != '_'))
			*s = '_';
	}
}

//////////////////////////////////////////////////////
// Liste réalisateurs ayant au moins une récompense  //
//////////////////////////////////////////////////////

bool Cinemania_RealisateursAvecRecompenses(const TCinemania& c, long*& indices, long& n)
{
	indices = NULL;
	n = 0;
	long nbR = TabRealisateurs_Nombre(c._Realisateurs);
	if (nbR <= 0) return true;

	bool* ok = (bool*)malloc(nbR * sizeof(bool));
	if (ok == NULL) return false;
	for (long i = 0; i < nbR; i++) ok[i] = false;

	for (long iF = 0, nF = TabFestivals_Nombre(c._Festivals); iF < nF; iF++)
	{
		const TFestival& fest = TabFestivals_Element(c._Festivals, iF);
		for (long iFi = 0, nFi = Festival_NombreFilms(fest); iFi < nFi; iFi++)
		{
			const TFilm& film = Festival_Film(fest, iFi);
			if (Film_IndiceRealisateur(film) < 0) continue;
			if (Film_NombreRecompenses(film) > 0)
				ok[Film_IndiceRealisateur(film)] = true;
		}
	}

	for (long i = 0; i < nbR; i++) if (ok[i]) n++;

	if (n == 0) { free(ok); return true; }

	indices = (long*)malloc(n * sizeof(long));
	if (indices == NULL) { free(ok); return false; }

	long k = 0;
	for (long i = 0; i < nbR; i++) if (ok[i]) indices[k++] = i;

	free(ok);
	return true;
}

//////////////////////////////////////////////////////
// HTML : tableau acteur (RA)                        //
//////////////////////////////////////////////////////

typedef struct
{
	const TCinemania* cine;
	long* indicesActeurs;
	long nActeurs;
	TChaine* recompenses; // liste noms recompenses RA
	long nRecompenses;
	long* counts; // nRecompenses * nActeurs
} TCtxActeurs;

static long FindOuAjouterNom(TChaine*& liste, long& n, const char* nom)
{
	for (long i = 0; i < n; i++)
	{
		if (ComparerChaine(Chaine_Contenu(liste[i]), nom) == 0) return i;
	}
	TChaine* nv = (TChaine*)realloc(liste, (n + 1) * sizeof(TChaine));
	if (nv == NULL) return -1;
	liste = nv;
	Chaine_Initialiser(liste[n]);
	if (!Chaine_Definir(liste[n], nom, 1)) return -1;
	n++;
	return n - 1;
}

static long FindOuAjouterIndice(long*& liste, long& n, long indice)
{
	for (long i = 0; i < n; i++) if (liste[i] == indice) return i;
	long* nv = (long*)realloc(liste, (n + 1) * sizeof(long));
	if (nv == NULL) return -1;
	liste = nv;
	liste[n++] = indice;
	return n - 1;
}

static bool GenActeurs(FILE* f, const char* indent, const void* vctx)
{
	const TCtxActeurs& ctx = *((const TCtxActeurs*)vctx);
	const TCinemania& c = *ctx.cine;

	fprintf(f, "%s<h1>Récompenses des acteurs (RA)</h1>\n", indent);
	fprintf(f, "%s<table>\n", indent); Indent_Inc(indent);

	// header
	fprintf(f, "%s<thead><tr>\n", indent); Indent_Inc(indent);
	fprintf(f, "%s<th>Récompense \\ Acteur</th>\n", indent);
	for (long a = 0; a < ctx.nActeurs; a++)
	{
		const TActeur& act = TabActeurs_Element(c._Acteurs, ctx.indicesActeurs[a]);
		fprintf(f, "%s<th>%s</th>\n", indent, Acteur_Nom(act));
	}
	Indent_Dec(indent);
	fprintf(f, "%s</tr></thead>\n", indent);

	// body
	fprintf(f, "%s<tbody>\n", indent); Indent_Inc(indent);
	for (long r = 0; r < ctx.nRecompenses; r++)
	{
		fprintf(f, "%s<tr>\n", indent); Indent_Inc(indent);
		fprintf(f, "%s<th>%s</th>\n", indent, Chaine_Contenu(ctx.recompenses[r]));

		for (long a = 0; a < ctx.nActeurs; a++)
		{
			long v = ctx.counts[r * ctx.nActeurs + a];
			fprintf(f, "%s<td>%ld</td>\n", indent, v);
		}
		Indent_Dec(indent);
		fprintf(f, "%s</tr>\n", indent);
	}
	Indent_Dec(indent);
	fprintf(f, "%s</tbody>\n", indent);

	Indent_Dec(indent);
	fprintf(f, "%s</table>\n", indent);
	return true;
}

bool Cinemania_GenererTableauActeursRA(const TCinemania& c, const char* nomFichierHtml)
{
	long* indicesActeurs = NULL; long nActeurs = 0;
	TChaine* recompenses = NULL; long nRecompenses = 0;

	// scan RA
	for (long iF = 0, nF = TabFestivals_Nombre(c._Festivals); iF < nF; iF++)
	{
		const TFestival& fest = TabFestivals_Element(c._Festivals, iF);
		for (long iFi = 0, nFi = Festival_NombreFilms(fest); iFi < nFi; iFi++)
		{
			const TFilm& film = Festival_Film(fest, iFi);
			for (long iR = 0, nR = Film_NombreRecompenses(film); iR < nR; iR++)
			{
				const TRecompense& r = Film_Recompense(film, iR);
				if (Recompense_Cible(r) != RecompenseCible_Acteur) continue;

				long ia = Recompense_IndiceActeur(r);
				if (ia < 0) continue;

				if (FindOuAjouterIndice(indicesActeurs, nActeurs, ia) < 0) return false;
				if (FindOuAjouterNom(recompenses, nRecompenses, Recompense_Nom(r)) < 0) return false;
			}
		}
	}

	if (nActeurs == 0 || nRecompenses == 0)
	{
		AfficherErreur("Aucune récompense RA trouvée dans les données !");
		return false;
	}

	long* counts = (long*)malloc((size_t)nActeurs * (size_t)nRecompenses * sizeof(long));
	if (counts == NULL) return false;
	for (long i = 0; i < nActeurs * nRecompenses; i++) counts[i] = 0;

	// counts
	for (long iF = 0, nF = TabFestivals_Nombre(c._Festivals); iF < nF; iF++)
	{
		const TFestival& fest = TabFestivals_Element(c._Festivals, iF);
		for (long iFi = 0, nFi = Festival_NombreFilms(fest); iFi < nFi; iFi++)
		{
			const TFilm& film = Festival_Film(fest, iFi);
			for (long iR = 0, nR = Film_NombreRecompenses(film); iR < nR; iR++)
			{
				const TRecompense& r = Film_Recompense(film, iR);
				if (Recompense_Cible(r) != RecompenseCible_Acteur) continue;

				long ia = Recompense_IndiceActeur(r);
				if (ia < 0) continue;

				long col = -1;
				for (long a = 0; a < nActeurs; a++) if (indicesActeurs[a] == ia) { col = a; break; }
				if (col < 0) continue;

				long lig = -1;
				for (long rr = 0; rr < nRecompenses; rr++)
					if (ComparerChaine(Chaine_Contenu(recompenses[rr]), Recompense_Nom(r)) == 0) { lig = rr; break; }
				if (lig < 0) continue;

				counts[lig * nActeurs + col]++;
			}
		}
	}

	TCtxActeurs ctx;
	ctx.cine = &c;
	ctx.indicesActeurs = indicesActeurs;
	ctx.nActeurs = nActeurs;
	ctx.recompenses = recompenses;
	ctx.nRecompenses = nRecompenses;
	ctx.counts = counts;

	const char* css =
		"table{border-collapse:collapse;width:100%;}"
		"th,td{border:1px solid #999;padding:6px;text-align:center;}"
		"th{background:#eee;}"
		"h1{font-family:Arial;}";

	bool ok = Fichier_GenererHtml(nomFichierHtml, "Cinemania - Acteurs", css, GenActeurs, &ctx);

	// cleanup
	for (long i = 0; i < nRecompenses; i++) Chaine_Detruire(recompenses[i]);
	free(recompenses);
	free(indicesActeurs);
	free(counts);

	return ok;
}

//////////////////////////////////////////////////////
// HTML : tableau réalisateur (RF/RR/RA par genre)   //
//////////////////////////////////////////////////////

typedef struct
{
	const TCinemania* cine;
	long indiceRealisateur;
	TChaine* recompenses;
	long nRecompenses;
	long nGenres;
	long* counts; // nRecompenses * nGenres
} TCtxRealisateur;

static bool GenRealisateur(FILE* f, const char* indent, const void* vctx)
{
	const TCtxRealisateur& ctx = *((const TCtxRealisateur*)vctx);
	const TCinemania& c = *ctx.cine;

	const TRealisateur& r = TabRealisateurs_Element(c._Realisateurs, ctx.indiceRealisateur);

	fprintf(f, "%s<h1>Tableau récapitulatif - Réalisateur : %s</h1>\n", indent, Realisateur_Nom(r));
	fprintf(f, "%s<table>\n", indent); Indent_Inc(indent);

	fprintf(f, "%s<thead><tr>\n", indent); Indent_Inc(indent);
	fprintf(f, "%s<th>Récompense \\ Genre</th>\n", indent);
	for (long g = 0; g < ctx.nGenres; g++)
	{
		const TGenre& ge = TabGenres_Element(c._Genres, g);
		fprintf(f, "%s<th>%s</th>\n", indent, Genre_Nom(ge));
	}
	Indent_Dec(indent);
	fprintf(f, "%s</tr></thead>\n", indent);

	fprintf(f, "%s<tbody>\n", indent); Indent_Inc(indent);
	for (long rr = 0; rr < ctx.nRecompenses; rr++)
	{
		fprintf(f, "%s<tr>\n", indent); Indent_Inc(indent);
		fprintf(f, "%s<th>%s</th>\n", indent, Chaine_Contenu(ctx.recompenses[rr]));
		for (long g = 0; g < ctx.nGenres; g++)
		{
			long v = ctx.counts[rr * ctx.nGenres + g];
			fprintf(f, "%s<td>%ld</td>\n", indent, v);
		}
		Indent_Dec(indent);
		fprintf(f, "%s</tr>\n", indent);
	}
	Indent_Dec(indent);
	fprintf(f, "%s</tbody>\n", indent);

	Indent_Dec(indent);
	fprintf(f, "%s</table>\n", indent);
	return true;
}

bool Cinemania_GenererTableauRealisateur(const TCinemania& c, long indiceRealisateur, const char* nomFichierHtml)
{
	long nGenres = TabGenres_Nombre(c._Genres);
	if (nGenres <= 0) { AfficherErreur("Aucun genre trouvé !"); return false; }

	TChaine* recompenses = NULL; long nRecompenses = 0;

	// lister récompenses pour ce réalisateur
	for (long iF = 0, nF = TabFestivals_Nombre(c._Festivals); iF < nF; iF++)
	{
		const TFestival& fest = TabFestivals_Element(c._Festivals, iF);
		for (long iFi = 0, nFi = Festival_NombreFilms(fest); iFi < nFi; iFi++)
		{
			const TFilm& film = Festival_Film(fest, iFi);
			if (Film_IndiceRealisateur(film) != indiceRealisateur) continue;
			for (long iR = 0, nR = Film_NombreRecompenses(film); iR < nR; iR++)
			{
				const TRecompense& r = Film_Recompense(film, iR);
				if (FindOuAjouterNom(recompenses, nRecompenses, Recompense_Nom(r)) < 0) return false;
			}
		}
	}

	if (nRecompenses == 0)
	{
		AfficherErreur("Ce réalisateur n'a aucune récompense (RF/RR/RA) !");
		return false;
	}

	long* counts = (long*)malloc((size_t)nGenres * (size_t)nRecompenses * sizeof(long));
	if (counts == NULL) return false;
	for (long i = 0; i < nGenres * nRecompenses; i++) counts[i] = 0;

	// compter (récompense, genre)
	for (long iF = 0, nF = TabFestivals_Nombre(c._Festivals); iF < nF; iF++)
	{
		const TFestival& fest = TabFestivals_Element(c._Festivals, iF);
		for (long iFi = 0, nFi = Festival_NombreFilms(fest); iFi < nFi; iFi++)
		{
			const TFilm& film = Festival_Film(fest, iFi);
			if (Film_IndiceRealisateur(film) != indiceRealisateur) continue;

			long ig = Film_IndiceGenre(film);
			if (ig < 0 || ig >= nGenres) continue;

			for (long iR = 0, nR = Film_NombreRecompenses(film); iR < nR; iR++)
			{
				const TRecompense& r = Film_Recompense(film, iR);

				long rr = -1;
				for (long k = 0; k < nRecompenses; k++)
					if (ComparerChaine(Chaine_Contenu(recompenses[k]), Recompense_Nom(r)) == 0) { rr = k; break; }
				if (rr < 0) continue;

				counts[rr * nGenres + ig]++;
			}
		}
	}

	TCtxRealisateur ctx;
	ctx.cine = &c;
	ctx.indiceRealisateur = indiceRealisateur;
	ctx.recompenses = recompenses;
	ctx.nRecompenses = nRecompenses;
	ctx.nGenres = nGenres;
	ctx.counts = counts;

	const char* css =
		"table{border-collapse:collapse;width:100%;}"
		"th,td{border:1px solid #999;padding:6px;text-align:center;}"
		"th{background:#eee;}"
		"h1{font-family:Arial;}";

	bool ok = Fichier_GenererHtml(nomFichierHtml, "Cinemania - Réalisateur", css, GenRealisateur, &ctx);

	for (long i = 0; i < nRecompenses; i++) Chaine_Detruire(recompenses[i]);
	free(recompenses);
	free(counts);

	return ok;
}
