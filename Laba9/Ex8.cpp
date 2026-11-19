//В поезде есть три вагона, у каждого из которых есть вместимость
// и количество пассажиров. 
//Переместите как можно больше пассажиров из одного выбранного вагона в другой 
// выведите число свободных мест в обоих вагонах.

#include <iostream>
#include <array>
#include <algorithm>

struct Vagon
{
    int vmestimosti;
    int pasengerNow;
};

// Перемещение пассажиров из одного вагона в другой
void Peremesenie(Vagon* priem, Vagon* istochnik)
{
    // Сколько свободных мест есть в принимающем вагоне
    int svobodno = priem->vmestimosti - priem->pasengerNow;

    // Сколько пассажиров можно забрать из вагона-источника
    int dostupno = istochnik->pasengerNow;

    // Выбираем максимальное количество пассажиров,
    // которое можно переместить
    int peremesatit = std::min(svobodno, dostupno);

    // Обновляем количество пассажиров в обоих вагонах
    priem->pasengerNow += peremesatit;
    istochnik->pasengerNow -= peremesatit;
}

int main()
{
    // Создаём три вагона с вместимостью 10 мест
    // и разным количеством пассажиров
    std::array<Vagon, 3> vagoni{
        Vagon{10, 6},
        Vagon{10, 5},
        Vagon{10, 3}
    };

    int priem;
    int istochnik;

    std::cout << "Vvedite nomer vagona-priemnika (0-2): ";
    std::cin >> priem;

    std::cout << "Vvedite nomer vagona-istochnika (0-2): ";
    std::cin >> istochnik;

    // Проверяем правильность введённых номеров
    if (priem < 0 || priem >= 3 ||
        istochnik < 0 || istochnik >= 3 ||
        priem == istochnik)
    {
        std::cout << "Oshibka: neverno vvedeny nomera vagonov!" << std::endl;
        return 1;
    }

    // Выполняем перемещение пассажиров
    Peremesenie(&vagoni[priem], &vagoni[istochnik]);

    // Выводим количество свободных мест в обоих вагонах
    std::cout << "Svobodnyh mest v vagone-priemnike: "
              << vagoni[priem].vmestimosti - vagoni[priem].pasengerNow
              << std::endl;

    std::cout << "Svobodnyh mest v vagone-istochnike: "
              << vagoni[istochnik].vmestimosti - vagoni[istochnik].pasengerNow
              << std::endl;

    // Тест 1
    {
        Vagon a{10, 6};
        Vagon b{10, 5};

        Peremesenie(&a, &b);

        // Ожидаем: в первом вагоне 10, во втором 1
        if (a.pasengerNow == 10 && b.pasengerNow == 1)
            std::cout << "Test 1 passed" << std::endl;
        else
            std::cout << "Test 1 failed" << std::endl;
    }

    // Тест 2
    {
        Vagon a{10, 2};
        Vagon b{10, 8};

        Peremesenie(&a, &b);

        // Ожидаем: в первом вагоне 10, во втором 0
        if (a.pasengerNow == 10 && b.pasengerNow == 0)
            std::cout << "Test 2 passed" << std::endl;
        else
            std::cout << "Test 2 failed" << std::endl;
    }

    // Тест 3
    {
        Vagon a{10, 5};
        Vagon b{10, 3};

        Peremesenie(&a, &b);

        // Ожидаем: в первом вагоне 8, во втором 0
        if (a.pasengerNow == 8 && b.pasengerNow == 0)
            std::cout << "Test 3 passed" << std::endl;
        else
            std::cout << "Test 3 failed" << std::endl;
    }

    return 0;
}
