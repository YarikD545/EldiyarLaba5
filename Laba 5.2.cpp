#include <iostream>
#include <cstdlib>  
#include <ctime>   
using namespace std;

class MyVector {
private:
    int* data;
    int size;
    int capacity;

    // Приватный метод: проверка и увеличение capacity
    void EnsureCapacity(int need) {
        if (need <= capacity) {
            return;
        }

        int newCapacity = static_cast<int>(capacity * 1.5) + 1;
        if (newCapacity < need) {
            newCapacity = need;
        }

        int* newData = new int[newCapacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;

        data = newData;
        capacity = newCapacity;
    }

public:
    // Конструктор по умолчанию (capacity = 10, size = 0)
    MyVector() {
        capacity = 10;
        size = 0;
        data = new int[capacity];

        for (int i = 0; i < capacity; i++) {
            data[i] = 0;
        }
    }

    // Параметризированный конструктор (задаёт capacity)
    MyVector(int cap) {
        capacity = cap;
        size = 0;
        data = new int[capacity];
        for (int i = 0; i < capacity; i++) {
            data[i] = 0;
        }
    }

    // Конструктор копирования
    MyVector(const MyVector& other) {
        // Копируем поля
        capacity = other.capacity;
        size = other.size;
        data = new int[capacity];

        // Копируем элементы
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    // Деструктор (освобождаем память) 
    ~MyVector() {
        delete[] data;
    }

    // Геттеры (сеттера для size нет!)
    int getSize() const {
        return size;
    }

    int getCapacity() const {
        return capacity;
    }

    // Print - вывод всех элементов
    void Print() const {
        cout << "[";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) {
                cout << ", ";
            }
        }
        cout << "]";
    }

    // PushBack - добавление в конец
    void PushBack(int value) {
        EnsureCapacity(size + 1);
        data[size] = value;
        size++;
    }

    // PushFront - добавление в начало
    void PushFront(int value) {
        EnsureCapacity(size + 1);

        // Сдвигаем все элементы вправо
        for (int i = size; i > 0; i--) {
            data[i] = data[i - 1];
        }

        data[0] = value;
        size++;
    }

    // Insert - вставка по индексу
    void Insert(int index, int value) {
        if (index < 0 || index > size) {
            cout << "Ошибка: индекс вне диапазона!" << endl;
            return;
        }

        EnsureCapacity(size + 1);

        // Сдвигаем элементы вправо от index
        for (int i = size; i > index; i--) {
            data[i] = data[i - 1];
        }

        data[index] = value;
        size++;
    }

    // RemoveAt - удаление по индексу
    void RemoveAt(int index) {
        if (index < 0 || index >= size) {
            cout << "Ошибка: индекс вне диапазона!" << endl;
            return;
        }

        // Сдвигаем элементы влево
        for (int i = index; i < size - 1; i++) {
            data[i] = data[i + 1];
        }

        size--;
    }

    // Remove - удаление элемента(ов) по значению
    void Remove(int value, bool removeAll = true) {
        if (removeAll) {
            // Удаляем все вхождения
            int i = 0;
            while (i < size) {
                if (data[i] == value) {
                    RemoveAt(i);
                }
                else {
                    i++;
                }
            }
        }
        else {
            // Удаляем только первое вхождение
            for (int i = 0; i < size; i++) {
                if (data[i] == value) {
                    RemoveAt(i);
                    break;
                }
            }
        }
    }

    // PopFront - удаление первого элемента
    void PopFront() {
        if (size > 0) {
            RemoveAt(0);
        }
    }

    // PopBack - удаление последнего элемента
    void PopBack() {
        if (size > 0) {
            size--;
        }
    }

    // Clear - обнуление массива
    void Clear() {
        for (int i = 0; i < size; i++) {
            data[i] = 0;
        }
        size = 0;
    }

    // IsEmpty - проверка на пустоту
    bool IsEmpty() const {
        return size == 0;
    }

    // TrimToSize - подгоняем capacity под size
    void TrimToSize() {
        if (capacity == size) {
            return;
        }

        int* newData = new int[size];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = size;
    }

    // IndexOf - поиск слева направо
    int IndexOf(int value) const {
        for (int i = 0; i < size; i++) {
            if (data[i] == value) {
                return i;
            }
        }
        return -1;
    }

    // LastIndexOf - поиск справа налево
    int LastIndexOf(int value) const {
        for (int i = size - 1; i >= 0; i--) {
            if (data[i] == value) {
                return i;
            }
        }
        return -1;
    }

    // Reverse - изменение порядка на противоположный
    void Reverse() {
        for (int i = 0; i < size / 2; i++) {
            int temp = data[i];
            data[i] = data[size - 1 - i];
            data[size - 1 - i] = temp;
        }
    }

