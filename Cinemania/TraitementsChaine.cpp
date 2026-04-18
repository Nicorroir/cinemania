#include "BisConsole.h"
#include "TraitementsChaine.h"

/// <summary>
/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <param name="maximumChiffres">Nombre maximal de chiffres décimaux possibles pour le type visé par cette conversion</param>
/// <param name="borneMinimale">Chaîne représentant la valeur absolue de la borne minimale du type visé par cette conversion</param>
/// <param name="borneMaximale">Chaîne représentant la valeur de la borne maximale du type visé par cette conversion</param>
/// <param name="messageSiTropDeChiffres">Adresse du message quand il y a trop de chiffres dans la chaîne à convertir, en fonction du type visé</param>
/// <param name="messageSiTropPetit">Adresse du message quand la valeur à convertir semble trop petite pour le type visé</param>
/// <param name="messageSiTropGrand">Adresse du message quand la valeur à convertir semble trop grande pour le type visé</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier_Interne(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut, size_t maximumChiffres, const char* borneMinimale, const char* borneMaximale, const char* messageSiTropDeChiffres, const char* messageSiTropPetit, const char* messageSiTropGrand);

/// <summary>
/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnReel_Interne(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut);

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type char
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, char& valeur, const char*& messageErreur, char valeurParDefaut)
{
	__int64 valeurConvertie;
	bool resultat = EnEntier_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut, 3, "128", "127", "Un tel nombre entier ne peut être constitué que d'au plus 3 chiffres décimaux !", "Un tel nombre doit être supérieur ou égal à -128 !", "Un tel nombre doit être inférieur ou égal à 127 !");
	valeur = (char)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type short
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, short& valeur, const char*& messageErreur, short valeurParDefaut)
{
	__int64 valeurConvertie;
	bool resultat = EnEntier_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut, 5, "32768", "32767", "Un tel nombre entier ne peut être constitué que d'au plus 5 chiffres décimaux !", "Un tel nombre doit être supérieur ou égal à -32768 !", "Un tel nombre doit être inférieur ou égal à 32767 !");
	valeur = (short)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type long
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, long& valeur, const char*& messageErreur, long valeurParDefaut)
{
	__int64 valeurConvertie;
	bool resultat = EnEntier_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut, 10, "2147483648", "2147483647", "Un tel nombre entier ne peut être constitué que d'au plus 10 chiffres décimaux !", "Un tel nombre doit être supérieur ou égal à -2147483648 !", "Un tel nombre doit être inférieur ou égal à 2147483647 !");
	valeur = (long)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut)
{
	return EnEntier_Interne(chaine, valeur, messageErreur, valeurParDefaut, 19, "9223372036854775808", "9223372036854775807", "Un nombre entier ne peut être constitué que d'au plus 19 chiffres décimaux !", "Un nombre entier doit être supérieur ou égal à -9223372036854775808 !", "Un nombre entier doit être inférieur ou égal à 9223372036854775807 !");
}

