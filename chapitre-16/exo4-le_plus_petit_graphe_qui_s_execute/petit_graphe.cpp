#include "NKGraph/NkGraphDocument.h"
#include <iostream>
#include <vector>
using namespace nkentseu;
using namespace nkentseu::graph;
using std::cout;

float defaut(NkNodeGraph &g, NkNodeId node, const char *name) {
    const NkGraphValue *v = g.SocketDefault(node, name, NkSocketDir::NK_SocketDir_Input);
    return v && v->numbers.Size() ? v->numbers[0] : 0.f;
}
float evaluer(NkGraphDocument &doc, const NkEvalPlan &plan, NkNodeId addition, NkNodeId afficher) {
    std::vector<float> values(plan.Size(), 0.f);
    float result = 0.f;
    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep &step = plan.steps[i];
        NkNodeGraph &graph = doc.GraphAt(step.graph);
        const NkNode *node = graph.Find(step.node);
        float a = 0.f, b = 0.f, texte = 0.f;
        for (uint32 j = 0; j < step.inputs.Size(); ++j) {
            const NkEvalInput &input = step.inputs[j];
            const NkSocket &socket = node->sockets[static_cast<uint32>(input.dstSocket)];
            if (socket.family == NkSocketFamily::NK_SocketFamily_Exec) continue;
            float v = input.srcStep == NK_EVAL_NO_SOURCE ? defaut(graph, step.node, socket.name.CStr()) : values[input.srcStep];
            if (socket.name == NkString("A")) a = v;
            if (socket.name == NkString("B")) b = v;
            if (socket.name == NkString("texte")) texte = v;
        }
        if (step.node == addition) values[i] = a + b;
        if (step.node == afficher) result = texte;
    }
    return result;
}
int main() {
    NkGraphDocument doc;
    uint32 id = doc.AddGraph("principal");
    doc.SetRoot(id);
    NkNodeGraph &g = doc.GraphAt(id);
    NkTypeId reel = g.RegisterType("reel"), texte = g.RegisterType("texte");
    auto in = NkSocketDir::NK_SocketDir_Input;
    auto out = NkSocketDir::NK_SocketDir_Output;
    auto exec = NkSocketFamily::NK_SocketFamily_Exec;
    NkNodeId evenement = g.AddNode("evenement"), addition = g.AddNode("addition"), afficher = g.AddNode("afficher");
    g.AddSocket(evenement, "apres", reel, out, exec);
    g.AddSocket(addition, "A", reel, in);
    g.AddSocket(addition, "B", reel, in);
    g.AddSocket(addition, "resultat", reel, out);
    g.SetSocketDefault(addition, "A", in, NkValueReal(reel, 2));
    g.SetSocketDefault(addition, "B", in, NkValueReal(reel, 3));
    g.AddSocket(afficher, "avant", reel, in, exec);
    g.AddSocket(afficher, "texte", texte, in);
    NkLinkError execResult = g.Connect(evenement, "apres", afficher, "avant");
    NkLinkError dataResult = g.Connect(addition, "resultat", afficher, "texte");
    NkEvalPlan plan;
    NkPlanError planResult = doc.BuildPlan(plan);
    cout << "connexion execution : " << NkLinkErrorName(execResult) << '\n';
    cout << "connexion donnees : " << NkLinkErrorName(dataResult) << '\n';
    cout << "plan : " << NkPlanErrorName(planResult) << '\n';
    cout << "etapes : " << plan.Size() << '\n';
    cout << "par le graphe : " << evaluer(doc, plan, addition, afficher) << '\n';
    cout << "le noeud seul : " << defaut(g, addition, "A") + defaut(g, addition, "B") << '\n';
    g.AllowConversion(reel, texte);
    NkLinkError fixedLink = g.Connect(addition, "resultat", afficher, "texte");
    NkPlanError fixedPlan = doc.BuildPlan(plan);
    cout << "connexion apres correction : " << NkLinkErrorName(fixedLink) << '\n';
    cout << "plan apres correction : " << NkPlanErrorName(fixedPlan) << '\n';
    cout << "apres correction : " << evaluer(doc, plan, addition, afficher) << '\n';
}
