#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
using namespace std;

// CLASS ITEM (ABSTRACT)
class Item
{
private:
    string id;
    string title;
    string author;

public:
    Item(string id, string title, string author)
        : id(id), title(title), author(author) {}
    virtual ~Item() {}
    string getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    virtual void display() const = 0;
};

// CLASS BOOK
class Book : public Item
{
private:
    int pages;

public:
    Book(string id, string title, string author, int pages)
        : Item(id, title, author), pages(pages) {}
    void display() const override
    {
        cout << "Book - ID: " << getId()
             << ", Title: " << getTitle()
             << ", Author: " << getAuthor()
             << ", Pages: " << pages << endl;
    }
};

// CLASS MAGAZINE
class Magazine : public Item
{
private:
    int issueNumber;

public:
    Magazine(string id, string title, string author, int issueNumber)
        : Item(id, title, author), issueNumber(issueNumber) {}
    void display() const override
    {
        cout << "Magazine - ID: " << getId()
             << ", Title: " << getTitle()
             << ", Author: " << getAuthor()
             << ", Issue Number: " << issueNumber << endl;
    }
};

// CLASS SLOT
class Slot
{
private:
    int index;
    Item *placedItem;

public:
    Slot(int idx) : index(idx), placedItem(nullptr) {}
    bool isEmpty() const { return placedItem == nullptr; }
    void placeItem(Item *item) { placedItem = item; }
    void remove() { placedItem = nullptr; }
    Item *getPlacedItem() const { return placedItem; }
    int getIndex() const { return index; }
};

// CLASS SHELF
class Shelf
{
private:
    string name;
    vector<Slot> slots;

public:
    Shelf(string name, int capacity) : name(name)
    {
        for (int i = 0; i < capacity; ++i)
            slots.emplace_back(i);
    }
    string getName() const { return name; }

    bool placeItem(Item *item)
    {
        for (auto &slot : slots)
        {
            if (slot.isEmpty())
            {
                slot.placeItem(item);
                return true;
            }
        }
        return false;
    }

    int emptyCount() const
    {
        int count = 0;
        for (const auto &slot : slots)
            if (slot.isEmpty())
                count++;
        return count;
    }

    void summary() const
    {
        cout << "Shelf: " << name
             << " (Capacity: " << slots.size()
             << ", Filled: " << slots.size() - emptyCount()
             << ", Empty: " << emptyCount() << ")" << endl;
        for (const auto &slot : slots)
        {
            if (!slot.isEmpty())
            {
                cout << "  Slot #" << slot.getIndex() << ": ";
                slot.getPlacedItem()->display();
            }
        }
    }
};

// CLASS MEMBER
class Member
{
private:
    string memberId;
    string name;
    vector<Item *> loans;

public:
    Member(string id, string n) : memberId(id), name(n) {}
    string getMemberId() const { return memberId; }
    string getName() const { return name; }
    vector<Item *> getLoans() const { return loans; }

    bool borrow(Item *item, vector<Item *> &borrowed)
    {
        if (find(borrowed.begin(), borrowed.end(), item) != borrowed.end())
        {
            cout << "Peminjaman gagal: \"" << item->getTitle()
                 << "\" sudah dipinjam oleh member lain." << endl;
            return false;
        }
        loans.push_back(item);
        borrowed.push_back(item);
        cout << name << " berhasil meminjam: \"" << item->getTitle() << "\"" << endl;
        return true;
    }

    bool giveBack(const string &itemId, vector<Item *> &borrowed)
    {
        for (auto it = loans.begin(); it != loans.end(); ++it)
        {
            if ((*it)->getId() == itemId)
            {
                cout << name << " mengembalikan: \"" << (*it)->getTitle() << "\"" << endl;
                borrowed.erase(remove(borrowed.begin(), borrowed.end(), *it), borrowed.end());
                loans.erase(it);
                return true;
            }
        }
        cout << "Pengembalian gagal: item dengan ID " << itemId << " tidak ditemukan." << endl;
        return false;
    }

    void listLoans() const
    {
        cout << "\nDaftar item yang dipinjam oleh " << name << ":" << endl;
        if (loans.empty())
            cout << "   Tidak ada item yang dipinjam." << endl;
        else
            for (auto *i : loans)
                cout << "   - " << i->getTitle() << " (ID: " << i->getId() << ")" << endl;
    }
};

// CLASS LIBRARY
class Library
{
private:
    vector<unique_ptr<Item>> items;
    vector<Shelf> shelves;
    vector<Member> members;

public:
    void addShelf(string name, int cap)
    {
        shelves.emplace_back(name, cap);
        cout << "Rak \"" << name << "\" ditambahkan (kapasitas: " << cap << ")" << endl;
    }

    void addBook(string id, string title, string author, int pages)
    {
        items.push_back(make_unique<Book>(id, title, author, pages));
    }

    void addMagazine(string id, string title, string author, int issue)
    {
        items.push_back(make_unique<Magazine>(id, title, author, issue));
    }

    bool placeItemToShelf(size_t itemIdx, size_t shelfIdx)
    {
        if (itemIdx >= items.size() || shelfIdx >= shelves.size())
            return false;
        return shelves[shelfIdx].placeItem(items[itemIdx].get());
    }

    void addMember(string id, string name)
    {
        members.emplace_back(id, name);
        cout << "Anggota \"" << name << "\" ditambahkan (ID: " << id << ")" << endl;
    }

