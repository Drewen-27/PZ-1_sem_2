#pragma once
#include <iostream>
#include <windows.h>
#include <stdio.h>

using namespace std;

//Структура для организации линейного списка
struct node {
    int data; // данные (целое число)
    node* next; // указатель на следующее значение
};

//Формат компонентных данных класса должен обеспечить возможность 
//создания объекта произвольного размера 
// (т.е. моделировать динамический массив). 

// класс динамического массива
class DinoBaraClass
{
private:
    // Компонентные данные класса 
    // должны быть размещены в закрытой части класса.
    node* head; // указатель на первый элемент
    int count;  // счетчик - количество элементов
public:
    // Класс должен содержать конструктор по умолчанию, 
    DinoBaraClass() {
        head=nullptr;
        count=0;
    };
    // конструктор с параметром (параметр конструктора 
    // – количество элементов компонентного массива), 
    DinoBaraClass(int _size) {
        head = nullptr;
        count = 0;
        for (int i = 0; i < _size; i++)
            addElementFront(genNum());
     };
    // конструктор копирования. 
    DinoBaraClass(DinoBaraClass &_other)
    {
        head = nullptr;
        count = 0;
        for (int i = 0; i < _other.count; i++)
            addElementRear(_other.getElement(i));
            //addElementFront(genNum());
    }
    // Кроме того в состав компонентных функций 
    // класса должен входить деструктор.
    ~DinoBaraClass() {
        node* current = head;
        node* prev = nullptr;
        while (current) {
            prev = current;
            current = current->next;
            delete prev;
        }
    };
    /// <summary>
    /// Информация об авторе
    /// </summary>
    void author() {
        cout << endl << "Русаков А.М.";
    }
    /// <summary>
    /// Генерация целых чисел
    /// </summary>
    /// <returns>Целое число -100..100</returns>
    int genNum() {
        // генерация целых чисел 
        // https://learn.microsoft.com/ru-ru/cpp/c-runtime-library/reference/rand
        // fail числа одинаковые ;(
        //srand(time(NULL)); // !!! не помогло
        int rangeMin = -101;
        int rangeMax = 101;
        double r = rand();
        //int num = rand() % (end - start + 1) + start;  // формула  0..100
        int num = ((double) r / RAND_MAX) * (rangeMax - rangeMin) + rangeMin;
        return num;  // -100..100
    };
    /// <summary>
    /// Функция добавления элемента (в начало списка)
    /// </summary>
    /// <param name="data">значение (целое числое)</param>
    void addElementFront(int data)
    {
        if (count == 0) {
            head = new node;
            head->data = data;
            head->next = nullptr;
        }
        else {
            node* tmpPoint = head;
            head = new node;
            head->next = tmpPoint;
            head->data = data;
        }
        count++;
    }
    void addElementRear(int _data) {
        if (count == 0) {
            head = new node;
            head->data = _data;
            head->next = nullptr;
        }
        else {
        node* current = head;
        node* prev = nullptr;
        while (current) {
            prev = current;
            current = current->next;
        }
        node* tmpNode = new node; // создаю временный узел
        tmpNode->next = nullptr;
        tmpNode->data = _data;
        prev->next = tmpNode;
        }
        count++;
    }

