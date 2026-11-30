//Если количество яблок больше 5, количество груш меньше 8 
//и количество апельсинов ровно в 2 раза больше чем количество яблок,
//напечатайте на экран “Hello”.

//Сделайте временную переменную с результатом выражения. 
//Проверяйте ее в if.

//Сделайте по временной переменной для каждого из подусловий. 
//Вычисляйте общее условие, используя эти подусловия.

//Объявите временные переменные подусловий в блоке, 
//чтобы эти переменные не были видны за пределами блока. 

//Используйте внешнее условие вне блока (блок существует для инициализации общего условия).

//Разрешается также из этого блока сделать функцию.
//Зарефакторьте 3 переменные с количеством фруктов в одну структуру (FruitCounts) с 3 полями, 
//по одному для каждого типа фруктов. Переделайте код, чтобы везде использовалась эта структура.
#include <iostream>

struct FruitCounts
{
    int apples;
    int pears;
    int oranges;
};

int main()
{
    FruitCounts fruits {};

    std::cout << "Apples:";
    std::cin >> fruits.apples;

    std::cout << "Pears:";
    std::cin >> fruits.pears;

    std::cout << "Oranges:";
    std::cin >> fruits.oranges;

    bool condition;

    {
        const bool enoughApples = fruits.apples > 5;
        const bool enoughPears = fruits.pears < 8;
        const bool enoughOranges = fruits.oranges == fruits.apples * 2;

        condition = enoughApples && enoughPears && enoughOranges;
    }

    if (condition)
    {
        std::cout << "Hello" << std::endl;
    }

    return 0;
}
