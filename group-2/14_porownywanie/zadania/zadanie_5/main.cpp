#include <algorithm>
#include <compare>
#include <iostream>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Zadanie 5 – Harmonogram wiecznych remontów w Sosnowcu
//
// Klasa `Termin` ma tylko `==` i `<`, bez `<=>`, i nie wolno jej zmieniać.
// Zgłoszenia sortujemy po kolei: termin, numer ulicy/priorytet, opis problemu.
//
// Uzupełnij w `main.cpp`:
// (a) Zgloszenie: operator<=> z = default i jawną kategorią std::strong_ordering.
//     Z auto byłby usunięty, bo Termin nie ma <=>; z jawną kategorią kompilator zsyntetyzuje go ze starych == i <.
//     Operator == pojawi się sam.
// (b) najblizsza_katastrofa: harmonogram jest posortowany.
//     Znajdź pierwsze zgłoszenie o terminie nie wcześniejszym niż teraz wyszukiwaniem binarnym (std::ranges::lower_bound z "sondą" Zgloszenie{teraz, 0, ""}).
//     Gdy takiego nie ma, zwróć std::nullopt.
// (c) unikalne: zwróć posortowany wektor bez powtórzeń (std::ranges::sort,
//     potem std::ranges::unique i erase). Pamiętaj, że algorytmy std::ranges nie zmieniają rozmiaru kontenera.
// (d) kolejnosc: dla pary zgłoszeń zwróć "wczesniej", "tak samo" albo "pozniej". Użyj std::is_lt i std::is_eq na wyniku <=>.
// ---------------------------------------------------------------------------

// Stary kod z C++17 - NIE MODYFIKUJ
class Termin {
    int minuty_;

public:
    Termin(int godz, int min) : minuty_(godz * 60 + min) {}
    bool operator==(const Termin& inny) const { return minuty_ == inny.minuty_; }
    bool operator<(const Termin& inny) const { return minuty_ < inny.minuty_; }
};

struct Zgloszenie {
    Termin termin;
    int priorytet;
    std::string opis;

    // TODO: (a) std::strong_ordering operator<=>(const Zgloszenie&) const = default;
};

std::optional<Zgloszenie> najblizsza_katastrofa(const std::vector<Zgloszenie>& harmonogram, Termin teraz) {
    // TODO: (b) std::ranges::lower_bound z "sondą" Zgloszenie{teraz, 0, ""}; gdy wynik == end(): std::nullopt.
    static_cast<void>(harmonogram); // usuń tę linię po implementacji
    static_cast<void>(teraz);       // usuń tę linię po implementacji
    return std::nullopt;
}

std::vector<Zgloszenie> unikalne(std::vector<Zgloszenie> zgloszenia) {
    // TODO: (c) std::ranges::sort, potem std::ranges::unique (zwraca subrange duplikatów) i erase.
    static_cast<void>(zgloszenia); // usuń tę linię po implementacji
    return {};
}

std::string kolejnosc(const Zgloszenie& a, const Zgloszenie& b) {
    // TODO: (d) auto wynik = a <=> b; potem std::is_lt / std::is_eq.
    static_cast<void>(a); // usuń tę linię po implementacji
    static_cast<void>(b); // usuń tę linię po implementacji
    return "";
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
    const std::vector<Zgloszenie> harmonogram{
        {Termin{5, 40}, 4, "Remont na 3 Maja (etap 1 z 47)"},
        {Termin{6, 15}, 7, "Dziura w jezdni na Pogoni"},
        {Termin{6, 15}, 100, "Brak wody na Zagorzu"},
        {Termin{7, 30}, 7, "Zepsuta sygnalizacja przy Patelni"},
        {Termin{23, 50}, 4, "Rozkopanie ronda (bo czemu nie)"},
    };

    sprawdz(kategoria_to<Zgloszenie, std::strong_ordering>(), "operator<=> zwraca strong_ordering");
    sprawdz(mniejsze(harmonogram[0], harmonogram[1]), "05:40 < 06:15 (decyduje termin)");
    sprawdz(mniejsze(harmonogram[1], harmonogram[2]), "ta sama godzina: priorytet 7 < priorytet 100");
    sprawdz(wieksze_rowne(harmonogram[4], harmonogram[3]), "23:50 >= 07:30");
    sprawdz(rowne(harmonogram[1], harmonogram[1]) && rozne(harmonogram[1], harmonogram[2]),
            "== i != dzialaja (== pojawil sie sam)");

    const auto o = najblizsza_katastrofa(harmonogram, Termin{6, 0});
    std::cout << "Najblizsza katastrofa po 06:00: ";
    if (o) {
        std::cout << "priorytet " << o->priorytet << " -> " << o->opis << '\n';
    } else {
        std::cout << "brak\n";
    }
    sprawdz(o && o->priorytet == 7 && o->termin == Termin{6, 15}, "po 06:00 pierwsza jest dziura na Pogoni o 06:15");
    const auto rowno = najblizsza_katastrofa(harmonogram, Termin{6, 15});
    sprawdz(rowno && rowno->priorytet == 7 && rowno->termin == Termin{6, 15},
            "dokladnie o 06:15 -> jeszcze zdazysz wpasc");
    const auto pozno = najblizsza_katastrofa(harmonogram, Termin{7, 31});
    sprawdz(pozno && pozno->termin == Termin{23, 50}, "po 07:31 dopiero nocne rozkopanie ronda");
    sprawdz(!najblizsza_katastrofa(harmonogram, Termin{23, 51}).has_value(),
            "po 23:51 cisza (niemozliwe, ale test przechodzi)");

    const std::vector<Zgloszenie> z_duplikatami{
        harmonogram[2], harmonogram[1], harmonogram[1], harmonogram[0], harmonogram[2]};
    const auto bez = unikalne(z_duplikatami);
    sprawdz(bez.size() == 3 && rowne(bez[0], harmonogram[0]) && rowne(bez[1], harmonogram[1]) &&
                rowne(bez[2], harmonogram[2]),
            "unikalne: 3 zgloszenia, posortowane");
    sprawdz(unikalne({}).empty(), "unikalne pustego -> puste");

    sprawdz(kolejnosc(harmonogram[0], harmonogram[1]) == "wczesniej", "05:40 vs 06:15 -> wczesniej");
    sprawdz(kolejnosc(harmonogram[1], harmonogram[1]) == "tak samo", "to samo zgloszenie -> tak samo");
    sprawdz(kolejnosc(harmonogram[3], harmonogram[2]) == "pozniej", "07:30 vs 06:15 -> pozniej");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
