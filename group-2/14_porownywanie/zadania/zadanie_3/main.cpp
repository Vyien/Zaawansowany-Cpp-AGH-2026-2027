#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Zadanie 3 – Ranking plaż Zagłębia (bez wody)
//
// Mniejsza plaża w sensie operatora < oznacza WYŻSZE miejsce w rankingu.
//
// (a) Plaza: własny operator<=> zwracający std::weak_ordering
//     (piasek malejąco, potem nazwa rosnąco, ma_wode pomijamy).
// (b) Plaza: operator== zgodny z <=> (nazwa i piasek, bez ma_wode).
//     Własny <=> nie generuje == automatycznie.
// (c) miejsce_w_rankingu: miejsce plaży o danej nazwie (liczone od 1) albo -1.
// ---------------------------------------------------------------------------

struct Plaza {
    std::string nazwa;
    int piasek_m2;
    bool ma_wode; // w rankingu ignorowane

    // TODO: (a) std::weak_ordering operator<=>(const Plaza&) const
    //       krok 1: piasek malejąco (odwróć argumenty: inna.piasek_m2 <=> piasek_m2)
    //       krok 2: gdy remis, nazwa rosnąco; ma_wode pomijamy

    // TODO: (b) bool operator==(const Plaza&) const, zgodny z <=> (bez ma_wode)
};

int miejsce_w_rankingu(std::vector<Plaza> plaze, const std::string& nazwa) {
    // TODO: (c) posortuj plaze (std::ranges::sort), znajdź po nazwie
    //       (std::ranges::find z projekcją &Plaza::nazwa) i zwróć miejsce od 1, a gdy brak: -1.
    static_cast<void>(plaze); // usuń tę linię po implementacji
    static_cast<void>(nazwa); // usuń tę linię po implementacji
    return -1;
}

// ---------------------------------------------------------------------------
// Testy - NIE MODYFIKUJ
// ---------------------------------------------------------------------------
namespace {
int zaliczone = 0;
int wszystkie = 0;

void sprawdz(bool warunek, const std::string& opis) {
    ++wszystkie;
    if (warunek) {
        ++zaliczone;
    }
    std::cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << '\n';
}

// Pomocnicze: gdy operator jeszcze nie istnieje, zwracają false zamiast błędu
// kompilacji. Dzięki temu szkielet kompiluje się od razu.
template <class A, class B>
bool rowne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a == b; }) { return a == b; } else { return false; }
}
template <class A, class B>
bool rozne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a != b; }) { return a != b; } else { return false; }
}
template <class A, class B>
bool mniejsze([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a < b; }) { return a < b; } else { return false; }
}
template <class A, class B>
bool mniejsze_rowne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a <= b; }) { return a <= b; } else { return false; }
}
template <class A, class B>
bool wieksze([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a > b; }) { return a > b; } else { return false; }
}
template <class A, class B>
bool wieksze_rowne([[maybe_unused]] const A& a, [[maybe_unused]] const B& b) {
    if constexpr (requires { a >= b; }) { return a >= b; } else { return false; }
}
template <class A, class B, class Kat>
bool uporzadkowanie([[maybe_unused]] const A& a, [[maybe_unused]] const B& b, [[maybe_unused]] Kat oczekiwane) {
    if constexpr (requires { (a <=> b) == oczekiwane; }) { return (a <=> b) == oczekiwane; } else { return false; }
}
template <class T, class Kat>
bool kategoria_to() {
    if constexpr (requires(const T& x) { x <=> x; }) {
        return std::is_same_v<decltype(std::declval<const T&>() <=> std::declval<const T&>()), Kat>;
    } else {
        return false;
    }
}
} // namespace

int main() {
    const Plaza centrum{"Wielka Plaza (w srodku miasta)", 5000, false};
    const Plaza bedzin{"Plaza Bedzin", 3000, false};
    const Plaza bedzin_z_woda{"Plaza Bedzin", 3000, true}; // ta sama, tylko "z woda"
    const Plaza stawiki{"Stawiki", 3000, true};
    const Plaza pogoria{"Pogoria III", 1200, true};

    sprawdz(kategoria_to<Plaza, std::weak_ordering>(), "operator<=> zwraca weak_ordering");
    sprawdz(mniejsze(centrum, bedzin), "wiecej piasku = wyzej (centrum < Bedzin)");
    sprawdz(wieksze(pogoria, stawiki), "mniej piasku = nizej (Pogoria > Stawiki)");
    sprawdz(mniejsze(bedzin, stawiki), "remis piasku -> nazwa rosnaco (Plaza Bedzin < Stawiki)");
    sprawdz(uporzadkowanie(bedzin, bedzin_z_woda, std::weak_ordering::equivalent),
            "Bedzin z woda i bez wody -> equivalent");
    sprawdz(rowne(bedzin, bedzin_z_woda), "woda nie ma znaczenia: operator== daje true");
    sprawdz(rozne(bedzin, stawiki), "Plaza Bedzin != Stawiki");

    const std::vector<Plaza> plaze{pogoria, stawiki, centrum, bedzin};
    sprawdz(miejsce_w_rankingu(plaze, "Wielka Plaza (w srodku miasta)") == 1, "Wielka Plaza na miejscu 1");
    sprawdz(miejsce_w_rankingu(plaze, "Plaza Bedzin") == 2, "Plaza Bedzin na miejscu 2");
    sprawdz(miejsce_w_rankingu(plaze, "Stawiki") == 3, "Stawiki na miejscu 3");
    sprawdz(miejsce_w_rankingu(plaze, "Pogoria III") == 4, "Pogoria III na miejscu 4");
    sprawdz(miejsce_w_rankingu(plaze, "Morze Baltyckie") == -1, "Morze Baltyckie -> -1 (za daleko)");
    sprawdz(miejsce_w_rankingu({}, "Plaza Bedzin") == -1, "pusty ranking -> -1");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
