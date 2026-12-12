// Temoin : EnqueuePriority fait-il passer une tache haute avant une basse ?
// Un seul ouvrier, bloque par un feu (NkSemaphore a 0) pendant les soumissions.
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <cstdio>

using namespace nkentseu::threading;

static void Essai(bool basseDAbord)
{
    static const char* ordre[2];
    int rang = 0;
    NkSemaphore feu(0u);
    NkThreadPool pool(1);
    pool.Enqueue([&feu]() { feu.Acquire(); });
    if (basseDAbord)
    {
        pool.EnqueuePriority([&]() { ordre[rang++] = "basse"; }, -2);
        pool.EnqueuePriority([&]() { ordre[rang++] = "haute"; }, +2);
    }
    else
    {
        pool.EnqueuePriority([&]() { ordre[rang++] = "haute"; }, +2);
        pool.EnqueuePriority([&]() { ordre[rang++] = "basse"; }, -2);
    }
    (void)feu.Release();
    pool.Join();
    bool ok = (ordre[0][0] == 'h') && (ordre[1][0] == 'b');
    std::printf("%s soumise en premier : obtenu %s puis %s, attendu haute puis basse %s\n",
                basseDAbord ? "basse" : "haute", ordre[0], ordre[1], ok ? "OK" : "ECHEC");
}

int main()
{
    Essai(true);
    Essai(false);
    return 0;
}