    Member *getMemberById(const string &id)
    {
        for (auto &m : members)
            if (m.getMemberId() == id)
                return &m;
        return nullptr;
    }

    Item *findById(const string &id) const
    {
        for (auto &it : items)
            if (it->getId() == id)
                return it.get();
        return nullptr;
    }

    vector<Item *> searchByTitle(const string &title) const
    {
        vector<Item *> res;
        for (auto &it : items)
            if (it->getTitle() == title)
                res.push_back(it.get());
        return res;
    }

    Item *getItemByIndex(int idx)
    {
        if (idx >= 0 && (size_t)idx < items.size())
            return items[idx].get();
        return nullptr;
    }

    int getItemCount() const { return items.size(); }

    vector<Shelf> &getShelves() { return shelves; }

    void report(const vector<Item *> &borrowed) const
    {
        cout << "\n"
             << string(70, '=') << endl;
        cout << "              RINGKASAN PERPUSTAKAAN" << endl;
        cout << string(70, '=') << endl;
        cout << "Total item: " << items.size() << endl;
        cout << "Total rak: " << shelves.size() << endl;
        cout << "Total member: " << members.size() << endl;

        cout << "\nDaftar isi rak:\n";
        for (const auto &s : shelves)
            s.summary();

        cout << "\nSlot kosong tiap rak:\n";
        for (const auto &s : shelves)
            cout << "  " << s.getName() << ": " << s.emptyCount() << " slot kosong" << endl;

        cout << "\nDaftar item yang sedang dipinjam:\n";
        if (borrowed.empty())
            cout << "  Tidak ada item yang dipinjam." << endl;
        else
            for (auto *i : borrowed)
                cout << "  " << i->getTitle() << " (ID: " << i->getId() << ")" << endl;

        cout << string(70, '=') << endl;
    }
};

// CLASS MAIN
int main()
{
    cout << string(70, '=') << endl;
    cout << "        SISTEM PERPUSTAKAAN - SKENARIO PENGUJIAN" << endl;
    cout << string(70, '=') << endl;

    // 1. SETUP LIBRARY
    cout << "\n[1] SETUP LIBRARY\n";
    Library library;
    library.addShelf("Rak Buku Teknis", 5);
    library.addShelf("Rak Majalah Teknologi", 4);
    library.addShelf("Rak Publikasi Umum", 3);

    library.addBook("B001", "Pemrograman C++", "Bjarne Stroustrup", 1376);
    library.addBook("B002", "Data Structures and Algorithm", "Mark Allen Weiss", 600);
    library.addBook("B003", "Clean Code", "Robert C. Martin", 464);
    library.addBook("B004", "Design Patterns", "Gang of Four", 395);

    library.addMagazine("M001", "Tech Monthly", "Tech Publisher", 101);
    library.addMagazine("M002", "Science Today", "Science Press", 202);
    library.addMagazine("M003", "Programming Weekly", "Dev Media", 303);
    library.addMagazine("M004", "AI Review", "AI Publishing", 404);
    library.addMagazine("M005", "Code Magazine", "Code Corp", 505);
    library.addMagazine("M006", "Developer's Digest", "Dev House", 606);

    cout << "Total item: " << library.getItemCount() << endl;

    // 2. PENEMPATAN
    cout << "\n[2] PENEMPATAN ITEM KE RAK\n";
    for (int i = 0; i < 4; i++)
        library.placeItemToShelf(i, 0);
    for (int i = 4; i < 8; i++)
        library.placeItemToShelf(i, 1);
    for (int i = 8; i < 10; i++)
        library.placeItemToShelf(i, 2);

    for (auto &s : library.getShelves())
        cout << "   " << s.getName() << ": " << s.emptyCount() << " slot kosong" << endl;

    // 3. PENCARIAN
    cout << "\n[3] PENCARIAN\n";
    auto foundByTitle = library.searchByTitle("Clean Code");
    if (!foundByTitle.empty())
    {
        cout << "Ditemukan berdasarkan judul: ";
        foundByTitle[0]->display();
    }
    Item *foundById = library.findById("B002");
    if (foundById)
    {
        cout << "Ditemukan berdasarkan ID: ";
        foundById->display();
    }

    // 4. PEMINJAMAN & PENGEMBALIAN
    cout << "\n[4] PEMINJAMAN DAN PENGEMBALIAN\n";
    library.addMember("MEM001", "Member A");
    library.addMember("MEM002", "Member B");

    Member *mA = library.getMemberById("MEM001");
    Member *mB = library.getMemberById("MEM002");

    vector<Item *> borrowed;
    Item *book1 = library.getItemByIndex(0); // B001
    Item *book2 = library.getItemByIndex(1); // B002

    cout << "\nMember A meminjam dua buku:" << endl;
    mA->borrow(book1, borrowed);
    mA->borrow(book2, borrowed);

    cout << "\nMember B mencoba meminjam buku yang sama:" << endl;
    mB->borrow(book1, borrowed); // gagal

    cout << "\nMember A mengembalikan satu buku:" << endl;
    mA->giveBack("B001", borrowed);

    cout << "\nMember B meminjam buku yang baru dikembalikan:" << endl;
    mB->borrow(book1, borrowed); // berhasil

    mA->listLoans();
    mB->listLoans();

    // 5. RINGKASAN
    cout << "\n[5] RINGKASAN\n";
    library.report(borrowed);

    cout << "\nProgram selesai dijalankan.\n";
    return 0;
}