    // SortAsc - сортировка по возрастанию
    void SortAsc() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - 1 - i; j++) {
                if (data[j] > data[j + 1]) {
                    int temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
    }

    // SortDesc - сортировка по убыванию
    void SortDesc() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - 1 - i; j++) {
                if (data[j] < data[j + 1]) {
                    int temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
    }

    // Shuffle - случайное перемешивание
    void Shuffle() {
        srand(static_cast<unsigned int>(time(nullptr)));
        for (int i = size - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = data[i];
            data[i] = data[j];
            data[j] = temp;
        }
    }

    // RandomFill - заполнение случайными значениями
    void RandomFill(int minVal = 0, int maxVal = 100) {
        srand(static_cast<unsigned int>(time(nullptr)));
        for (int i = 0; i < size; i++) {
            data[i] = minVal + rand() % (maxVal - minVal + 1);
        }
    }

    // Equals - сравнение с другим вектором
    bool Equals(const MyVector* other) const {
        if (other == nullptr) return false;
        if (size != other->size) return false;

        for (int i = 0; i < size; i++) {
            if (data[i] != other->data[i]) {
                return false;
            }
        }
        return true;
    }

    // GetElementAt - получение элемента по индексу
    int GetElementAt(int index) const {
        if (index < 0 || index >= size) {
            cout << "Ошибка: индекс вне диапазона!" << endl;
            return 0;
        }
        return data[index];
    }

    // Clone - создание точной копии
    MyVector* Clone() const {
        MyVector* newVector = new MyVector(capacity);
        newVector->size = size;
        for (int i = 0; i < size; i++) {
            newVector->data[i] = data[i];
        }
        return newVector;
    }

    // Перегрузка оператора =
    MyVector& operator=(const MyVector& other) {
        if (this == &other) {
            return *this;
        }
        delete[] data;

        // Копируем поля
        capacity = other.capacity;
        size = other.size;
        data = new int[capacity];

        // Копируем элементы
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }

        return *this;
    }

    // Перегрузка оператора []
    int& operator[](int index) {
        if (index < 0 || index >= size) {
            cout << "Ошибка: индекс вне диапазона!" << endl;
            return data[0];
        }
        return data[index];
    }

    // Перегрузка оператора ==
    bool operator==(const MyVector& other) const {
        if (size != other.size) return false;

        for (int i = 0; i < size; i++) {
            if (data[i] != other.data[i]) {
                return false;
            }
        }
        return true;
    }

    // Дружественные функции для перегрузки >> и <<
    friend ostream& operator<<(ostream& os, const MyVector& vec);
    friend istream& operator>>(istream& is, MyVector& vec);
};

// Перегрузка оператора << (вывод)
ostream& operator<<(ostream& os, const MyVector& vec) {
    os << "[";
    for (int i = 0; i < vec.size; i++) {
        os << vec.data[i];
        if (i < vec.size - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

// Перегрузка оператора >> (ввод)
istream& operator>>(istream& is, MyVector& vec) {
    int value;
    cout << "Введите элемент: ";
    is >> value;
    vec.PushBack(value);
    return is;
}

int main() {
    setlocale(LC_ALL, "RU");

    // 1. Конструктор по умолчанию
    cout << "1. Конструктор по умолчанию: ";
    MyVector v1;
    cout << "size=" << v1.getSize() << ", capacity=" << v1.getCapacity() << endl;

    // 2. PushBack
    cout << "\n2. Добавление элементов (PushBack):" << endl;
    v1.PushBack(10);
    v1.PushBack(20);
    v1.PushBack(30);
    cout << "   После добавления: ";
    v1.Print();
    cout << " (size=" << v1.getSize() << ")" << endl;

    // 3. PushFront
    cout << "\n3. PushFront(5): ";
    v1.PushFront(5);
    v1.Print();
    cout << endl;

    // 4. Insert
    cout << "\n4. Insert(2, 15): ";
    v1.Insert(2, 15);
    v1.Print();
    cout << endl;

    // 5. RemoveAt
    cout << "\n5. RemoveAt(3): ";
    v1.RemoveAt(3);
    v1.Print();
    cout << endl;

    // 6. PopFront и PopBack
    cout << "\n6. PopFront() и PopBack(): ";
    v1.PopFront();
    v1.PopBack();
    v1.Print();
    cout << endl;

    // 7. IndexOf и LastIndexOf
    cout << "\n7. Поиск элементов:" << endl;
    cout << "   IndexOf(20) = " << v1.IndexOf(20) << endl;
    cout << "   LastIndexOf(20) = " << v1.LastIndexOf(20) << endl;

    // 8. Reverse
    cout << "\n8. Reverse(): ";
    v1.Reverse();
    v1.Print();
    cout << endl;

    // 9. SortAsc и SortDesc
    MyVector v2;
    v2.PushBack(5);
    v2.PushBack(2);
    v2.PushBack(8);
    v2.PushBack(1);
    v2.PushBack(9);
    cout << "\n9. Сортировка:" << endl;
    cout << "   Исходный: ";
    v2.Print();
    cout << endl;

    v2.SortAsc();
    cout << "   SortAsc:  ";
    v2.Print();
    cout << endl;

    v2.SortDesc();
    cout << "   SortDesc: ";
    v2.Print();
    cout << endl;

    // 10. Shuffle
    cout << "\n10. Shuffle(): ";
    v2.Shuffle();
    v2.Print();
    cout << endl;

    // 11. Clear и IsEmpty
    cout << "\n11. Clear() и IsEmpty(): ";
    v2.Clear();
    cout << "После очистки IsEmpty = " << (v2.IsEmpty() ? "true" : "false") << endl;

    // 12. Конструктор копирования
    cout << "\n12. Конструктор копирования: ";
    MyVector v3(5);
    v3.PushBack(1);
    v3.PushBack(2);
    v3.PushBack(3);

    MyVector v4 = v3;
    v4.Print();
    cout << endl;

    // 13. Оператор []
    cout << "\n13. Оператор []: v3[1] = " << v3[1] << endl;

    // 14. Оператор ==
    cout << "\n14. Оператор ==: ";
    cout << "v3 == v4? " << (v3 == v4 ? "true" : "false") << endl;

    // 15. Оператор <<
    cout << "\n15. Оператор <<: " << v3 << endl;

    return 0;
}