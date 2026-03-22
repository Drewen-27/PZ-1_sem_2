#include <iostream>
#include <windows.h>
#include <stdio.h>
#include "DinoBaraClass.h"

using namespace std;

//глобальную функцию для записи компонентного массива в файл;
void write2file(DinoBaraClass* dMas) {
    // stdio.h
    FILE* textFile;
    fopen_s(&textFile, "tetFile.txt", "w+");
    if (textFile) {
        int size = dMas->getSize();
        for (int i = 0; i < size; i++)
            fprintf(textFile, "%d %\n", dMas->getElement(i));
        fclose(textFile);
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Практическая работа 1\n";
    //5
    //DinoBaraClass d2002(7);
    //d2002.display();
    //*d2002;
    //d2002.display();
    

    
    // 5
    //Изменение знака элементов 
    // компонентного массива на противоположный
    //DinoBaraClass yarik(3);
    //yarik.display();
    //- yarik;
    //yarik.display();

   ;


    // 5 вариант 
    // 1 - Изменение знака элементов компонентного 
    // массива на противоположный
    DinoBaraClass megaAndr(7);
    megaAndr.display();
    -megaAndr;
    megaAndr.display();
    // 2 < Сравнение по сумме элементов компонентных массивов
    DinoBaraClass megaDrewen(7);
    bool forwardAaa = megaAndr < megaDrewen;
    cout << endl << " 0_0 " << forwardAaa;
    //3 Поэлементное целочисленное деление элементов компонентных массивов
    DinoBaraClass megamega1(5);
    DinoBaraClass megamega2(5);
    cout << "\n Проверка оператора /" << endl;
    cout << "Первый массив:";
    megamega1.display();
    cout << "Второй массив:";
    megamega2.display();
    DinoBaraClass megamegaResult = megamega1 / megamega2;
    cout << "Результат деления:";
    megamegaResult.display();
}


