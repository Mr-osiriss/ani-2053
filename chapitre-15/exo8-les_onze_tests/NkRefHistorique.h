// NkRefHistorique.h
// Historique d'annulation de la planche, par instantanes. Trois regles :
//   1. les Avant d'un meme geste non nul n'empilent qu'un seul instantane ;
//   2. un instantane nouveau vide le futur ;
//   3. au-dela de la profondeur, on oublie le plus vieux.
// Un instantane copie items et active, et rien d'autre : les traits de crayon
// (strokes) ne sont ni gardes ni rendus.

#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

	class NkRefHistorique {
		public:
			explicit NkRefHistorique(usize profondeur = 50)
				: mProfondeur(profondeur)
				, mGeste(0) {
			}

			// A appeler AVANT de modifier la planche.
			// geste = 0 : action isolee, toujours un instantane.
			// geste non nul : seul le premier Avant du geste en cours empile.
			void Avant(const NkRefBoard &planche, uint32 geste) {
				if (geste != 0 && geste == mGeste) {
					return;
				}
				mGeste = geste;
				mFutur.Clear();
				mPasse.PushBack(Copier(planche));
				while (mPasse.Size() > mProfondeur) {
					mPasse.RemoveAt(0);
				}
			}

			// Le geste en cours est termine : le prochain Avant empilera,
			// meme s'il porte le meme numero.
			void FinDuGeste() {
				mGeste = 0;
			}

			bool PeutAnnuler() const {
				return !mPasse.Empty();
			}

			bool PeutRefaire() const {
				return !mFutur.Empty();
			}

			// Rend l'etat d'avant la derniere action.
			// Retourne false, sans toucher la planche, s'il n'y a rien a annuler.
			bool Annuler(NkRefBoard &planche) {
				return Echanger(planche, mPasse, mFutur);
			}

			// Rend l'etat d'avant la derniere annulation.
			// Retourne false, sans toucher la planche, s'il n'y a rien a refaire.
			bool Refaire(NkRefBoard &planche) {
				return Echanger(planche, mFutur, mPasse);
			}

			// Oublie tout, par exemple quand on change de planche.
			void Vider() {
				mPasse.Clear();
				mFutur.Clear();
				mGeste = 0;
			}

		private:
			struct Instantane {
					NkVector<NkRefItem> items;
					int32 active = -1;
			};

			static Instantane Copier(const NkRefBoard &planche) {
				Instantane instantane;
				instantane.items = planche.items;
				instantane.active = planche.active;
				return instantane;
			}

			// Range l'etat courant dans 'vers', puis rend le dernier instantane de 'depuis'.
			// Le geste en cours est clos : une modification qui suivrait doit empiler.
			bool Echanger(NkRefBoard &planche, NkVector<Instantane> &depuis,
						  NkVector<Instantane> &vers) {
				if (depuis.Empty()) {
					return false;
				}
				mGeste = 0;
				vers.PushBack(Copier(planche));
				const Instantane &dernier = depuis[depuis.Size() - 1];
				planche.items = dernier.items;
				planche.active = dernier.active;
				depuis.PopBack();
				return true;
			}

			NkVector<Instantane> mPasse;
			NkVector<Instantane> mFutur;
			usize mProfondeur;
			uint32 mGeste;
	};

} // namespace nkref
