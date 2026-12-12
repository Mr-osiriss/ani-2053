// Deux NkWorld dans deux espaces de noms, comme dans le moteur :
//   collision::NkWorld : un monde de corps et de paires en contact (NKCollision) ;
//   ecs::NkWorld       : un conteneur d'entites et de composants (NKECS).
// Construire : g++ -std=c++17 -Wall -Wextra ambiguite.cpp -o ambiguite
#include <cstdio>

namespace collision {
	class NkWorld {
		public:
			int AddBody()
			{
				mBodies = mBodies + 1;
				return mBodies;
			}

			const char *What() const
			{
				return "collision::NkWorld (corps et paires en contact)";
			}

		private:
			int mBodies = 0;
	};
} // namespace collision

namespace ecs {
	class NkWorld {
		public:
			int CreateEntity()
			{
				mEntities = mEntities + 1;
				return mEntities;
			}

			const char *What() const
			{
				return "ecs::NkWorld (entites et composants)";
			}

		private:
			int mEntities = 0;
	};
} // namespace ecs

using namespace collision;
using namespace ecs;

int main()
{
	// Usage non qualifie : ambigu, le compilateur refuse.
	// Decommenter la ligne suivante pour voir l'erreur :
	// NkWorld w;

	// Correction : on qualifie le nom.
	collision::NkWorld physique;
	ecs::NkWorld scene;
	int corps = physique.AddBody();
	int entite = scene.CreateEntity();
	std::printf("%s : corps %d\n", physique.What(), corps);
	std::printf("%s : entite %d\n", scene.What(), entite);
	return 0;
}
