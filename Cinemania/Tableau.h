#ifndef TABLEAU_H
#define TABLEAU_H

/*
Les fonctions nécessaires à la gestion de toute entité sont :
	char Entite_NombreComparaisons();
	bool Entite_ComparaisonPourUnicite(char modaliteComparaison);
	void Entite_Initialiser(TEntite& entite);
	void Entite_Detruire(TEntite& entite);
	bool Entite_Cloner(TEntite& cible, const TEntite& source);
	bool Entite_EstValide(const TEntite& entite);
	int Entite_Comparer(const void* adresse1, const void* adresse2, const void* contexte);
	int Entite_Comparer(const TEntite& entite1, const TEntite& entite2, char modaliteComparaison);
*/

/// <summary>
/// Permet de déclarer un tableau d'entités :
/// <para>* la structure gérant les données du tableau porte le nom spécifié en premier paramètre, mais précédé de la lettre T</para>
/// <para>* les fonctions de gestion du tableau porte le nom spécifié en premier paramètre, suivi de _ et du nom de l'action à réaliser</para>
/// <para>* la structure gérant les données de toute entité doit porter le nom spécifié en second paramètre, mais précédé de la lettre T</para>
/// <para>* les fonctions nécessaires à la gestion de toute entité doivent porter le nom spécifié en second paramètre, suivi de _ et du nom de l'action à réaliser :</para>
/// </summary>
#define DECLARATION_TABLEAU_ENTITES(TabEntites, Entite) \
typedef struct \
{ \
	long _Nombre; \
	T##Entite* _Elements; \
	char _ModaliteTri; \
	T##Entite _Defaut; \
} T##TabEntites; \
 \
void TabEntites##_Initialiser(T##TabEntites& tableau); \
 \
void TabEntites##_Detruire(T##TabEntites& tableau); \
 \
void TabEntites##_Vider(T##TabEntites& tableau); \
 \
bool TabEntites##_Cloner(T##TabEntites& cible, const T##TabEntites& source); \
 \
bool TabEntites##_Ajouter(T##TabEntites& tableau, const T##Entite& entiteSource); \
 \
bool TabEntites##_Inserer(T##TabEntites& tableau, const T##Entite& entiteSource, long indiceInsertion); \
 \
bool TabEntites##_Supprimer(T##TabEntites& tableau, long indiceElement); \
 \
bool TabEntites##_Trier(T##TabEntites& tableau, char modaliteComparaison); \
 \
long TabEntites##_Rechercher(const T##TabEntites& tableau, const T##Entite& entiteSource, char modaliteComparaison, long indiceDebut = 0); \
 \
long TabEntites##_Nombre(const T##TabEntites& tableau); \
 \
const T##Entite& TabEntites##_Element(const T##TabEntites& tableau, long indiceElement);

/// <summary>
/// Permet d'implémenter les fonctions de gestion d'un tableau d'entités :
/// <para>* la structure gérant les données du tableau porte le nom spécifié en premier paramètre, mais précédé de la lettre T</para>
/// <para>* les fonctions de gestion du tableau porte le nom spécifié en premier paramètre, suivi de _ et du nom de l'action à réaliser</para>
/// <para>* la structure gérant les données de toute entité doit porter le nom spécifié en second paramètre, mais précédé de la lettre T</para>
/// <para>* les fonctions nécessaires à la gestion de toute entité doivent porter le nom spécifié en second paramètre, suivi de _ et du nom de l'action à réaliser :</para>
/// </summary>
#define IMPLEMENTATION_TABLEAU_ENTITES(TabEntites, Entite) \
void TabEntites##_Initialiser(T##TabEntites& tableau) \
{ \
	tableau._Nombre = 0; \
	tableau._Elements = NULL; \
	tableau._ModaliteTri = -1; \
	Entite##_Initialiser(tableau._Defaut); \
} \
 \
void TabEntites##_Detruire(T##TabEntites& tableau) \
{ \
	TabEntites##_Vider(tableau); \
	Entite##_Detruire(tableau._Defaut); \
} \
 \
void TabEntites##_Vider(T##TabEntites& tableau) \
{ \
	if (tableau._Elements != NULL) \
	{ \
		for (size_t indice = 0; indice < tableau._Nombre; indice++) \
		{ \
			Entite##_Detruire(tableau._Elements[indice]); \
		} \
		free(tableau._Elements); \
		tableau._Elements = NULL; \
	} \
	tableau._Nombre = 0; \
	tableau._ModaliteTri = -1; \
} \
 \
