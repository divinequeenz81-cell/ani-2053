#include "Dames/NkDamesRegles.h"
#include <iostream>
using namespace nkentseu;
using namespace nkentseu::jeux;
struct Resultat { int coups, blancs, noirs; NkDamesCamp gagnant; bool ok; };
Resultat JouerPartie() {
    NkDamesPartie p;
    int n = 0;
    bool refuse = false;
    NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
    while (!p.EstTerminee(gagnant) && n < 1000) {
        NkVector<NkDamesCoup> coups;
        p.CoupsLegaux(coups);
        if (coups.Size() == 0 || !p.Jouer(coups[0])) { refuse = true; break; }
        ++n;
    }
    bool finie = p.EstTerminee(gagnant);
    NkVector<NkDamesCoup> restants;
    p.CoupsLegaux(restants);
    bool ok = !refuse && finie && restants.Size() == 0 && gagnant != p.Trait();
    return {n, p.CompterPieces(NkDamesCamp::NK_BLANC), p.CompterPieces(NkDamesCamp::NK_NOIR), gagnant, ok};
}
int main() {
    Resultat a = JouerPartie(), b = JouerPartie();
    const char *g = a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR";
    std::cout << (a.ok ? "partie : " : "ECHEC : ") << a.coups << " coups, blancs " << a.blancs << " pieces, noirs " << a.noirs << " pieces, gagnant " << g << (a.ok ? " OK\n" : " ECHEC\n");
    bool identique = b.ok && a.coups == b.coups && a.blancs == b.blancs && a.noirs == b.noirs && a.gagnant == b.gagnant;
    std::cout << (identique ? "rejouee : identique OK\n" : "rejouee : differente ECHEC\n");
    if (a.ok && identique) { std::cout << "TOUS LES TESTS PASSENT\n"; return 0; }
    std::cout << "ECHEC\n"; return 1;
}
