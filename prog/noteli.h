

#include "NOTE.h"

class NoteList {
private:
    NOTE** records;
    int count;
    int capacity;
    void ensureCapacity();
public:

    NoteList();
    NoteList(const NoteList& other);
    ~NoteList();


    void insertAt(int position, const NOTE& note);
    void editAt(int position, const NOTE& note);
    void removeAt(int position);


    void sortAlphabetically();
    void findByMonth(int month) const;

    void printAll() const;

    int getCount() const;
}; 
