// NkRefAutosaveModif.h
// Copie de NkRefAutosave.h : seul Touch() change, il remet aussi le temps ecoule a zero.
// L'intervalle se compte donc depuis la derniere modification.
//
// Sauvegarde automatique d'une planche, ecrite a partir de trois regles :
//   1. on ne sauve que si la planche a change ;
//   2. on ne sauve pas plus souvent que l'intervalle, compte depuis la derniere sauvegarde ;
//   3. on sauve a cote, jamais sur le document : chemin du document suivi de .auto.
// Le composant ne touche ni au disque ni a l'horloge : Tick dit seulement
// "il est temps de sauver", l'appelant ecrit le secours puis appelle Saved().

#pragma once

#include "NKCore/NkTypes.h"
#include "NKContainers/String/NkString.h"

namespace nkref {

	using nkentseu::float32;
	using nkentseu::NkString;

	class NkRefAutosaveModif {
		public:
			explicit NkRefAutosaveModif(float32 interval = 30.0f)
				: mInterval(interval)
				, mSinceSave(0.0f)
				, mDirty(false) {
			}

			// La planche a change : une sauvegarde devient necessaire,
			// et l'intervalle repart de cette modification.
			void Touch() {
				mDirty = true;
				mSinceSave = 0.0f;
			}

			// Fait avancer le temps de dt secondes.
			// Retourne true quand il faut sauver maintenant.
			// Un dt negatif est ignore : le temps ne recule pas, et un saut arriere
			// de la source de temps ne doit pas repousser une sauvegarde deja due.
			bool Tick(float32 dt) {
				if (dt > 0.0f) {
					mSinceSave += dt;
				}
				if (!mDirty) {
					return false;
				}
				return mSinceSave >= mInterval;
			}

			// L'appelant a ecrit le secours : plus rien en attente, l'intervalle repart.
			void Saved() {
				mDirty = false;
				mSinceSave = 0.0f;
			}

			// Chemin du secours : a cote du document, jamais le document lui-meme.
			static NkString BackupPath(const NkString &document) {
				if (document.Empty()) {
					return NkString("planche-sans-nom.nkref.auto");
				}
				NkString backup(document);
				backup.Append(".auto");
				return backup;
			}

		private:
			float32 mInterval;
			float32 mSinceSave;
			bool mDirty;
	};

} // namespace nkref
