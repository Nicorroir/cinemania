#ifndef TRAITEMENTSCHAINE_H
#define TRAITEMENTSCHAINE_H

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type char
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, char& valeur, const char*& messageErreur, char valeurParDefaut = 0);

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type short
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, short& valeur, const char*& messageErreur, short valeurParDefaut = 0);

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type long
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, long& valeur, const char*& messageErreur, long valeurParDefaut = 0);

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut = 0);

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type float
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnReel(const char* chaine, float& valeur, const char*& messageErreur, float valeurParDefaut = 0.0f);

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnReel(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut = 0.0);

/// <summary>
/// Tente de convertir la valeur réelle (de type float) spécifiée en une chaîne de caractères
/// </summary>
/// <param name="valeur">Valeur à convertir</param>
/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnChaine(float valeur, char* chaine, long tailleMaximaleChaine = -1, long nombreDeDecimals = -1, bool virguleCommeSeparateurDecimal = true);

/// <summary>
/// Tente de convertir la valeur réelle (de type double) spécifiée en une chaîne de caractères
/// </summary>
/// <param name="valeur">Valeur à convertir</param>
/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnChaine(double valeur, char* chaine, long tailleMaximaleChaine = -1, long nombreDeDecimals = -1, bool virguleCommeSeparateurDecimal = true);

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, bool appliquerTrimStart = false);

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, bool appliquerTrimStart = false);

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
/// <param name="nombreEspacesSupprimes">Nombre d'espaces "supprimés" par l'action du "trim"</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, size_t& nombreEspacesSupprimes, bool appliquerTrimStart = false);

/// <summary>
/// Vérifie si le caractère spécifié est un chiffre décimal
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est un chiffre décimal, sinon faux</returns>
bool EstChiffre(char caractere);

/// <summary>
/// Vérifie si le caractère spécifié est une lettre ou pas
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre, sinon faux</returns>
bool EstLettre(char caractere);

/// <summary>
/// Vérifie si le caractère spécifié est une lettre majuscule non accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre majuscule non accentuée, sinon faux</returns>
bool EstLettreMajusculeNonAccentuee(char caractere);

/// <summary>
/// Vérifie si le caractère spécifié est une lettre minuscule non accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre minuscule non accentuée, sinon faux</returns>
bool EstLettreMinusculeNonAccentuee(char caractere);

/// <summary>
/// Vérifie si le caractère spécifié est une lettre majuscule accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre majuscule accentuée, sinon faux</returns>
bool EstLettreMajusculeAccentuee(char caractere);

/// <summary>
/// Vérifie si le caractère spécifié est une lettre minuscule accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre minuscule accentuée, sinon faux</returns>
bool EstLettreMinusculeAccentuee(char caractere);

/// <summary>
/// Retourne le caractère spécifié en lui supprimant son accentuation si nécessaire
/// </summary>
/// <param name="caractere">Caractère à "simplifier"</param>
/// <returns>Caractère équivalent sans accentuation</returns>
char SansAccent(char caractere);

/// <summary>
/// Retourne le caractère spécifié en majuscule
/// <para>Préservation de son accentuation</para>
/// </summary>
/// <param name="caractere">Caractère à mettre en majuscule</param>
/// <returns>Caractère équivalent mais en majuscule</returns>
char EnMajuscule(char caractere);

/// <summary>
/// Retourne le caractère spécifié en minuscule
/// <para>Préservation de son accentuation</para>
/// </summary>
/// <param name="caractere">Caractère à mettre en minuscule</param>
/// <returns>Caractère équivalent mais en minuscule</returns>
char EnMinuscule(char caractere);

/// <summary>
/// Retourne le caractère spécifié en majuscule et sans accent
/// </summary>
/// <param name="caractere">Caractère à mettre en majuscule et sans accent</param>
/// <returns>Caractère équivalent mais en majuscule et sans accent</returns>
char EnMajusculeSansAccent(char caractere);

/// <summary>
/// Retourne le caractère spécifié en minuscule et sans accent
/// </summary>
/// <param name="caractere">Caractère à mettre en minuscule et sans accent</param>
/// <returns>Caractère équivalent mais en minuscule et sans accent</returns>
char EnMinusculeSansAccent(char caractere);

/// <summary>
/// Compare les deux caractères spécifiés, sans tenir compte de leur casse et de leur accentuation
/// </summary>
/// <param name="caractere1">Caractère à comparer</param>
/// <param name="caractere2">Caractère de comparaison</param>
/// <returns>-1 si le premier caractère est plus petit que le second, 1 si le premier caractère est plus grand que le second, 0 en cas d'égalité</returns>
int ComparerCaractere(char caractere1, char caractere2);

/// <summary>
/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation
/// </summary>
/// <param name="chaine1">Chaîne à comparer</param>
/// <param name="chaine2">Chaîne de comparaison</param>
/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
int ComparerChaine(const char* chaine1, const char* chaine2);

/// <summary>
/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation, en se limitant à un nombre maximal de caractères à tester
/// </summary>
/// <param name="chaine1">Chaîne à comparer</param>
/// <param name="chaine2">Chaîne de comparaison</param>
/// <param name="longueurMaximale">Nombre maximal de caractères à tester dans les deux chaînes avant de décréter une égalité</param>
/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
int ComparerChaineN(const char* chaine1, const char* chaine2, size_t longueurMaximale);

/// <summary>
/// Recherche une sous-chaîne dans une chaîne
/// </summary>
/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
/// <param name="sousChaine">Chaîne recherchée</param>
/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
char* RechercherChaine(char* chaine, const char* sousChaine);

/// <summary>
/// Recherche une sous-chaîne dans une chaîne
/// </summary>
/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
/// <param name="sousChaine">Chaîne recherchée</param>
/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
const char* RechercherChaine(const char* chaine, const char* sousChaine);

#endif//TRAITEMENTSCHAINE_H
