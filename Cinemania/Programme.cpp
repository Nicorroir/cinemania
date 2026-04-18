#include "BisConsole.h"
#include "ConsolePlus.h"
#include "TraitementsChaine.h"
#include "Fichier.h"
#include "Cinemania.h"

#define NOM_FICHIER_SOURCE  "Donnees/donnees.txt"
#define NOM_RAPPORT_ACTEURS "Donnees/recompenses_acteurs.html"
#define NOM_RAPPORT_REAL    "Donnees/recompenses_realisateur_%s.html"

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

void main()
{
	TCinemania cine;
	Cinemania_Initialiser(cine);

	printf("Chargement des données : %s\n", NOM_FICHIER_SOURCE);

	if (!Cinemania_Charger(cine, NOM_FICHIER_SOURCE))
	{
		AfficherErreur("Echec de chargement du fichier donnees.txt !");
		Cinemania_Detruire(cine);
		AttendreTouche(TOUCHE_ESCAPE, "fermer l'application");
		return;
	}

	printf("\nDonnées chargées !\n");
	printf("Festivals   : %ld\n", TabFestivals_Nombre(cine._Festivals));
	printf("Genres      : %ld\n", TabGenres_Nombre(cine._Genres));
	printf("Realisateurs: %ld\n", TabRealisateurs_Nombre(cine._Realisateurs));
	printf("Acteurs     : %ld\n", TabActeurs_Nombre(cine._Acteurs));

	while (true)
	{
		printf("\n===== CINEMANIA =====\n");
		printf("1) Générer tableau Récompenses Acteurs (RA)\n");
		printf("2) Générer tableau Récompenses d'un Réalisateur (RF/RR/RA par genre)\n");
		printf("0) Quitter\n");

		long choix = EncoderEntier_Long();
		if (choix == 0) break;

		if (choix == 1)
		{
			if (Cinemania_GenererTableauActeursRA(cine, NOM_RAPPORT_ACTEURS))
			{
				printf("Rapport généré: %s\n", NOM_RAPPORT_ACTEURS);
				Fichier_OuvrirDocument(NOM_RAPPORT_ACTEURS);
			}
			else
			{
				AfficherErreur("Impossible de générer le rapport acteurs !");
			}
		}
		else if (choix == 2)
		{
			long* indices = NULL; long n = 0;
			if (!Cinemania_RealisateursAvecRecompenses(cine, indices, n))
			{
				AfficherErreur("Erreur mémoire lors de la construction de la liste des réalisateurs !");
				continue;
			}
			if (n == 0)
			{
				AfficherErreur("Aucun réalisateur n'a de récompense dans les données !");
				continue;
			}

			printf("\nChoisis un réalisateur :\n");
			for (long i = 0; i < n; i++)
			{
				const TRealisateur& r = TabRealisateurs_Element(cine._Realisateurs, indices[i]);
				printf("%4ld) %s\n", i + 1, Realisateur_Nom(r));
			}

			long sel = -1;
			while (true)
			{
				sel = EncoderEntier_Long() - 1;
				if (sel < 0 || sel >= n)
				{
					char msg[128];
					sprintf(msg, "Tu dois encoder une valeur entre 1 et %ld !", n);
					AfficherErreur(msg);
				}
				else break;
			}

			long iRea = indices[sel];
			free(indices);

			const TRealisateur& r = TabRealisateurs_Element(cine._Realisateurs, iRea);

			char nomRea[512];
			strcpy_s(nomRea, sizeof(nomRea), Realisateur_Nom(r));
			NettoyerNomFichier(nomRea);

			char nomRapport[1024];
			sprintf_s(nomRapport, sizeof(nomRapport), NOM_RAPPORT_REAL, nomRea);

			if (Cinemania_GenererTableauRealisateur(cine, iRea, nomRapport))
			{
				printf("Rapport généré: %s\n", nomRapport);
				Fichier_OuvrirDocument(nomRapport);
			}
			else
			{
				AfficherErreur("Impossible de générer le rapport réalisateur !");
			}
		}
		else
		{
			AfficherErreur("Choix invalide !");
		}
	}

	Cinemania_Detruire(cine);
}
