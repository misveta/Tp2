#include "Noteli.h"


NoteList::NoteList() {
    records = nullptr;
    count = 0;
    capacity = 0;

    std::cout << "Вызван конструктор NoteList\n";
}


NoteList::NoteList(const NoteList& other) {
    count = 0;
    capacity = other.capacity;
    records = capacity > 0 ? new NOTE * [capacity] : nullptr;

    try {
        for (int i = 0; i < other.count; i++) {
            records[i] = new NOTE(*other.records[i]);
            count++;
        }
    }
    catch (...) {
        for (int i = 0; i < count; i++) {
            delete records[i];
        }

        delete[] records;
        throw;
    }

    std::cout << "Вызван конструктор копирования NoteList\n";
}

NoteList::~NoteList() {
    for (int i = 0; i < count; i++) {
        delete records[i];
    }

    delete[] records;

    std::cout << "Вызван деструктор NoteList\n";
}


void NoteList::ensureCapacity() {
    if (count >= capacity) {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;

        NOTE** newRecords = new NOTE * [newCapacity];

        for (int i = 0; i < count; i++) {
            newRecords[i] = records[i];
        }

        delete[] records;

        records = newRecords;
        capacity = newCapacity;
    }
}
void NoteList::insertAt(int position, const NOTE& note) {
    if (position < 0 || position > count) {
        throw std::out_of_range("Неверная позиция для вставки");
    }
    ensureCapacity();

    NOTE* newNote = new NOTE(note);

    for (int i = count; i > position; i--) {
        records[i] = records[i - 1];
    }

    records[position] = newNote;
    count++;
}

void NoteList::editAt(int position, const NOTE& note) {
    if (position < 0 || position >= count) {
        throw std::out_of_range("Запись с такой позицией не найдена");
    }

    NOTE* newNote = new NOTE(note);

    delete records[position];
    records[position] = newNote;
}


void NoteList::removeAt(int position) {
    if (position < 0 || position >= count) {
        throw std::out_of_range("Запись с такой позицией не найдена");
    }

    delete records[position];

    for (int i = position; i < count - 1; i++) {
        records[i] = records[i + 1];
    }

    count--;
}


void NoteList::sortAlphabetically() {
    for (int i = 1; i < count; i++) {
        NOTE* key = records[i];
        int j = i - 1;

        while (j >= 0 &&
            (records[j]->getSurname() > key->getSurname() ||
                (records[j]->getSurname() == key->getSurname() &&
                    records[j]->getName() > key->getName()))) {

            records[j + 1] = records[j];
            j--;
        }

        records[j + 1] = key;
    }
}

void NoteList::findByMonth(int month) const {
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Месяц должен быть от 1 до 12");
    }

    bool found = false;

    for (int i = 0; i < count; i++) {
        if (records[i]->getMonth() == month) {
            std::cout << "\n";
            std::cout << *records[i];
            found = true;
        }
    }

    if (!found) {
        std::cout << "Людей с днем рождения в этом месяце нет.\n";
    }
}

void NoteList::printAll() const {
    if (count == 0) {
        std::cout << "Список пуст.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        std::cout << "\nЗапись №" << i + 1 << "\n";
        std::cout << *records[i];
    }
}

int NoteList::getCount() const {
    return count;
}