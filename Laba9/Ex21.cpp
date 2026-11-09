// 21. Два альбома ссылаются каждый на три фотографии из общей библиотеки;
// у каждой фотографии есть ширина и высота.
// Одна фотография из библиотеки есть в обоих альбомах.
// Поверните её через заданную позицию в альбоме,
// поменяв местами ширину и высоту. Поворот изменяет фотографию в библиотеке;
// покажите новые размеры через другой альбом.

#include <array>
#include <iostream>
#include <algorithm>
#include <cstddef>

struct Photo
{
    int width;
    int height;
};

struct Biblioteca
{
    std::array<Photo, 5> photos{};
};

struct Album
{
    std::array<Photo*, 3> photos{};
};

// Назначаем фотографию в выбранную ячейку альбома
void Assign(Photo* photo, Album& album, int index)
{
    album.photos[index] = photo;
}

// Меняем местами ширину и высоту фотографии
void Change(Album& album, int index)
{
    Photo& photo = *album.photos[index];

    int temp = photo.width;
    photo.width = photo.height;
    photo.height = temp;
}

int main()
{
    Biblioteca library{{
        {
            {1920, 1080},
            {800, 600},
            {1200, 800},
            {900, 700},
            {1600, 900}
        }
    }};

    Album album1{};
    Album album2{};

    // Заполняем первый альбом
    Assign(&library.photos[0], album1, 0);
    Assign(&library.photos[1], album1, 1);
    Assign(&library.photos[2], album1, 2);

    // Заполняем второй альбом
    Assign(&library.photos[2], album2, 0);
    Assign(&library.photos[3], album2, 1);
    Assign(&library.photos[4], album2, 2);

    // Поворачиваем третью фотографию первого альбома
    Change(album1, 2);

    // Показываем размеры фотографии в библиотеке
    std::cout << "Biblioteka: "
              << library.photos[2].width << " x "
              << library.photos[2].height << '\n';

  std::cout << "Album 1: "
              << album1.photos[2]->width << " x "
              << album1.photos[2]->height << '\n';

    // Показываем размеры той же фотографии через второй альбом
    std::cout << "Album 2: "
              << album2.photos[0]->width << " x "
              << album2.photos[0]->height << '\n';

    return 0;
}
