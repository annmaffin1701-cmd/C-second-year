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
    std::array<Photo*, 5> photos{};
};

struct Album
{
    std::array<Photo*, 3> photos{};

};

void Assign1(Photo* photo, Biblioteca& biblioteca, int index)
{
    biblioteca.photos[index] = photo;
}

void Assign(Biblioteca& biblioteca, Album& album, int libraryIndex, int albumIndex)
{
    album.photos[albumIndex] = biblioteca.photos[libraryIndex];
}

void Change(Album& album, int index)
{
    Photo& photo = *album.photos[index];

    int temp = photo.width;
    photo.width = photo.height;
    photo.height = temp;
}

int main()
{
    Photo photo1{1920, 1080};
    Photo photo2{800, 600};
    Photo photo3{1200, 800};
    Photo photo4{900, 700};
    Photo photo5{700, 900};

    Biblioteca library{};

    Album album1{};
    Album album2{};

    
    Assign1(&photo1, library, 0);
    Assign1(&photo2, library, 1);
    Assign1(&photo3, library, 2);
    Assign1(&photo4, library, 3);
    Assign1(&photo5, library, 4);

   
    Assign(library, album1, 0, 0);
    Assign(library, album1, 1, 1);
    Assign(library, album1, 2, 2);


    Assign(library, album2, 2, 0);
    Assign(library, album2, 3, 1);
    Assign(library, album2, 4, 2);

    Change(album1, 2);


    std::cout << "Biblioteka: "
              << library.photos[2]->width << " x "
              << library.photos[2]->height << '\n';

    std::cout << "Album 1: "
              << album1.photos[2]->width << " x "
              << album1.photos[2]->height << '\n';

    std::cout << "Album 2: "
              << album2.photos[0]->width << " x "
              << album2.photos[0]->height << '\n';

    return 0;
}

