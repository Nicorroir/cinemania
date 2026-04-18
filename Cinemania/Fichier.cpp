#include "BisConsole.h"
#include <time.h>
#include <Windows.h>
#include "Chaine.h"
#include "Fichier.h"

/// <summary>
/// Permet de lire un fichier texte/csv afin de pouvoir en traiter chaque ligne, à travers une fonction "callback" de traitement des champs de chaque ligne lue
/// </summary>
/// <param name="nomFichier">Nom du fichier à lire</param>
/// <param name="fctnTraitement">Fonction de "calback" pour traiter les champs de chaque ligne lue</param>
/// <param name="contexte">Contexte transmis à la fonction de "callback"</param>
/// <param name="separateur">Caractère séparateur (par défaut le caractère de tabulation)</param>
/// <returns>Vrai si la lecture et le traitement du fichier a pu se faire, sinon faux</returns>
bool Fichier_Lire(const char* nomFichier, TTraitementChamps fctnTraitement, const void* contexte, char separateur)
{
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	if (separateur == 0) return false;
	FILE* fichier;
	fichier = fopen(nomFichier, "rt");
	if (fichier == NULL) return false;
	size_t tailleLigne = 0;
	size_t longueurLigne = 0;
	char* ligne = (char*)malloc(sizeof(char));
	if (ligne == NULL)
	{
		fclose(fichier);
		return false;
	}
	size_t tailleChamps = 0;
	char** champs = NULL;
	bool reussite = true;
	const size_t tailleBuffer = 20;
	char buffer[tailleBuffer + 1];
	while (true)
	{
		if (fgets(buffer, tailleBuffer, fichier) == NULL)
		{
			reussite = feof(fichier);
			break;
		}
		bool finDeLigne = false;
		size_t longueurBuffer = strlen(buffer);
		if ((longueurBuffer >= 1) && (buffer[longueurBuffer - 1] == '\n'))
		{
			buffer[--longueurBuffer] = 0;
			finDeLigne = true;
		}
		else if (feof(fichier))
		{
			finDeLigne = true;
		}
		size_t nouvelleLongueurLigne = longueurLigne + longueurBuffer;
		if (nouvelleLongueurLigne > tailleLigne)
		{
			void* nouvelleAdresse = realloc(ligne, (nouvelleLongueurLigne + 1) * sizeof(char));
			if (nouvelleAdresse == NULL)
			{
				reussite = false;
				break;
			}
			ligne = (char*)nouvelleAdresse;
			tailleLigne = nouvelleLongueurLigne;
		}
		strcpy(ligne + longueurLigne, buffer);
		longueurLigne = nouvelleLongueurLigne;
		if (finDeLigne)
		{
			bool dernierChamp = false;
			char* debutChamp = ligne;
			size_t nombreChamps = 0;
			for (char* car = ligne; true; car++)
			{
				if ((*car == separateur) || (dernierChamp = (*car == 0)))
				{
					*car = 0;
					size_t nouveauNombreChamps = nombreChamps + 1;
					if (nouveauNombreChamps > tailleChamps)
					{
						void* nouvelleAdresse = (champs == NULL) ? malloc(nouveauNombreChamps * sizeof(char*)) : realloc(champs, nouveauNombreChamps * sizeof(char*));
						if (nouvelleAdresse == NULL)
						{
							reussite = false;
							break;
						}
						champs = (char**)nouvelleAdresse;
						tailleChamps = nouveauNombreChamps;
					}
					champs[nombreChamps] = debutChamp;
					nombreChamps++;
					if (dernierChamp) break;
					debutChamp = car + 1;
				}
			}
			if (fctnTraitement != NULL)
			{
				if (!fctnTraitement(nombreChamps, champs, contexte)) break;
			}
			longueurLigne = 0;
		}
	}
	fclose(fichier);
	if (champs != NULL) free(champs);
	free(ligne);
	return reussite;
}

#define DECLARE_INDENT char indentations[] = "\1\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t"; \
                       const char* indent = indentations + strlen(indentations);
#define INC_INDENT if (indent[-1] == '\t') indent--;
#define DEC_INDENT if (*indent != 0) indent++

#define CODE_CSS_BASE "html, body { width:100%; height:100%; margin:0px; padding:0px; } body>* { margin:0px; padding:0px; } body { display:table; } body>* { display:table-row; } body>*:nth-child(2) { height:100%; } body>header { background-color:rgba(0,0,0,0.25); } body>footer { background-color:rgba(0,0,0,0.25); } body>header>* { text-align:center; } body>footer>* { text-align:center; }"

