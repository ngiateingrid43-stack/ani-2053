#pragma once
// Sauvegarde automatique de NkRef : la decision seule, sans disque ni horloge.
// Le chemin de NkString depend de l'arborescence du depot : les deux sont
// acceptes, l'un ou l'autre existe selon la version du moteur.
#if defined(__has_include)
#if __has_include("NKContainers/String/NkString.h")
#include "NKContainers/String/NkString.h"
#else
#include "NKCore/String/NkString.h"
#endif
#else
#include "NKContainers/String/NkString.h"
#endif
#include "NKCore/NkTypes.h"

namespace nkref {

	using nkentseu::float32;
	using nkentseu::NkString;

	class NkRefAutosave {
		public:
			static constexpr float32 kIntervalleParDefaut = 60.0f;
			static constexpr const char *kSansNom = "planche-sans-nom.nkref.auto";

			explicit NkRefAutosave(float32 intervalle = kIntervalleParDefaut)
					: mIntervalle(intervalle > 0.0f ? intervalle : kIntervalleParDefaut) {}

			void Touch() { mChange = true; }

			// Un dt nul ou negatif ne fait pas avancer le temps, mais la question
			// est posee quand meme.
			bool Tick(float32 dt) {
				if (dt > 0.0f)
					mEcoule += dt;
				return mChange && mEcoule >= mIntervalle;
			}

			void Saved() {
				mChange = false;
				mEcoule = 0.0f;
			}

			static NkString BackupPath(const NkString &document) {
				if (document.Size() == 0u)
					return NkString(kSansNom);
				NkString chemin(document);
				chemin += ".auto";
				return chemin;
			}

			bool EnAttente() const { return mChange; }
			float32 TempsEcoule() const { return mEcoule; }
			float32 Intervalle() const { return mIntervalle; }

		private:
			float32 mIntervalle = kIntervalleParDefaut;
			float32 mEcoule = 0.0f;
			bool mChange = false;
	};

} // namespace nkref
