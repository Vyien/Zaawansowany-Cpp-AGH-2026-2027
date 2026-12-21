#include <algorithm>
#include <compare>
#include <iostream>
#include <iterator>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Zadanie 4 – Powrót z Katowic: jak wrócić do Zagłębia
//
// Pora wracać do Zagłębia. Do wyboru są m.in. 808 (Huta Katowice, która jest w Dąbrowie Górniczej),
// M4 (Zagórze w Sosnowcu) i 813 (Pogoń w Sosnowcu). Każdy sposób ma czas
// (minuty) i koszt (zł). Dojazd A jest LEPSZY od B, gdy jest nie gorszy pod
// żadnym względem (czas i koszt nie większe) i choć w jednym ostro lepszy.
// 808 jest szybsza, ale droższa niż M4, więc tych dwóch NIE da się
// porównać (unordered). Mamy tu więc porządek częściowy.
//
// Mniejszy w sensie operatora < oznacza LEPSZY dojazd (dominuje).
//
// (a) Polaczenie: operator<=> zwracający std::partial_ordering:
//       oba pola równe -> equivalent; czas i koszt oba <= -> less;
//       oba >= -> greater; w pozostałych przypadkach -> unordered.
//     Pole nazwa jest ignorowane.
// (b) Polaczenie: operator== zgodny z <=> (czas i koszt, bez nazwy).
// (c) pareto: oferty, których nic nie dominuje (żadna inna nie jest od nich
//     mniejsza), w oryginalnej kolejności. NIE sortuj: przy porządku częściowym
//     std::sort to UB. Uwaga: !(a < b) NIE oznacza a >= b, bo bywa unordered.
// (d) Portfel: porównania z int w obie strony (portfel >= 4 oraz 4 <= portfel).
// ---------------------------------------------------------------------------

struct Polaczenie {
    std::string nazwa;
    int czas_min;
    int koszt_zl;

    // TODO: (a) std::partial_ordering operator<=>(const Polaczenie&) const
    //       porównaj osobno czas i koszt, potem: equivalent / less / greater / unordered

    // TODO: (b) bool operator==(const Polaczenie&) const (czas i koszt, bez nazwy)
};

std::vector<Polaczenie> pareto(const std::vector<Polaczenie>& oferty) {
    // TODO: (c) przepisz oferty, których nic nie dominuje, std::ranges::copy_if
    //       z std::back_inserter; w lambdzie użyj std::ranges::none_of i samego operatora <.
    static_cast<void>(oferty); // usuń tę linię po implementacji
    return {};
}

class Portfel {
    int zlote_;

public:
    explicit Portfel(int zlote) : zlote_(zlote) {}

    auto operator<=>(const Portfel&) const = default;

    // TODO: (d) std::strong_ordering operator<=>(int) const
    // TODO: (d) bool operator==(int) const
};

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
    const Polaczenie m4{"M4 (Zagorze)", 40, 6};
    const Polaczenie a808{"808 (Huta Katowice, DG)", 20, 15};
    const Polaczenie opoznione{"808 z opoznieniem", 35, 15};
    const Polaczenie uber{"Uber", 45, 20};
    const Polaczenie a813{"813 (Pogon)", 15, 60};
    const Polaczenie rower{"Rower", 70, 0};
    const Polaczenie a808_bis{"Ta sama 808, inna nazwa", 20, 15};

    sprawdz(kategoria_to<Polaczenie, std::partial_ordering>(), "operator<=> zwraca partial_ordering");
    sprawdz(uporzadkowanie(a808, m4, std::partial_ordering::unordered) && !mniejsze(a808, m4) &&
                !wieksze(a808, m4) && !mniejsze_rowne(a808, m4) &&
                !wieksze_rowne(a808, m4) && !rowne(a808, m4),
            "808 vs M4: unordered, a <, >, <=, >=, == daja false");
    sprawdz(mniejsze(a808, opoznione), "808 < 808 z opoznieniem (dominuje)");
    sprawdz(wieksze(opoznione, a808), "808 z opoznieniem > 808");
    sprawdz(mniejsze(m4, uber), "M4 < Uber (M4 jest szybsze i tansze)");
    sprawdz(uporzadkowanie(a808, a808_bis, std::partial_ordering::equivalent) && rowne(a808, a808_bis),
            "ten sam czas i koszt, inna nazwa -> equivalent i ==");
    sprawdz(rozne(a808, a813), "808 != 813");

    const std::vector<Polaczenie> oferty{m4, a808, uber, opoznione, a813, rower};
    const auto front = pareto(oferty);
    std::cout << "Pareto:";
    for (const auto& p : front) {
        std::cout << " [" << p.nazwa << ']';
    }
    std::cout << '\n';
    sprawdz(front.size() == 4 && front[0].nazwa == "M4 (Zagorze)" && front[1].nazwa == "808 (Huta Katowice, DG)" &&
                front[2].nazwa == "813 (Pogon)" && front[3].nazwa == "Rower",
            "pareto: M4 (Zagorze), 808 (Huta Katowice, DG), 813 (Pogon), Rower (w oryginalnej kolejnosci)");
    sprawdz(pareto({}).empty(), "pareto pustej listy -> pusta");
    sprawdz(pareto({a808, a808_bis}).size() == 2, "dwie rownowazne oferty: obie zostaja");

    const Portfel portfel{8};
    sprawdz(wieksze_rowne(portfel, 4), "portfel >= 4 (stac mnie na bilet)");
    sprawdz(mniejsze_rowne(4, portfel), "4 <= portfel (odwrocone automatycznie)");
    sprawdz(rowne(portfel, 8), "portfel == 8");
    sprawdz(rowne(8, portfel), "8 == portfel (odwrocone)");
    sprawdz(rozne(portfel, 0), "portfel != 0");
    sprawdz(mniejsze(portfel, 10), "portfel < 10");
    sprawdz(wieksze(10, portfel), "10 > portfel (odwrocone)");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}

