#ifndef FICHIER_H
#define FICHIER_H

/// <summary>
/// Type de fonction de "callback" pour la fonction Fichier_Lire
/// </summary>
/// <param name="nombreChamps">Nombre de champs de la ligne lue</param>
/// <param name="champs">Champs de la ligne lue</param>
/// <param name="contexte">Contexte de "callback"</param>
typedef bool(*TTraitementChamps)(size_t nombreChamps, char** champs, const void* contexte);

/// <summary>
/// Permet de lire un fichier texte/csv afin de pouvoir en traiter chaque ligne, à travers une fonction "callback" de traitement des champs de chaque ligne lue
/// </summary>
/// <param name="nomFichier">Nom du fichier à lire</param>
/// <param name="fctnTraitement">Fonction de "calback" pour traiter les champs de chaque ligne lue</param>
/// <param name="contexte">Contexte transmis à la fonction de "callback"</param>
/// <param name="separateur">Caractère séparateur (par défaut le caractère de tabulation)</param>
/// <returns>Vrai si la lecture et le traitement du fichier a pu se faire, sinon faux</returns>
bool Fichier_Lire(const char* nomFichier, TTraitementChamps fctnTraitement, const void* contexte = 0, char separateur = '\t');

/// <summary>
/// Type de fonction de "callback" pour la fonction Fichier_GenererHtml
/// </summary>
/// <param name="fichier">FILE* à utiliser avec fprintf pour réaliser de l'écriture dans le fichier HTML ouvert</param>
/// <param name="indent">Chaîne permettant d'obtenir la quantité utile de caractères de tabulation permettant l'indentation du code HTML</param>
/// <param name="contexte">Contexte de "callback"</param>
typedef bool(*TGenerationCorpsHtml)(FILE* fichier, const char* indent, const void* contexte);

/// <summary>
/// Permet de générer un fichier texte/html
/// </summary>
/// <param name="nomFichier">Nom du fichier à générer</param>
/// <param name="titre">Titre de fenêtre et de page</param>
/// <param name="codeCss">Code CSS additionnel</param>
/// <param name="fctnGeneration">Fonction de "callback" pour générer le contenu de la balise "main" au sein de la balise "body"</param>
/// <param name="contexte">Contexte transmis à la fonction de "callback"</param>
/// <returns>Vrai si la génération du document HTML a pu se faire complètement, sinon faux</returns>
bool Fichier_GenererHtml(const char* nomFichier, const char* titre, const char* codeCss, TGenerationCorpsHtml fctnGeneration, const void* contexte);

/// <summary>
/// Permet d'augmenter le niveau d'indentation
/// </summary>
/// <param name="indent">Chaîne permettant d'obtenir la quantité utile de caractères de tabulation permettant l'indentation du code HTML</param>
void Indent_Inc(const char*& indent);

/// <summary>
/// Permet de diminuer le niveau d'indentation
/// </summary>
/// <param name="indent">Chaîne permettant d'obtenir la quantité utile de caractères de tabulation permettant l'indentation du code HTML</param>
void Indent_Dec(const char*& indent);

/// <summary>
/// Tente d'ouvrir le document spécifié
/// <para>Ne fonctionne que sous Windows</para>
/// </summary>
/// <param name="nomFichier">Nom du fichier à ouvrir comme document</param>
/// <returns>Vrai si la tentative d'ouverture a pu être réalisée, sinon faux</returns>
bool Fichier_OuvrirDocument(const char* nomFichier);

#endif//FICHIER_H