/// <summary>
/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <param name="maximumChiffres">Nombre maximal de chiffres décimaux possibles pour le type visé par cette conversion</param>
/// <param name="borneMinimale">Chaîne représentant la valeur absolue de la borne minimale du type visé par cette conversion</param>
/// <param name="borneMaximale">Chaîne représentant la valeur de la borne maximale du type visé par cette conversion</param>
/// <param name="messageSiTropDeChiffres">Adresse du message quand il y a trop de chiffres dans la chaîne à convertir, en fonction du type visé</param>
/// <param name="messageSiTropPetit">Adresse du message quand la valeur à convertir semble trop petite pour le type visé</param>
/// <param name="messageSiTropGrand">Adresse du message quand la valeur à convertir semble trop grande pour le type visé</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnEntier_Interne(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut, size_t maximumChiffres, const char* borneMinimale, const char* borneMaximale, const char* messageSiTropDeChiffres, const char* messageSiTropPetit, const char* messageSiTropGrand)
{
	valeur = valeurParDefaut;
	messageErreur = NULL;
	if (chaine == NULL)
	{
		messageErreur = "Aucune chaîne de caractères à convertir !";
		return false;
	}
	const char* caractere = chaine;
	bool estNegatif = (*caractere == '-');
	const char* premierChiffre = NULL;
	if ((*caractere == '+') || estNegatif)
	{
		caractere++;
	}
	for (; *caractere != 0; caractere++)
	{
		if ((*caractere >= '0') && (*caractere <= '9'))
		{
			if (premierChiffre == NULL) premierChiffre = caractere;
		}
		else
		{
			if ((*caractere == '+') || (*caractere == '-'))
			{
				messageErreur = "Le caractère de signe (+ ou -) ne peut se trouver qu'en préfixe des chiffres du nombre !";
			}
			else
			{
				messageErreur = "Seuls les caractères de chiffres décimaux et de signe (+ ou -) sont autorisés !";
			}
			return false;
		}
	}
	/*
			   0 1 2 3 4
			  +-+-+-+-+---+
	chaine -> |-|7|2|3|EOS| <- caractere
			  +-+-+-+-+---+
				 ^
		  premierChiffre
	*/
	size_t nombreChiffres = (premierChiffre != NULL) ? caractere - premierChiffre : 0;
	if (nombreChiffres == 0)
	{
		messageErreur = "Un nombre doit être constitué d'au moins un chiffre décimal !";
		return false;
	}
	else if (nombreChiffres > maximumChiffres)
	{
		messageErreur = messageSiTropDeChiffres;
		return false;
	}
	else if (nombreChiffres == maximumChiffres)
	{
		if (strcmp(premierChiffre, estNegatif ? borneMinimale : borneMaximale) > 0)
		{
			messageErreur = estNegatif ? messageSiTropPetit : messageSiTropGrand;
			return false;
		}
	}
	valeur = _atoi64(chaine);
	return true;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type float
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnReel(const char* chaine, float& valeur, const char*& messageErreur, float valeurParDefaut)
{
	double valeurConvertie;
	bool resultat = EnReel_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut);
	valeur = (float)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnReel(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut)
{
	return EnReel_Interne(chaine, valeur, messageErreur, valeurParDefaut);
}

/// <summary>
/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnReel_Interne(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut)
{
	valeur = valeurParDefaut;
	messageErreur = NULL;
	if (chaine == NULL)
	{
		messageErreur = "Aucune chaîne de caractères à convertir !";
		return false;
	}
	const char* caractere = chaine;
	bool estNegatif = (*caractere == '-');
	bool auMoinsUnChiffre = false;
	const char* separateurDecimal = NULL;
	if ((*caractere == '+') || estNegatif)
	{
		caractere++;
	}
	const char* debutValeurAbsolue = caractere;
	for (; *caractere != 0; caractere++)
	{
		if ((*caractere >= '0') && (*caractere <= '9'))
		{
			auMoinsUnChiffre = true;
		}
		else if ((*caractere == '.') || (*caractere == ','))
		{
			if (separateurDecimal != NULL)
			{
				messageErreur = "Le caractère séparateur décimal (. ou ,) ne peut être présent qu'une seule fois dans le nombre !";
				return false;
			}
			separateurDecimal = caractere;
		}
		else
		{
			if ((*caractere == '+') || (*caractere == '-'))
			{
				messageErreur = "Le caractère de signe (+ ou -) ne peut se trouver qu'en préfixe des chiffres du nombre !";
			}
			else
			{
				messageErreur = "Seuls les caractères de chiffres décimaux et de signe (+ ou -) sont autorisés !";
			}
			return false;
		}
	}
	if (!auMoinsUnChiffre)
	{
		messageErreur = "Un nombre doit être constitué d'au moins un chiffre décimal !";
		return false;
	}
	else if (separateurDecimal != NULL)
	{
		if (separateurDecimal == debutValeurAbsolue)
		{
			messageErreur = "Le séparateur décimal d'un nombre réel doit être précédé d'au moins un chiffre !";
			return false;
		}
		else if (separateurDecimal[1] == 0)
		{
			messageErreur = "Le séparateur décimal d'un nombre réel doit être suivi d'au moins un chiffre !";
			return false;
		}
		if (*separateurDecimal == ',')
		{
			const size_t longueurBuffer = 327;
			char buffer[longueurBuffer + 1];
			size_t longueurChaine = caractere - chaine;
			if (longueurChaine > longueurBuffer)
			{
				messageErreur = "Ce texte à convertir est trop long pour la représentation d'un nombre réel !";
				return false;
			}
			/*
			for (long i = 0; i < longueurChaine; i++)
			{
				buffer[i] = chaine[i];
			}
			buffer[longueurChaine] = 0;
			*/
			/*
			{
				char* cible = buffer;
				for (const char* source = chaine; *source != 0; cible++, source++)
				{
					*cible = *source;
				}
				*cible = 0;
			}
			*/
			strcpy(buffer, chaine);
			/*
			memcpy(buffer, chaine, (longueurChaine + 1) * sizeof(char));
			*/
			buffer[separateurDecimal - chaine] = '.';
			valeur = atof(buffer);
			return true;
		}
	}
	valeur = atof(chaine);
	return true;
}

/// <summary>
/// Tente de convertir la valeur réelle (de type float) spécifiée en une chaîne de caractères
/// </summary>
/// <param name="valeur">Valeur à convertir</param>
/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnChaine(float valeur, char* chaine, long tailleMaximaleChaine, long nombreDeDecimals, bool virguleCommeSeparateurDecimal)
{
	if (chaine == NULL) return false;
	char format[1 + 1 + 10 + 1 + 1];
	if (nombreDeDecimals < 0)
	{
		strcpy(format, "%g");
	}
	else
	{
		sprintf(format, "%%.%ldf", nombreDeDecimals);
	}
	if (tailleMaximaleChaine <= 0)
	{
		if (sprintf(chaine, format, valeur) <= 0) return false;
	}
	else
	{
		if (sprintf_s(chaine, tailleMaximaleChaine, format, valeur) <= 0) return false;
	}
	if (!virguleCommeSeparateurDecimal) return true;
	char* separateurDecimal = strchr(chaine, '.');
	if (separateurDecimal == NULL) return true;
	*separateurDecimal = ',';
	return true;
}

/// <summary>
/// Tente de convertir la valeur réelle (de type double) spécifiée en une chaîne de caractères
/// </summary>
/// <param name="valeur">Valeur à convertir</param>
/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool EnChaine(double valeur, char* chaine, long tailleMaximaleChaine, long nombreDeDecimals, bool virguleCommeSeparateurDecimal)
{
	if (chaine == NULL) return false;
	char format[1 + 1 + 10 + 2 + 1];
	if (nombreDeDecimals < 0)
	{
		strcpy(format, "%lg");
	}
	else
	{
		sprintf(format, "%%.%ldlf", nombreDeDecimals);
	}
	if (tailleMaximaleChaine <= 0)
	{
		if (sprintf(chaine, format, valeur) <= 0) return false;
	}
	else
	{
		if (sprintf_s(chaine, tailleMaximaleChaine, format, valeur) <= 0) return false;
	}
	if (!virguleCommeSeparateurDecimal) return true;
	char* separateurDecimal = strchr(chaine, '.');
	if (separateurDecimal == NULL) return true;
	*separateurDecimal = ',';
	return true;
}

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, bool appliquerTrimStart)
{
	size_t longueur, nombreEspacesSupprimes;
	return SupprimerEspacesSuperflus(chaine, debutChaine, longueur, nombreEspacesSupprimes, appliquerTrimStart);
}

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, bool appliquerTrimStart)
{
	size_t nombreEspacesSupprimes;
	return SupprimerEspacesSuperflus(chaine, debutChaine, longueur, nombreEspacesSupprimes, appliquerTrimStart);
}

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
/// <param name="nombreEspacesSupprimes">Nombre d'espaces "supprimés" par l'action du "trim"</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, size_t& nombreEspacesSupprimes, bool appliquerTrimStart)
{
	debutChaine = chaine;
	longueur = 0;
	nombreEspacesSupprimes = 0;
	if (chaine == NULL) return false;
	if (*chaine == 0) return true;
	while (*debutChaine == ' ') debutChaine++;
	nombreEspacesSupprimes = debutChaine - chaine;
	char* dernierEspace = NULL;
	char* caractere = debutChaine;
	while (*caractere != 0)
	{
		if (*caractere == ' ')
		{
			if (dernierEspace == NULL)
			{
				dernierEspace = caractere;
			}
		}
		else
		{
			dernierEspace = NULL;
		}
		caractere++;
	}
	if (dernierEspace != NULL)
	{
		*dernierEspace = 0;
		longueur = dernierEspace - debutChaine;
		nombreEspacesSupprimes += caractere - dernierEspace;
	}
	else
	{
		longueur = caractere - debutChaine;
	}
	if (appliquerTrimStart && (debutChaine != chaine))
	{
		memmove(chaine, debutChaine, (longueur + 1) * sizeof(char));
		debutChaine = chaine;
	}
	return true;
}