    /// <summary>
    /// Вставить элемент в дин. массив
    /// </summary>
    /// <param name="pos">позиция</param>
    /// <param name="data">значение</param>
    void insertElement(int pos, int data) {
        if (count > 0) // if (head)
            if ((pos >= 0) and (pos <= count))
            {
                if (pos == 0) {
                    addElementFront(data);
                }
                if ((pos > 0) and (pos < count)) {
                    int ind = 0;
                    node* current = head;
                    node* prev = nullptr;
                    while(current) {
                        if (ind == pos) {
                            node* tmpPoint = new node;
                            tmpPoint->next = current;
                            tmpPoint->data = data;
                            prev->next = tmpPoint;
                            break;
                        }
                        prev = current;
                        current = current->next;
                        ind++;
                    }
                    count++;
                }
                if (pos == count) {
                    addElementRear(data);
                }
                
            }

    }
    void setElement(int pos, int data) {
        if (count > 0)
            if ((pos >= 0) and (pos < count))
            {
                node* current = head;
                //cout << endl << "__Element:  ";
                int ind = 0;
                while (current) {
                    if (ind == pos)
                        current->data = data;
                    current = current->next;
                    ind++;
                }
            }
    }
    int getElement(int _pos)                        
    {
        int element = -1;                        
        if (count>0)                        
            if ((_pos >= 0) and (_pos < count))                        
            {                        
                node* current = head;
                //cout << endl << "__Element:  ";
                int ind = 0;
                while (current) {
                    if (ind==_pos)
                    {
                        element = current->data;
                        //cout << element;
                        break;
                    }
                    current = current->next;
                    ind++;
                }
            }
        return element;
    }
    void delElement(int _pos) {
        if (count > 0)
            if ((_pos >= 0) and (_pos < count))
            {
                int ind = 0;
                node* current = head;
                node* prev = nullptr;
                if (count>1)
                    while (current) {
                        if (ind == _pos) {
                            node* tmpPoint = current;
                            prev->next = current->next;
                            delete tmpPoint;
                            break;
                        }
                        prev  = current;
                        current = current->next;
                        ind++;
                    }
                else {
                    delete head;
                    head = nullptr;
                }
                count--;
            }
    }
    // компонентную функцию для вывода на экран содержимого объекта;
    void display() {
        node* current = head;
        cout << endl << "__Display";
        while (current) {
            cout << endl << current->data;
            current = current->next;
        }
    }
    int getSize() {
        return count;
    }
    bool operator=(const DinoBaraClass& _other) 
    {
        // очистка текущего массива ( this->)
        node* current = this->head;
        node* prev = nullptr;
        while (current) {
            prev = current;
            current = current->next;
            delete prev;
        }
        this->count = 0;
        // копирование элементов
        current = _other.head;
        while (current) {
            this->addElementRear(current->data);
            current = current->next;
        }
        return true; //return head == other.head && count == other.count;
    } 
    // 5
    // Изменение знака элементов компонентного 
    // массива на противоположный
    //DinoBaraClass operator*() {
    //    node* current = this->head;
    //    while (current) {
    //        current->data = current->data * (-1);
    //        current = current->next;
    //    }
    //    return *this;
    //}
    // 5
    // Изменение знака элементов компонентного 
    // массива на противоположный
    //DinoBaraClass operator-() {
    //    cout << "Yarik samec!";
    //    node* curent = head;
    //    while (curent) {
    //            curent->data = curent->data * (-1);
    //            curent = curent->next;
    //    }
    //    return *this;
    //}
    
    // 5 вариант
    DinoBaraClass operator-() {
        cout << "Kira  =  Egeyskoe more + honda moto + 5 detey ot Dani P";
        node* curent = this->head;
        while (curent) {
                curent->data = curent->data * (-1);
                curent = curent->next;
        }
        return *this;
    }
    //5
    friend bool operator<(DinoBaraClass& _other1, DinoBaraClass& _other2);
    // 5
    bool operator<(DinoBaraClass& _other1, DinoBaraClass& _other2) {
        int sum1=0;
        node* current = _other1.head;
        while (current) {
            sum1 = current->data;
            current = current->next;
        }
        int sum2=0;
        current = _other2.head;
        while (current) {
            sum2 = current->data;
            current = current->next;
        }
        if (sum1 < sum2)
            return true;
        else
            return false;
    };
    // 5 вариант 
    // Глобальная функция: поэлементное целочисленное деление
    DinoBaraClass operator/(DinoBaraClass& _other1, DinoBaraClass& _other2) {
        //минимальный размер из двух массивов
        int size1 = _other1.getSize();
        int size2 = _other2.getSize();
        int minSize = (size1 < size2) ? size1 : size2;
        //результирующий массив такого же размера
        DinoBaraClass result(minSize);
        //поэлементное целочисленное деление
        for (int i = 0; i < minSize; i++) {
            int val1 = _other1.getElement(i);
            int val2 = _other2.getElement(i);
            if (val2 != 0) {
                result.setElement(i, val1 / val2);
            }
            else {
                result.setElement(i, 0); 
                cout << "Предупреждение: деление на ноль в позиции " << i << endl;
            }
        }
        return result;
    }
};