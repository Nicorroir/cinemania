#include "BisConsole.h"
#include "TraitementsChaine.h"
#include "Chaine.h"

/// <summary>
/// Retourne le nombre de modalités de comparaison possibles pour toute entité de type TChaine
/// </summary>
/// <returns>Nombre de modalités de comparaison possibles</returns>
char Chaine_NombreComparaisons()
{
	return 2;
}

/// <summary>
/// Indique si la modalité de comparaison spécifiée implique un test d'unicité lors d'ajout ou d'insertion d'entité de type TChaine
/// </summary>
/// <param name="modaliteComparaison">Modalité de comparaison</param>
/// <returns>Vrai si cette modalité de comparaison doit garantir l'unicité, sinon faux</returns>
bool Chaine_ComparaisonPourUnicite(char modaliteComparaison)
{
	return true;
}

/// <summary>
/// Initialise la chaîne de caractères dynamique
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
void Chaine_Initialiser(TChaine& chaine)
{
	chaine.Longueur = 0;
	chaine.Adresse = NULL;
}

/// <summary>
/// Libère les ressources utilisées par la chaîne de caractères dynamique
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
void Chaine_Detruire(TChaine& chaine)
{
	if (chaine.Adresse != NULL)
	{
		free((char*)chaine.Adresse);
		chaine.Adresse = NULL;
	}
	chaine.Longueur = 0;
}

/// <summary>
/// Tente de dupliquer les informations de l'entité source dans l'entité cible
/// </summary>
/// <param name="cible">Entité cible de la duplication</param>
/// <param name="source">Entité source de la duplication</param>
/// <returns>Vrai si toutes les caractéristiques de l'entité source ont pu être copiées dans l'entité cible, sinon faux</returns>
bool Chaine_Cloner(TChaine& cible, const TChaine& source)
{
	return Chaine_Definir(cible, source.Adresse);
}

/// <summary>
/// Indique si l'entité spécifiée, de type TChaine, est valide (ou non)
/// </summary>
/// <param name="entite">Entité à valider</param>
/// <returns>Vrai si les données de cette entité sont valides, sinon faux</returns>
bool Chaine_EstValide(const TChaine& entite)
{
	return (Chaine_Longueur(entite) >= 1);
}

/// <summary>
/// Fonction "passerelle" assurant le mécanisme de callback à travers les fonctions qsort_c, bsearch_c, lfind_c
/// </summary>
/// <param name="adresseEntite1">Adresse d'une entité à comparer</param>
/// <param name="adresseEntite2">Adresse d'une autre entité à comparer</param>
/// <param name="contexte">Contexte d'appel "callback"</param>
/// <returns>-1 si la première entité est "plus petite" que l'autre entité, 1 si la première entité est "plus grande" que l'autre entité, 0 en cas d'égalité</returns>
int Chaine_Comparer(const void* adresseEntite1, const void* adresseEntite2, const void* contexte)
{
	return Chaine_Comparer(*((const TChaine*)adresseEntite1), *((const TChaine*)adresseEntite2), *((char*)contexte));
}

/// <summary>
/// Compare les deux entités spécifiées qui sont de type TChaine
/// </summary>
/// <param name="entite1">Entité à comparer</param>
/// <param name="entite2">Autre entité à comparer</param>
/// <param name="modaliteComparaison">Modalité de comparaison à utiliser</param>
/// <returns>-1 si la première entité est "plus petite" que l'autre entité, 1 si la première entité est "plus grande" que l'autre entité, 0 en cas d'égalité</returns>
int Chaine_Comparer(const TChaine& entite1, const TChaine& entite2, char modaliteComparaison)
{
	return Chaine_Comparer(entite1, entite2, (modaliteComparaison != 0));
}

/// <summary>
/// Compare la première entité à la deuxième entité
/// </summary>
/// <param name="entite1">Première entité à comparer</param>
/// <param name="entite2">Deuxième entité à comparer</param>
/// <param name="comparaisonStricte">Indique si la comparaison des chaînes doit se faire en respectant à la fois la casse et les accents</param>
/// <returns>-1 si la première entité est plus "petite" que la deuxième entité, 1 si la première entité est plus "grande" que la deuxième entité, 0 en cas d'égalité de ces deux entités</returns>
int Chaine_Comparer(const TChaine& entite1, const TChaine& entite2, bool comparaisonStricte)
{
	return ((comparaisonStricte) ? strcmp : ComparerChaine)(Chaine_Contenu(entite1), Chaine_Contenu(entite2));
}