/// <summary>
/// Vérifie si le caractère spécifié est un chiffre décimal
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est un chiffre décimal, sinon faux</returns>
bool EstChiffre(char caractere)
{
	return (caractere >= '0') && (caractere <= '9');
}

const char LettresMajusculesAccentuees[] = { 'Á', 'À', 'Â', 'Ä', 'Ã', 'É', 'È', 'Ê', 'Ë', 'Í', 'Ì', 'Î', 'Ï', 'Ó', 'Ò', 'Ô', 'Ö', 'Õ', 'Ú', 'Ù', 'Û', 'Ü', 'Ý', 'Ÿ', 'Ç', 0 };
const char LettresMajusculesSansAccent[] = { 'A', 'A', 'A', 'A', 'A', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I', 'O', 'O', 'O', 'O', 'O', 'U', 'U', 'U', 'U', 'Y', 'Y', 'C', 0 };
const char LettresMinusculesAccentuees[] = { 'á', 'à', 'â', 'ä', 'ã', 'é', 'è', 'ê', 'ë', 'í', 'ì', 'î', 'ï', 'ó', 'ò', 'ô', 'ö', 'õ', 'ú', 'ù', 'û', 'ü', 'ý', 'ÿ', 'ç', 0 };
const char LettresMinusculesSansAccent[] = { 'a', 'a', 'a', 'a', 'a', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i', 'o', 'o', 'o', 'o', 'o', 'u', 'u', 'u', 'u', 'y', 'y', 'c', 0 };

/// <summary>
/// Vérifie si le caractère spécifié est une lettre ou pas
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre, sinon faux</returns>
bool EstLettre(char caractere)
{
	return ((caractere >= 'a') && (caractere <= 'z'))
		|| ((caractere >= 'A') && (caractere <= 'Z'))
		|| ((caractere < 0) && ((strchr(LettresMinusculesAccentuees, caractere) != NULL) || (strchr(LettresMajusculesAccentuees, caractere) != NULL)));
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre majuscule non accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre majuscule non accentuée, sinon faux</returns>
bool EstLettreMajusculeNonAccentuee(char caractere)
{
	return (caractere >= 'A') && (caractere <= 'Z');
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre minuscule non accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre minuscule non accentuée, sinon faux</returns>
bool EstLettreMinusculeNonAccentuee(char caractere)
{
	return (caractere >= 'a') && (caractere <= 'z');
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre majuscule accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre majuscule accentuée, sinon faux</returns>
bool EstLettreMajusculeAccentuee(char caractere)
{
	return (strchr(LettresMajusculesAccentuees, caractere) != NULL);
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre minuscule accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre minuscule accentuée, sinon faux</returns>
bool EstLettreMinusculeAccentuee(char caractere)
{
	return (strchr(LettresMinusculesAccentuees, caractere) != NULL);
}

/// <summary>
/// Retourne le caractère spécifié en lui supprimant son accentuation si nécessaire
/// </summary>
/// <param name="caractere">Caractère à "simplifier"</param>
/// <returns>Caractère équivalent sans accentuation</returns>
char SansAccent(char caractere)
{
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMinusculesAccentuees;
		return LettresMinusculesSansAccent[indice];
	}
	caractereTrouve = strchr(LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMajusculesAccentuees;
		return LettresMajusculesSansAccent[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en majuscule
/// <para>Préservation de son accentuation</para>
/// </summary>
/// <param name="caractere">Caractère à mettre en majuscule</param>
/// <returns>Caractère équivalent mais en majuscule</returns>
char EnMajuscule(char caractere)
{
	if ((caractere >= 'a') && (caractere <= 'z')) return 'A' + (caractere - 'a');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMinusculesAccentuees;
		return LettresMajusculesAccentuees[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en minuscule
/// <para>Préservation de son accentuation</para>
/// </summary>
/// <param name="caractere">Caractère à mettre en minuscule</param>
/// <returns>Caractère équivalent mais en minuscule</returns>
char EnMinuscule(char caractere)
{
	if ((caractere >= 'A') && (caractere <= 'Z')) return 'a' + (caractere - 'A');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMajusculesAccentuees;
		return LettresMinusculesAccentuees[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en majuscule et sans accent
/// </summary>
/// <param name="caractere">Caractère à mettre en majuscule et sans accent</param>
/// <returns>Caractère équivalent mais en majuscule et sans accent</returns>
char EnMajusculeSansAccent(char caractere)
{
	if ((caractere >= 'a') && (caractere <= 'z')) return 'A' + (caractere - 'a');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMinusculesAccentuees;
		return LettresMajusculesSansAccent[indice];
	}
	caractereTrouve = strchr(LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMajusculesAccentuees;
		return LettresMajusculesSansAccent[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en minuscule et sans accent
/// </summary>
/// <param name="caractere">Caractère à mettre en minuscule et sans accent</param>
/// <returns>Caractère équivalent mais en minuscule et sans accent</returns>
char EnMinusculeSansAccent(char caractere)
{
	if ((caractere >= 'A') && (caractere <= 'Z')) return 'a' + (caractere - 'A');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMinusculesAccentuees;
		return LettresMinusculesSansAccent[indice];
	}
	caractereTrouve = strchr(LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - LettresMajusculesAccentuees;
		return LettresMinusculesSansAccent[indice];
	}
	return caractere;
}

/// <summary>
/// Compare les deux caractères spécifiés, sans tenir compte de leur casse et de leur accentuation
/// </summary>
/// <param name="caractere1">Caractère à comparer</param>
/// <param name="caractere2">Caractère de comparaison</param>
/// <returns>-1 si le premier caractère est plus petit que le second, 1 si le premier caractère est plus grand que le second, 0 en cas d'égalité</returns>
int ComparerCaractere(char caractere1, char caractere2)
{
	caractere1 = EnMinusculeSansAccent(caractere1);
	caractere2 = EnMinusculeSansAccent(caractere2);
	if (caractere1 < caractere2) return -1;
	if (caractere1 > caractere2) return 1;
	return 0;
}

/// <summary>
/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation
/// </summary>
/// <param name="chaine1">Chaîne à comparer</param>
/// <param name="chaine2">Chaîne de comparaison</param>
/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
int ComparerChaine(const char* chaine1, const char* chaine2)
{
	if (chaine1 == NULL)
	{
		return (chaine2 == NULL) ? 0 : -1;
	}
	if (chaine2 == NULL)
	{
		return 1;
	}
	while (true)
	{
		if (*chaine1 == 0)
		{
			return (*chaine2 == 0) ? 0 : -1;
		}
		if (*chaine2 == 0)
		{
			return 1;
		}
		int resultat = ComparerCaractere(*chaine1, *chaine2);
		if (resultat != 0) return resultat;
		chaine1++;
		chaine2++;
	}
}

/// <summary>
/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation, en se limitant à un nombre maximal de caractères à tester
/// </summary>
/// <param name="chaine1">Chaîne à comparer</param>
/// <param name="chaine2">Chaîne de comparaison</param>
/// <param name="longueurMaximale">Nombre maximal de caractères à tester dans les deux chaînes avant de décréter une égalité</param>
/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
int ComparerChaineN(const char* chaine1, const char* chaine2, size_t longueurMaximale)
{
	if (chaine1 == NULL)
	{
		return (chaine2 == NULL) ? 0 : -1;
	}
	if (chaine2 == NULL)
	{
		return 1;
	}
	while (true)
	{
		if (longueurMaximale == 0) return 0;
		longueurMaximale--;
		if (*chaine1 == 0)
		{
			return (*chaine2 == 0) ? 0 : -1;
		}
		if (*chaine2 == 0)
		{
			return 1;
		}
		int resultat = ComparerCaractere(*chaine1, *chaine2);
		if (resultat != 0) return resultat;
		chaine1++;
		chaine2++;
	}
}

/// <summary>
/// Recherche une sous-chaîne dans une chaîne
/// </summary>
/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
/// <param name="sousChaine">Chaîne recherchée</param>
/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
char* RechercherChaine(char* chaine, const char* sousChaine)
{
	return (char*)RechercherChaine((const char*)chaine, sousChaine);
}

/// <summary>
/// Recherche une sous-chaîne dans une chaîne
/// </summary>
/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
/// <param name="sousChaine">Chaîne recherchée</param>
/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
const char* RechercherChaine(const char* chaine, const char* sousChaine)
{
	if ((chaine == NULL) || (*chaine == 0)) return NULL;
	if ((sousChaine == NULL) || (*sousChaine == 0)) return NULL;
	for (const char* premierCaractere = chaine; *premierCaractere != 0; premierCaractere++)
	{
		if (ComparerCaractere(*premierCaractere, *sousChaine) == 0)
		{
			const char* caractereC = premierCaractere + 1;
			const char* caractereSC = sousChaine + 1;
			while ((*caractereC != 0) && (*caractereSC != 0) && (ComparerCaractere(*caractereC, *caractereSC) == 0))
			{
				caractereC++;
				caractereSC++;
			}
			if (*caractereSC == 0)
			{
				return premierCaractere;
			}
		}
	}
	return NULL;
}
