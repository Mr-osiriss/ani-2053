#include <iostream>
#include <set>
#include <string>

int main()
{
    long long n = 0;
    if (!(std::cin >> n)) n = 0;
    long long fichiers = 0, regles = 0, glue = 0;
    std::set<std::string> dossiers;
    for (long long i = 0; i < n; ++i) {
        std::string chemin, genre;
        long long lignes = 0;
        if (!(std::cin >> chemin >> lignes >> genre)) break;
        if (genre == "PROJET") continue;
        ++fichiers;
        if (genre == "REGLES") regles += lignes;
        else if (genre == "GLUE") glue += lignes;
        std::string::size_type p = chemin.rfind('/');
        dossiers.insert(p == std::string::npos ? std::string(".") : chemin.substr(0, p));
    }
    std::string rapport;
    if (regles == 0 && glue == 0) rapport = "AUCUN";
    else if (regles == 0) rapport = "SANS_REGLES";
    else if (glue == 0) rapport = "SANS_GLUE";
    else if (glue >= regles) rapport = "1:" + std::to_string((2 * glue + regles) / (2 * regles));
    else rapport = std::to_string((2 * regles + glue) / (2 * glue)) + ":1";
    std::string lecture;
    if (fichiers == 0) lecture = "AUCUNE";
    else if (dossiers.size() >= 2) lecture = "PAR_DOSSIERS";
    else lecture = "BOUT_EN_BOUT";
    std::cout << "FICHIERS " << fichiers << "\n"
              << "LIGNES " << regles + glue << "\n"
              << "REGLES " << regles << "\n"
              << "GLUE " << glue << "\n"
              << "RAPPORT " << rapport << "\n"
              << "DOSSIERS " << dossiers.size() << "\n"
              << "LECTURE " << lecture << "\n";
    return 0;
}