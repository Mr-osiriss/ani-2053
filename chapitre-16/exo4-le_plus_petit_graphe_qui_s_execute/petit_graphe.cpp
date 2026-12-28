// Le plus petit graphe : un evenement, une addition, un affichage.
// Le coeur NKGraph verifie et ordonne ; la boucle qui calcule est ecrite ici.
#include "NKGraph/NkGraphDocument.h"

#include <cstdio>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::graph;

static const NkSocketDir ENTREE = NkSocketDir::NK_SocketDir_Input;
static const NkSocketDir SORTIE = NkSocketDir::NK_SocketDir_Output;
static const NkSocketFamily EXEC = NkSocketFamily::NK_SocketFamily_Exec;

// Construit les trois noeuds dans la racine du document et rend l'addition.
// Avec `corrige`, le programme declare en plus qu'un reel peut alimenter un texte.
static NkNodeId Construire(NkGraphDocument &doc, bool corrige) {
    const uint32 racine = doc.AddGraph("principal");
    doc.SetRoot(racine);
    NkNodeGraph &g = doc.GraphAt(racine);
    const NkTypeId reel = g.RegisterType("reel");
    const NkTypeId texte = g.RegisterType("texte");
    if (corrige) {
        g.AllowConversion(reel, texte);
    }

    const NkNodeId evenement = g.AddNode("evenement");
    const NkNodeId addition = g.AddNode("addition");
    const NkNodeId afficher = g.AddNode("afficher");
    bool pose = g.AddSocket(evenement, "apres", reel, SORTIE, EXEC);
    pose = g.AddSocket(addition, "A", reel, ENTREE) && pose;
    pose = g.AddSocket(addition, "B", reel, ENTREE) && pose;
    pose = g.AddSocket(addition, "resultat", reel, SORTIE) && pose;
    pose = g.AddSocket(afficher, "avant", reel, ENTREE, EXEC) && pose;
    pose = g.AddSocket(afficher, "texte", texte, ENTREE) && pose;
    pose = g.SetSocketDefault(addition, "A", ENTREE, NkValueReal(reel, 2.0f)) && pose;
    pose = g.SetSocketDefault(addition, "B", ENTREE, NkValueReal(reel, 3.0f)) && pose;
    std::printf("prises et valeurs par defaut : %s\n", pose ? "ok" : "REFUSEES");

    const NkLinkError ordre = g.Connect(evenement, "apres", afficher, "avant");
    std::printf("Connect apres vers avant : %s\n", NkLinkErrorName(ordre));
    const NkLinkError donnee = g.Connect(addition, "resultat", afficher, "texte");
    std::printf("Connect resultat vers texte : %s\n", NkLinkErrorName(donnee));
    return addition;
}

// La valeur par defaut d'une entree libre, sinon 0.
static float32 ValeurParDefaut(const NkNodeGraph &g, NkNodeId noeud, const char *prise) {
    const NkGraphValue *v = g.SocketDefault(noeud, prise, ENTREE);
    if (v != nullptr && v->IsSet() && v->numbers.Size() > 0) {
        return v->numbers[0];
    }
    return 0.0f;
}

// Parcourt le plan dans l'ordre et rend ce qui arrive sur la prise `texte` de l'affichage.
static float32 Executer(const NkGraphDocument &doc, const NkEvalPlan &plan) {
    std::vector<float32> produit(plan.Size(), 0.0f);
    float32 affiche = 0.0f;
    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep &etape = plan.steps[i];
        const NkNodeGraph &g = doc.GraphAt(etape.graph);
        const NkNode *noeud = g.Find(etape.node);
        float32 somme = 0.0f;
        for (uint32 k = 0; k < static_cast<uint32>(etape.inputs.Size()); ++k) {
            const NkEvalInput &entree = etape.inputs[k];
            const NkSocket &prise = noeud->sockets[static_cast<uint32>(entree.dstSocket)];
            if (prise.family == EXEC) {
                continue;
            }
            float32 valeur = 0.0f;
            if (entree.srcStep == NK_EVAL_NO_SOURCE) {
                valeur = ValeurParDefaut(g, etape.node, prise.name.CStr());
            } else {
                valeur = produit[entree.srcStep];
            }
            somme += valeur;
        }
        if (noeud->type == NkString("addition")) {
            produit[i] = somme;
        } else if (noeud->type == NkString("afficher")) {
            affiche = somme;
        }
    }
    return affiche;
}

// Demande le plan, dit ce que le coeur en pense, puis l'execute.
static float32 PlanifierEtExecuter(const NkGraphDocument &doc) {
    NkEvalPlan plan;
    const NkPlanError erreur = doc.BuildPlan(plan);
    std::printf("BuildPlan : %s\n", NkPlanErrorName(erreur));
    std::printf("etapes du plan : %u\n", static_cast<unsigned>(plan.Size()));
    return Executer(doc, plan);
}

int main() {
    // 1. Le graphe tel que l'enonce le decrit.
    NkGraphDocument doc;
    const NkNodeId addition = Construire(doc, false);
    const float32 parLeGraphe = PlanifierEtExecuter(doc);
    std::printf("par le graphe : %g\n", parLeGraphe);

    // 2. L'addition seule, avec ses deux valeurs par defaut.
    const NkNodeGraph &g = doc.GraphAt(doc.Root());
    const float32 seul = ValeurParDefaut(g, addition, "A") + ValeurParDefaut(g, addition, "B");
    std::printf("le noeud seul : %g\n", seul);

    // 3. Le meme graphe, avec la conversion reel vers texte declaree avant les liens.
    NkGraphDocument docCorrige;
    Construire(docCorrige, true);
    const float32 apres = PlanifierEtExecuter(docCorrige);
    std::printf("apres correction : %g\n", apres);
    return 0;
}
