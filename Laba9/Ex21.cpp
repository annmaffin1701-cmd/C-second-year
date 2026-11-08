// 21. Два альбома ссылаются каждый на три фотографии из общей библиотеки;
//у каждой фотографии есть ширина и высота. 
//Одна фотография из библиотеки есть в обоих альбомах.
// Поверните её через заданную позицию в альбоме, 
//поменяв местами ширину и высоту. Поворот изменяет фотографию в библиотеке; 
//покажите новые размеры через другой альбом.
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
    std::array<Photo, 3> photo{};
    Photo* photo{};
};

struct Alubum
{
  std::array<Photo, 3> biblioteca{};
};

void Turn(Photo* photo, Album& album, std::size_t index)
{
    album.photo[index].photo = photo;
}

void Change(Alubum& album, std::size_t index)
{
    Photo& photo = *album.photo[index].photo;
    int a = photo->photo[firstIndex].wight; 
    int b = photo->photo[secondIndex].height;
    int temp = a; 
    a = b;
    b = temp;
    photo. = std::max(0, photo.wight);
    photo. = std::max(0, photo.height);
}

int main()
{
    std::array<Photo, 3> biblioteca{{
        {1920},
        {1080}
    }};

    Alubum album{};

    Change(&biblioteca[0], photo.wight, 1);
    Change(&biblioteca[0], photo.height, 1);

    Turn(photo, 1, 10);

    std::cout << "Фотография : "
              << biblioteca[0].photo.wight << '\n';
               << biblioteca[0].photo.height << '\n';

    std::cout << "Фотоальбом 1: "
              << album.photo[1].photo->wight << '\n';
                << album.photo[1].photo->height << '\n';

    std::cout << "Фотоальбом 2: "
             << album.photo[1].photo->wight << '\n';
                << album.photo[1].photo->height << '\n';

    return 0;
}
