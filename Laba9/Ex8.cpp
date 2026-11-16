//В поезде есть три вагона, у каждого из которых есть вместимость
// и количество пассажиров. 
//Переместите как можно больше пассажиров из одного выбранного вагона в другой 
// выведите число свободных мест в обоих вагонах.


#include <array>
#include <iostream>
#include <algorithm>
#include <cstddef>
#include <cassert>

struct Vagon
{
int vmestimosti;
int pasengerNow;
};

//void Peremesenie (Vagon* bratipasengers, Vagon* clastipasengers)

    // 0 5  ->  0 5         max 5   dostupno 0   -> 0
    // 2 5  ->  0 7         max 5   2   -> 2
    // 2 0  ->  0 2         max 10  2   -> 2
    // 6 5  ->  1 10        max 5  6 -> 5
    // 10 6 ->  6 10        max 4  10 -> 4
    // 10 10 -> 10 10       max 0 10 -> 0
//int svobodno = clastipasengers-> vmestimosti - clastipasengers-> pasengerNow;
//int maxMojnoPeremestiti = svobodno;
//int dostupnodlyaperenosa = bratipasengers->pasengerNow;
//int peremesati = std::min(maxMojnoPeremestiti, dostupnodlyaperenosa);
//bratipasengers->pasengerNow +=  mozhnoPeremestit;
//bratipasengers->pasengerNow += mozhnoPeremestit;
//clastipasengers->pasengerNow -= mozhnoPeremestit;
void Peremesenie(Vagon* priem, Vagon* istochnik)
{
int svobodno = priem->vmestimosti - priem->pasengerNow;
int dostupno = istochnik->pasengerNow;

int peremesatit = std::min(svobodno, dostupno);

priem->pasengerNow += peremesatit;
istochnik->pasengerNow -= peremesatit;
}


int main() {

//std::array<Vagon, 3> vagoni{
 //Vagon{.vmestimosti = 10, .pasengerNow = 6 },
 //Vagon{.vmestimosti = 10, .pasengerNow = 5 },
 //Vagon{.vmestimosti = 10, .pasengerNow = 3 },

 std::array<Vagon, 3> vagoni{
Vagon{10, 6},
Vagon{10, 5},
Vagon{10, 3}
};

// Выбор вагонов
int priem, istochnik;

std::cout << "Vyberite vagon dlya priema (0-2): ";
std::cin >> priem;

std::cout << "Vyberite vagon-istochnik (0-2): ";
std::cin >> istochnik;

if (priem < 0 || priem > 2 ||
    istochnik < 0
  istochnik > 2 
    priem == istochnik)
{
    std::cout << "Oshibka vybora vagonov!\n";
    return 0;
}

Peremesenie(&vagoni[priem], &vagoni[istochnik]);

// Вывод свободных мест
std::cout << "Svobodnye mesta:\n";

std::cout << "Vagon " << priem << ": "
          << vagoni[priem].vmestimosti - vagoni[priem].pasengerNow
          << '\n';

std::cout << "Vagon " << istochnik << ": "
          << vagoni[istochnik].vmestimosti - vagoni[istochnik].pasengerNow
          << '\n';

return 0;

    // Тест 2
    {
        Vagon a{10, 2};
        Vagon b{10, 5};

        Peremesenie(&a, &b);

        assert(a.pasengerNow == 7);
        assert(b.pasengerNow == 0);
        assert(a.vmestimosti - a.pasengerNow == 3);
        assert(b.vmestimosti - b.pasengerNow == 10);
    }

    // Тест 3
    {
        Vagon a{10, 2};
        Vagon b{10, 0};

        Peremesenie(&a, &b);

        assert(a.pasengerNow == 2);
        assert(b.pasengerNow == 0);
    }

    // Тест 4
    {
        Vagon a{10, 6};
        Vagon b{10, 5};

        Peremesenie(&a, &b);

        assert(a.pasengerNow == 10);
        assert(b.pasengerNow == 1);
        assert(a.vmestimosti - a.pasengerNow == 0);
        assert(b.vmestimosti - b.pasengerNow == 9);
    }

    // Тест 5
    {
        Vagon a{10, 10};
        Vagon b{10, 6};

        Peremesenie(&a, &b);

        assert(a.pasengerNow == 10);
        assert(b.pasengerNow == 6);
    }

    // Тест 6
    {
        Vagon a{10, 10};
        Vagon b{10, 10};

        Peremesenie(&a, &b);

        assert(a.pasengerNow == 10);
        assert(b.pasengerNow == 10);
    }

    std::cout << "All tests passed!\n";
}
}