/// <summary>
/// Permet de générer un fichier texte/html
/// </summary>
/// <param name="nomFichier">Nom du fichier à générer</param>
/// <param name="titre">Titre de fenêtre et de page</param>
/// <param name="codeCss">Code CSS additionnel</param>
/// <param name="fctnGeneration">Fonction de "callback" pour générer le contenu de la balise "main" au sein de la balise "body"</param>
/// <param name="contexte">Contexte transmis à la fonction de "callback"</param>
/// <returns>Vrai si la génération du document HTML a pu se faire complètement, sinon faux</returns>
bool Fichier_GenererHtml(const char* nomFichier, const char* titre, const char* codeCss, TGenerationCorpsHtml fctnGeneration, const void* contexte)
{
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	FILE* fichier = fopen(nomFichier, "w+t");
	if (fichier == NULL) return false;
	
	DECLARE_INDENT;

	fprintf(fichier, "<!doctype html>\n\n");
	fprintf(fichier, "%s<html lang=\"fr\">\n\n", indent);

	INC_INDENT;
	fprintf(fichier, "%s<head>\n", indent);
	INC_INDENT;
	fprintf(fichier, "%s<meta charset=\"windows-1252\">\n", indent);
	fprintf(fichier, "%s<meta http-equiv=\"content-type\" content=\"text/html;charset=windows-1252\">\n", indent);
	if (titre != NULL)
	{
		fprintf(fichier, "%s<title>%s</title>\n", indent, titre);
	}
	fprintf(fichier, "%s<style>\n%s%s\n", indent, indent, CODE_CSS_BASE);
	if (codeCss != NULL)
	{
		fprintf(fichier, "%s%s\n", indent, codeCss);
	}
	fprintf(fichier, "%s</style>\n", indent);
	DEC_INDENT;

	fprintf(fichier, "%s</head>\n\n", indent);
	DEC_INDENT;

	INC_INDENT;
	fprintf(fichier, "%s<body>\n", indent);

	INC_INDENT;
	fprintf(fichier, "%s<header>\n", indent);
	if (titre != NULL)
	{
		INC_INDENT;
		fprintf(fichier, "%s<h1>%s</h1>\n", indent, titre);
		DEC_INDENT;
	}
	fprintf(fichier, "%s</header>\n", indent);
	DEC_INDENT;

	INC_INDENT;
	fprintf(fichier, "%s<main>\n", indent);
	if (fctnGeneration != NULL)
	{
		INC_INDENT;
		if (!fctnGeneration(fichier, indent, contexte))
		{
			fclose(fichier);
			return false;
		}
		DEC_INDENT;
	}
	fprintf(fichier, "%s</main>\n", indent);
	DEC_INDENT;

	INC_INDENT;
	fprintf(fichier, "%s<footer>\n", indent);
	INC_INDENT;
	__time64_t maintenant;
	_time64(&maintenant);
	__pragma(warning(push))
		__pragma(warning(disable:4996))
		tm* dt = _localtime64(&maintenant);
	__pragma(warning(pop))
		fprintf(fichier, "%s<p>Document généré le %d/%02d/%d à %d:%02d:%02d</p>\n", indent, dt->tm_mday, 1 + dt->tm_mon, 1900 + dt->tm_year, dt->tm_hour, dt->tm_min, dt->tm_sec);
	DEC_INDENT;
	fprintf(fichier, "%s</footer>\n", indent);
	DEC_INDENT;

	fprintf(fichier, "%s</body>\n\n", indent);
	DEC_INDENT;

	fprintf(fichier, "%s</html>\n", indent);

	fclose(fichier);
	return true;
}

/// <summary>
/// Permet d'augmenter le niveau d'indentation
/// </summary>
/// <param name="indent">Chaîne permettant d'obtenir la quantité utile de caractères de tabulation permettant l'indentation du code HTML</param>
void Indent_Inc(const char*& indent)
{
	INC_INDENT;
}

/// <summary>
/// Permet de diminuer le niveau d'indentation
/// </summary>
/// <param name="indent">Chaîne permettant d'obtenir la quantité utile de caractères de tabulation permettant l'indentation du code HTML</param>
void Indent_Dec(const char*& indent)
{
	DEC_INDENT;
}

/// <summary>
/// Tente d'ouvrir le document spécifié
/// <para>Ne fonctionne que sous Windows</para>
/// </summary>
/// <param name="nomFichier">Nom du fichier à ouvrir comme document</param>
/// <returns>Vrai si la tentative d'ouverture a pu être réalisée, sinon faux</returns>
bool Fichier_OuvrirDocument(const char* nomFichier)
{
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	TChaine commande;
	Chaine_Initialiser(commande);
	bool reussite = false;
	if (Chaine_DefinirF(commande, "explorer.exe %s", nomFichier))
	{
		for (char* c = (char*)Chaine_Contenu(commande); *c != 0; c++)
		{
			if (*c == '/') *c = '\\';
		}
		__pragma(warning(push))
			__pragma(warning(disable:28159))
			WinExec(Chaine_Contenu(commande), SW_NORMAL);
		__pragma(warning(pop))
			reussite = true;
	}
	Chaine_Detruire(commande);
	return reussite;
}