/// <summary>
/// Tente de (re)définir le contenu de la chaîne de caractères dynamique
/// <para>Attention, les espaces "superflus" de début et de fin de chaîne sont ignorés</para>
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <param name="contenu">Chaîne source de la copie "dynamique" de contenu</param>
/// <param name="longueurMinimale">Précise la longueur minimale attendue avant la copie de la chaîne passée en paramètre</param>
/// <param name="longueurMaximale">Précise la longueur maximale autorisée avant la copie de la chaîne passée en paramètre</param>
/// <returns>Vrai si la (re)définition a réussi, sinon faux</returns>
bool Chaine_Definir(TChaine& chaine, const char* contenu, size_t longueurMinimale, size_t longueurMaximale)
{
	return Chaine_Definir(chaine, contenu, true, true, longueurMinimale, longueurMaximale);
}

/// <summary>
/// Tente de (re)définir le contenu de la chaîne de caractères dynamique
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <param name="contenu">Chaîne source de la copie "dynamique" de contenu</param>
/// <param name="trimStart">Indique si la copie doit faire l'impasse sur les espaces de début de chaîne</param>
/// <param name="trimEnd">Indique si la copie doit faire l'impasse sur les espaces de fin de chaîne</param>
/// <param name="longueurMinimale">Précise la longueur minimale attendue avant la copie de la chaîne passée en paramètre</param>
/// <param name="longueurMaximale">Précise la longueur maximale autorisée avant la copie de la chaîne passée en paramètre</param>
/// <returns>Vrai si la (re)définition a réussi, sinon faux</returns>
bool Chaine_Definir(TChaine& chaine, const char* contenu, bool trimStart, bool trimEnd, size_t longueurMinimale, size_t longueurMaximale)
{
	if (contenu == NULL)
	{
		if (longueurMinimale >= 1) return false;
		Chaine_Detruire(chaine);
		return true;
	}
	if (trimStart)
	{
		while (*contenu == ' ') contenu++;
	}
	size_t longueur = strlen(contenu);
	if (trimEnd)
	{
		const char* finContenu = contenu + longueur;
		while (finContenu > contenu)
		{
			if (finContenu[-1] != ' ') break;
			finContenu--;
		}
		longueur = finContenu - contenu;
	}
	if ((longueur < longueurMinimale) || (longueur > longueurMaximale)) return false;
	size_t taille = (longueur + 1) * sizeof(char);
	void* nouvelleAdresse = (chaine.Adresse == NULL) ? malloc(taille) : realloc((char*)chaine.Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	chaine.Adresse = (char*)nouvelleAdresse;
	chaine.Longueur = longueur;
	if (longueur > 0)
	{
		strncpy((char*)chaine.Adresse, contenu, (long)longueur);
	}
	*((char*)chaine.Adresse + longueur) = 0;
	return true;
}

/// <summary>
/// Tente de redéfinir le contenu de la chaîne de caractères dynamique par concaténation d'un nouveau contenu additionnel
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <param name="contenuAdditionnel">Chaîne source de la concaténation "dynamique" en fin de contenu actuel</param>
/// <returns>Vrai si la concaténation a réussi, sinon faux</returns>
bool Chaine_Concatener(TChaine& chaine, const char* contenuAdditionnel)
{
	if ((contenuAdditionnel == NULL) || (*contenuAdditionnel == 0)) return true;
	if ((chaine.Adresse == NULL) || (*(chaine.Adresse) == 0)) return Chaine_Definir(chaine, contenuAdditionnel);
	size_t longueurAdditionnelle = strlen(contenuAdditionnel);
	size_t taille = (chaine.Longueur + longueurAdditionnelle + 1) * sizeof(char);
	void* nouvelleAdresse = realloc((char*)chaine.Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	chaine.Adresse = (char*)nouvelleAdresse;
	strcpy((char*)(chaine.Adresse + chaine.Longueur), contenuAdditionnel);
	chaine.Longueur += longueurAdditionnelle;
	return true;
}

/// <summary>
/// Coeur de la fonction de Chaine_DefinirF, mais également utilisé par Chaine_ConcatenerF
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <param name="format">Chaîne de format pour la copie "dynamique" de contenu avec parties variables</param>
/// <param name="args1">Valeurs des éventuelles parties variables</param>
/// <param name="args2">Valeurs des éventuelles parties variables</param>
/// <returns>Vrai si la (re)définition a réussi, sinon faux</returns>
bool Chaine_DefinirFVL(TChaine& chaine, const char* format, va_list args1, va_list args2)
{
	size_t longueur = vsnprintf(NULL, 0, format, args1);
	size_t taille = (longueur + 1) * sizeof(char);
	void* nouvelleAdresse = (chaine.Adresse == NULL) ? malloc(taille) : realloc((char*)chaine.Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	chaine.Adresse = (char*)nouvelleAdresse;
	chaine.Longueur = longueur;
	vsprintf((char*)chaine.Adresse, format, args2);
	return true;
}

__pragma(warning(push))
__pragma(warning(disable:4793))
/// <summary>
/// Tente de (re)définir le contenu de la chaîne de caractères dynamique, en utilisant un format et d'éventuelles parties variables
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <param name="format">Chaîne de format pour la copie "dynamique" de contenu avec parties variables</param>
/// <param name="">Valeurs des éventuelles parties variables</param>
/// <returns>Vrai si la (re)définition a réussi, sinon faux</returns>
bool Chaine_DefinirF(TChaine& chaine, const char* format, ...)
{
	va_list args1;
	va_list args2;
	va_start(args1, format);
	va_start(args2, format);
	bool resultat = Chaine_DefinirFVL(chaine, format, args1, args2);
	va_end(args2);
	va_end(args1);
	return resultat;
}

/// <summary>
/// Tente de redéfinir le contenu de la chaîne de caractères dynamique par concaténation d'un nouveau contenu additionnel, en utilisant un format et d'éventuelles parties variables
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <param name="formatAdditionnel">Chaîne de format pour la concaténation "dynamique" de contenu avec parties variables</param>
/// <param name="">Valeurs des éventuelles parties variables</param>
/// <returns>Vrai si la concaténation a réussi, sinon faux</returns>
bool Chaine_ConcatenerF(TChaine& chaine, const char* formatAdditionnel, ...)
{
	if ((formatAdditionnel == NULL) || (*formatAdditionnel == 0)) return true;
	bool resultat;
	va_list args1;
	va_list args2;
	va_start(args1, formatAdditionnel);
	va_start(args2, formatAdditionnel);
	if ((chaine.Adresse == NULL) || (*(chaine.Adresse) == 0))
	{
		resultat = Chaine_DefinirFVL(chaine, formatAdditionnel, args1, args2);
	}
	else
	{
		size_t longueurAdditionnelle = vsnprintf(NULL, 0, formatAdditionnel, args1);
		size_t taille = (chaine.Longueur + longueurAdditionnelle + 1) * sizeof(char);
		void* nouvelleAdresse = realloc((char*)chaine.Adresse, taille);
		if (nouvelleAdresse == NULL)
		{
			resultat = false;
		}
		else
		{
			chaine.Adresse = (char*)nouvelleAdresse;
			vsprintf((char*)(chaine.Adresse + chaine.Longueur), formatAdditionnel, args2);
			chaine.Longueur += longueurAdditionnelle;
			resultat = true;
		}
	}
	va_end(args2);
	va_end(args1);
	return resultat;
}
__pragma(warning(pop))

/// <summary>
/// Retourne la longueur de la chaîne de caractères
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <returns>Longueur de la chaîne de caractères, ou 0 si elle n'est pas allouée</returns>
size_t Chaine_Longueur(const TChaine& chaine)
{
	return chaine.Longueur;
}

/// <summary>
/// Retourne l'adresse du premier caractère de la chaîne, ou d'une chaîne constante vide si elle n'est pas allouée
/// </summary>
/// <param name="chaine">Chaîne de caractères dynamique</param>
/// <returns>Adresse du premier caractère de la chaîne, ou d'une chaîne constante vide si elle n'est pas allouée</returns>
const char* Chaine_Contenu(const TChaine& chaine)
{
	return (chaine.Adresse != NULL) ? chaine.Adresse : "";
}
