// Mesure un systeme de fichiers : points d'entree, lieux, lignes cachees.
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Fichier {
	std::string nom;
	std::string lieu;
	long long lignes = 0;
	bool inclus = false;
	std::vector<int> inclusions;
};

// Additionne les lignes du fichier de depart et de tous ceux qu'il atteint, une fois chacun.
static long long MesurerAvec(const std::vector<Fichier>& fichiers, int depart) {
	std::vector<bool> vus(fichiers.size(), false);
	std::vector<int> aVisiter;
	aVisiter.push_back(depart);
	vus[depart] = true;
	long long somme = 0;
	while (!aVisiter.empty()) {
		const int courant = aVisiter.back();
		aVisiter.pop_back();
		somme += fichiers[courant].lignes;
		for (int suivant : fichiers[courant].inclusions) {
			if (!vus[suivant]) {
				vus[suivant] = true;
				aVisiter.push_back(suivant);
			}
		}
	}
	return somme;
}

int main() {
	int n = 0;
	std::cin >> n;
	std::vector<Fichier> fichiers(n);
	std::map<std::string, int> indices;
	std::vector<std::string> lieux;
	std::map<std::string, long long> lignesParLieu;
	long long total = 0;
	for (int i = 0; i < n; ++i) {
		Fichier& f = fichiers[i];
		std::cin >> f.nom >> f.lieu >> f.lignes;
		indices[f.nom] = i;
		if (lignesParLieu.count(f.lieu) == 0) {
			lieux.push_back(f.lieu);
		}
		lignesParLieu[f.lieu] += f.lignes;
		total += f.lignes;
	}

	int m = 0;
	std::cin >> m;
	for (int i = 0; i < m; ++i) {
		std::string a;
		std::string b;
		std::cin >> a >> b;
		const int cible = indices[b];
		fichiers[indices[a]].inclusions.push_back(cible);
		fichiers[cible].inclus = true;
	}

	long long entrees = 0;
	long long meilleur = -1;
	std::string premier = "AUCUN";
	for (int i = 0; i < n; ++i) {
		const Fichier& f = fichiers[i];
		if (f.inclus) {
			continue;
		}
		const long long avec = MesurerAvec(fichiers, i);
		std::cout << f.nom << " SEUL " << f.lignes << " AVEC " << avec << '\n';
		entrees += f.lignes;
		if (avec > meilleur) {
			meilleur = avec;
			premier = f.nom;
		}
	}

	for (const std::string& lieu : lieux) {
		std::cout << "LIEU " << lieu << ' ' << lignesParLieu[lieu] << '\n';
	}

	long long part = 0;
	if (meilleur >= 0 && total > 0) {
		part = 100 * meilleur / total;
	}
	std::cout << "TOTAL " << total << '\n';
	std::cout << "ENTREES " << entrees << '\n';
	std::cout << "CACHEES " << total - entrees << '\n';
	std::cout << "COMMENCER_PAR " << premier << '\n';
	std::cout << "PART " << part << '\n';
	return 0;
}