bool TabEntites##_Cloner(T##TabEntites& cible, const T##TabEntites& source) \
{ \
	if (&cible == &source) return false; \
	TabEntites##_Vider(cible); \
	for (size_t indice = 0; indice < source._Nombre; indice++) \
	{ \
		if (!TabEntites##_Ajouter(cible, source._Elements[indice])) return false; \
	} \
	cible._ModaliteTri = source._ModaliteTri; \
	return true; \
} \
 \
bool TabEntites##_Ajouter(T##TabEntites& tableau, const T##Entite& entiteSource) \
{ \
	return TabEntites##_Inserer(tableau, entiteSource, tableau._Nombre); \
} \
 \
bool TabEntites##_Inserer(T##TabEntites& tableau, const T##Entite& entiteSource, long indiceInsertion) \
{ \
	if ((indiceInsertion < 0) || (indiceInsertion > tableau._Nombre)) return false; \
	if (!Entite##_EstValide(entiteSource)) return false; \
	for (char modaliteComparaison = 0, nombreComparaisons = Entite##_NombreComparaisons(); modaliteComparaison < nombreComparaisons; modaliteComparaison++) \
	{ \
		if (Entite##_ComparaisonPourUnicite(modaliteComparaison)) \
		{ \
			if (TabEntites##_Rechercher(tableau, entiteSource, modaliteComparaison) >= 0) return false; \
		} \
	} \
	size_t taille = (tableau._Nombre + 1) * sizeof(T##Entite); \
	void* nouvelleAdresse = (tableau._Elements == NULL) ? malloc(taille) : realloc(tableau._Elements, taille); \
	if (nouvelleAdresse == NULL) return false; \
	tableau._Elements = (T##Entite*)nouvelleAdresse; \
	if (indiceInsertion < tableau._Nombre) \
	{ \
		memmove(tableau._Elements + (indiceInsertion + 1), tableau._Elements + indiceInsertion, (tableau._Nombre - indiceInsertion) * sizeof(T##Entite)); \
	} \
	Entite##_Initialiser(tableau._Elements[indiceInsertion]); \
	if (!Entite##_Cloner(tableau._Elements[indiceInsertion], entiteSource)) \
	{ \
		Entite##_Detruire(tableau._Elements[indiceInsertion]); \
		if (indiceInsertion < tableau._Nombre) \
		{ \
			memmove(tableau._Elements + indiceInsertion, tableau._Elements + (indiceInsertion + 1), (tableau._Nombre - indiceInsertion) * sizeof(T##Entite)); \
		} \
	} \
	tableau._Nombre++; \
	tableau._ModaliteTri = -1; \
	return true; \
} \
 \
bool TabEntites##_Supprimer(T##TabEntites& tableau, long indiceElement) \
{ \
	if ((indiceElement < 0) || (indiceElement >= tableau._Nombre)) return false; \
	Entite##_Detruire(tableau._Elements[indiceElement]); \
	tableau._Nombre--; \
	if (indiceElement < tableau._Nombre) \
	{ \
		memmove(tableau._Elements + indiceElement, tableau._Elements + indiceElement + 1, (tableau._Nombre - indiceElement) * sizeof(T##Entite)); \
	} \
	return true; \
} \
 \
bool TabEntites##_Trier(T##TabEntites& tableau, char modaliteComparaison) \
{ \
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Entite##_NombreComparaisons())) return false; \
	if (tableau._Nombre >= 2) \
	{ \
		qsort_c(tableau._Elements, tableau._Nombre, sizeof(T##Entite), Entite##_Comparer, &modaliteComparaison); \
	} \
	tableau._ModaliteTri = modaliteComparaison; \
	return true; \
} \
 \
long TabEntites##_Rechercher(const T##TabEntites& tableau, const T##Entite& entiteSource, char modaliteComparaison, long indiceDebut) \
{ \
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Entite##_NombreComparaisons())) return -1; \
	if ((indiceDebut < 0) || (indiceDebut >= tableau._Nombre)) return -1; \
	const T##Entite* premierElementAPartirDeIndiceDebut = tableau._Elements + indiceDebut; \
	size_t nombreElementsAPartirDeIndiceDebut = tableau._Nombre - indiceDebut; \
	const void* resultat = ((tableau._ModaliteTri == modaliteComparaison) ? bsearch_c : lfind_c)(&entiteSource, premierElementAPartirDeIndiceDebut, nombreElementsAPartirDeIndiceDebut,  sizeof(T##Entite), Entite##_Comparer, &modaliteComparaison); \
	if (resultat == NULL) return -1; \
	long indice = (long)((const T##Entite*)resultat - tableau._Elements); \
	while (indice > indiceDebut) \
	{ \
		if (Entite##_Comparer(&entiteSource, tableau._Elements + (indice - 1), &modaliteComparaison) != 0) break; \
		indice--; \
	} \
	return indice; \
} \
 \
long TabEntites##_Nombre(const T##TabEntites& tableau) \
{ \
	return tableau._Nombre; \
} \
 \
const T##Entite& TabEntites##_Element(const T##TabEntites& tableau, long indiceElement) \
{ \
	return ((indiceElement >= 0) && (indiceElement < tableau._Nombre)) ? tableau._Elements[indiceElement] : tableau._Defaut; \
}

// Recherche dichotomique
const void* bsearch_c(const void* key, const void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);

// Recherche séquentielle
const void* lfind_c(const void* key, const void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);

// Tri "rapide"
void qsort_c(void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);

#endif//TABLEAU_H
