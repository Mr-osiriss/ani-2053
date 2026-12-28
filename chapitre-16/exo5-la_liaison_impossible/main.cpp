// Relie des noeuds par leurs prises typees, puis donne l'ordre d'evaluation.
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Noeud {
	std::string nom;
	std::map<std::string, std::string> entrees;
	std::map<std::string, std::string> sorties;
};

struct Lien {
	int source = 0;
	bool fautif = false;
};

class Graphe {
public:
	explicit Graphe(const std::string& politique) : mPolitique(politique) {
	}

	void AjouterNoeud(const std::string& nom) {
		Noeud noeud;
		noeud.nom = nom;
		mIndices[nom] = static_cast<int>(mNoeuds.size());
		mNoeuds.push_back(noeud);
	}

	void AjouterPrise(bool entree, const std::string& noeud, const std::string& prise,
					  const std::string& type) {
		const auto trouve = mIndices.find(noeud);
		if (trouve == mIndices.end()) {
			return;
		}
		Noeud& cible = mNoeuds[trouve->second];
		if (entree) {
			cible.entrees[prise] = type;
		} else {
			cible.sorties[prise] = type;
		}
	}

	void AjouterConversion(const std::string& de, const std::string& vers) {
		mConversions.insert(std::make_pair(de, vers));
	}

	std::string Lier(const std::string& a, const std::string& sortie, const std::string& b,
					 const std::string& entree) {
		const auto trouveA = mIndices.find(a);
		const auto trouveB = mIndices.find(b);
		if (trouveA == mIndices.end() || trouveB == mIndices.end()) {
			return "REFUSE NOEUD_INCONNU";
		}
		const int ia = trouveA->second;
		const int ib = trouveB->second;
		if (ia == ib) {
			return "REFUSE MEME_NOEUD";
		}
		const Noeud& na = mNoeuds[ia];
		const Noeud& nb = mNoeuds[ib];
		const auto priseSortie = na.sorties.find(sortie);
		const auto priseEntree = nb.entrees.find(entree);
		if (priseSortie == na.sorties.end() || priseEntree == nb.entrees.end()) {
			const bool inverse = na.entrees.count(sortie) > 0 || nb.sorties.count(entree) > 0;
			return inverse ? "REFUSE SENS" : "REFUSE PRISE_INCONNUE";
		}
		const bool fautif = !Compatibles(priseSortie->second, priseEntree->second);
		if (fautif && mPolitique == "EMPECHER") {
			return "REFUSE TYPE";
		}
		if (Atteint(ib, ia)) {
			return "REFUSE BOUCLE";
		}

		// Une entree n'a qu'une source : la cle (noeud, entree) ecrase l'ancien lien.
		const std::pair<int, std::string> cle(ib, entree);
		const bool remplace = mLiens.count(cle) > 0;
		Lien lien;
		lien.source = ia;
		lien.fautif = fautif;
		mLiens[cle] = lien;
		std::string resultat = "ACCEPTE";
		if (fautif && mPolitique == "SIGNALER") {
			resultat = "ROUGE";
		}
		if (remplace) {
			resultat += " REMPLACE";
		}
		return resultat;
	}

	void AfficherBilan() const {
		int fautifs = 0;
		for (const auto& paire : mLiens) {
			if (paire.second.fautif) {
				++fautifs;
			}
		}
		std::cout << "LIENS " << mLiens.size() << '\n';
		std::cout << "FAUTIFS " << fautifs << '\n';
		std::cout << "SIGNALES " << (mPolitique == "SIGNALER" ? fautifs : 0) << '\n';
		std::cout << "ORDRE";
		if (mNoeuds.empty()) {
			std::cout << " AUCUN";
		}
		for (int indice : Ordonner()) {
			std::cout << ' ' << mNoeuds[indice].nom;
		}
		std::cout << '\n';
		std::cout << "EXECUTION " << (fautifs > 0 ? "ECHEC" : "OK") << '\n';
	}

private:
	bool Compatibles(const std::string& de, const std::string& vers) const {
		return de == vers || mConversions.count(std::make_pair(de, vers)) > 0;
	}

	// Vrai s'il existe un chemin de liens du noeud depart jusqu'au noeud but.
	bool Atteint(int depart, int but) const {
		std::vector<bool> vus(mNoeuds.size(), false);
		std::vector<int> aVisiter;
		aVisiter.push_back(depart);
		vus[depart] = true;
		while (!aVisiter.empty()) {
			const int courant = aVisiter.back();
			aVisiter.pop_back();
			if (courant == but) {
				return true;
			}
			for (const auto& paire : mLiens) {
				const int suivant = paire.first.first;
				if (paire.second.source == courant && !vus[suivant]) {
					vus[suivant] = true;
					aVisiter.push_back(suivant);
				}
			}
		}
		return false;
	}

	bool SourcesEcrites(int noeud, const std::vector<bool>& ecrits) const {
		for (const auto& paire : mLiens) {
			if (paire.first.first == noeud && !ecrits[paire.second.source]) {
				return false;
			}
		}
		return true;
	}

	std::vector<int> Ordonner() const {
		std::vector<int> ordre;
		std::vector<bool> ecrits(mNoeuds.size(), false);
		bool avance = true;
		while (avance) {
			avance = false;
			for (int i = 0; i < static_cast<int>(mNoeuds.size()); ++i) {
				if (!ecrits[i] && SourcesEcrites(i, ecrits)) {
					ecrits[i] = true;
					ordre.push_back(i);
					avance = true;
				}
			}
		}
		return ordre;
	}

	std::string mPolitique;
	std::vector<Noeud> mNoeuds;
	std::map<std::string, int> mIndices;
	std::set<std::pair<std::string, std::string>> mConversions;
	std::map<std::pair<int, std::string>, Lien> mLiens;
};

int main() {
	std::string politique;
	std::cin >> politique;
	Graphe graphe(politique);

	std::string mot;
	while (std::cin >> mot) {
		if (mot == "NOEUD") {
			std::string nom;
			std::cin >> nom;
			graphe.AjouterNoeud(nom);
		} else if (mot == "ENTREE" || mot == "SORTIE") {
			std::string noeud;
			std::string prise;
			std::string type;
			std::cin >> noeud >> prise >> type;
			graphe.AjouterPrise(mot == "ENTREE", noeud, prise, type);
		} else if (mot == "CONVERSION") {
			std::string de;
			std::string vers;
			std::cin >> de >> vers;
			graphe.AjouterConversion(de, vers);
		} else if (mot == "LIER") {
			std::string a;
			std::string sortie;
			std::string b;
			std::string entree;
			std::cin >> a >> sortie >> b >> entree;
			std::cout << "LIER " << a << ' ' << sortie << ' ' << b << ' ' << entree << ' ';
			std::cout << graphe.Lier(a, sortie, b, entree) << '\n';
		}
	}
	graphe.AfficherBilan();
	return 0;
}
