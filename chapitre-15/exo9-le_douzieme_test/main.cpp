// Rejoue un historique par instantanes : gestes fusionnes, pile bornee, annuler et refaire.
#include <cstddef>
#include <deque>
#include <iostream>
#include <string>

class Historique {
public:
	explicit Historique(std::size_t profondeur) : mProfondeur(profondeur) {
	}

	void Avant(long long geste, long long valeur) {
		if (geste != 0 && geste == mDernierGeste && !mPasse.empty()) {
			++mFusionnes;
			return;
		}
		mDernierGeste = geste;
		mPasse.push_back(valeur);
		++mEmpiles;
		mFutur.clear();
		while (mPasse.size() > mProfondeur) {
			mPasse.pop_front();
			++mOublies;
		}
	}

	void FinDuGeste() {
		mDernierGeste = 0;
	}

	bool Annuler(long long& valeur) {
		return Transferer(mPasse, mFutur, valeur);
	}

	bool Refaire(long long& valeur) {
		return Transferer(mFutur, mPasse, valeur);
	}

	void Vider() {
		mPasse.clear();
		mFutur.clear();
		mDernierGeste = 0;
	}

	void AfficherBilan() const {
		std::cout << "PASSES " << mPasse.size() << '\n';
		std::cout << "FUTURS " << mFutur.size() << '\n';
		std::cout << "EMPILES " << mEmpiles << '\n';
		std::cout << "FUSIONNES " << mFusionnes << '\n';
		std::cout << "OUBLIES " << mOublies << '\n';
	}

private:
	using Pile = std::deque<long long>;

	// Range la valeur courante dans une pile et reprend la plus recente de l'autre.
	bool Transferer(Pile& source, Pile& cible, long long& valeur) {
		if (source.empty()) {
			return false;
		}
		cible.push_back(valeur);
		valeur = source.back();
		source.pop_back();
		mDernierGeste = 0;
		return true;
	}

	std::size_t mProfondeur;
	Pile mPasse;
	Pile mFutur;
	long long mDernierGeste = 0;
	long long mEmpiles = 0;
	long long mFusionnes = 0;
	long long mOublies = 0;
};

static void AfficherOrdre(const std::string& ordre, bool fait, long long valeur) {
	std::cout << ordre << ' ';
	if (fait) {
		std::cout << valeur << '\n';
	} else {
		std::cout << "RIEN\n";
	}
}

int main() {
	std::size_t profondeur = 1;
	long long valeur = 0;
	std::cin >> profondeur >> valeur;
	Historique historique(profondeur);

	std::string ordre;
	while (std::cin >> ordre) {
		if (ordre == "AVANT") {
			long long geste = 0;
			std::cin >> geste;
			historique.Avant(geste, valeur);
		} else if (ordre == "POSER") {
			std::cin >> valeur;
		} else if (ordre == "FIN") {
			historique.FinDuGeste();
		} else if (ordre == "ANNULER") {
			const bool fait = historique.Annuler(valeur);
			AfficherOrdre(ordre, fait, valeur);
		} else if (ordre == "REFAIRE") {
			const bool fait = historique.Refaire(valeur);
			AfficherOrdre(ordre, fait, valeur);
		} else if (ordre == "VIDER") {
			historique.Vider();
		}
	}

	std::cout << "VALEUR " << valeur << '\n';
	historique.AfficherBilan();
	return 0;
}
