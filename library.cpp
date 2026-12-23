
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// 1. Base Class (Abstraction + Polymorphism)
class LibraryItem {
    protected:
        string title;
        double price;
    public:
        LibraryItem(string t, double p) {
            title = t;
            price = p;
        }
        virtual string getType() = 0;
        virtual double getDiscount() = 0;
        string getTitle() { return title; }
        double getPrice() { return price; }
        virtual ~LibraryItem() {}
};

// 2. Derived Classes (Inheritance + Different Discounts)
class TextBook : public LibraryItem {
    public:
        TextBook(string t, double p) : LibraryItem(t, p) {}
        string getType() { return "TextBook"; }
        double getDiscount() { return price * 0.15; } // 15% off
};

class Novel : public LibraryItem {
    public:
        Novel(string t, double p) : LibraryItem(t, p) {}
        string getType() { return "Novel"; }
        double getDiscount() { return price * 0.10; } // 10% off
};

class Magazine : public LibraryItem {
    public:
        Magazine(string t, double p) : LibraryItem(t, p) {}
        string getType() { return "Magazine"; }
        double getDiscount() { return price * 0.05; } // 5% off
};

// 3. Cart Class (Array + Operator Overloading)
class Cart {
    public:
        LibraryItem* items[50];
        int count;

        Cart() { count = 0; }

        // Add single item
        void operator+=(LibraryItem* item) {
            if (item != NULL && count < 50) {
                items[count] = item;
                count++;
            }
        }

        // Merge another cart into this cart
        void operator+=(Cart& other) {
            for (int i = 0; i < other.count; i++) {
                items[count] = other.items[i];
                count++;
                other.items[i] = NULL; // double delete se bachne ke liye
            }
            other.count = 0;
        }

        void show(string label) {
            cout << "\n--- " << label << " ---\n";
            if (count == 0) {
                cout << "Empty\n";
                return;
            }
            double totalDiscount = 0;
            double finalBill = 0;

            for (int i = 0; i < count; i++) {
                double disc = items[i]->getDiscount();
                double net = items[i]->getPrice() - disc;
                totalDiscount += disc;
                finalBill += net;

                cout << i + 1 << ". " << items[i]->getType() << " | " << items[i]->getTitle()
                    << " | Price: Rs." << items[i]->getPrice()
                    << " | Final: Rs." << net << endl;
            }
            cout << "Discount Saved: Rs." << totalDiscount << " | Final Bill: Rs." << finalBill << endl;
        }

        void clear() {
            for (int i = 0; i < count; i++) {
                delete items[i];
                items[i] = NULL;
            }
            count = 0;
        }
};

// 4. App Class (Menu, File Handling, Checkout)
class LibraryApp {
    private:
        Cart c1, c2;

        LibraryItem* makeItem(string type, string title, double price) {
            if (price < 0) price = 0;
            if (type == "Novel") return new Novel(title, price);
            if (type == "Magazine") return new Magazine(title, price);
            return new TextBook(title, price);
        }

        void addItem(Cart& cart) {
            int typeChoice;
            string title;
            double price;

            cout << "Type (1=TextBook, 2=Novel, 3=Magazine): ";
            cin >> typeChoice;
            cout << "Title (use _ instead of space): ";
            cin >> title;
            cout << "Price: ";
            cin >> price;

            string type = "TextBook";
            if (typeChoice == 2) type = "Novel";
            else if (typeChoice == 3) type = "Magazine";

            cart += makeItem(type, title, price);
        }

        void loadCarts() {
            ifstream file("cart.txt");
            if (!file) return;

            int cartNo;
            string type, title;
            double price;

            while (file >> cartNo >> type >> title >> price) {
                LibraryItem* item = makeItem(type, title, price);
                if (cartNo == 2) c2 += item;
                else c1 += item;
            }
            file.close();
        }

        void saveCarts() {
            ofstream file("cart.txt");
            for (int i = 0; i < c1.count; i++) {
                file << 1 << " " << c1.items[i]->getType() << " "
                    << c1.items[i]->getTitle() << " " << c1.items[i]->getPrice() << endl;
            }
            for (int i = 0; i < c2.count; i++) {
                file << 2 << " " << c2.items[i]->getType() << " "
                    << c2.items[i]->getTitle() << " " << c2.items[i]->getPrice() << endl;
            }
            file.close();
            cout << "Saved to cart.txt\n";
        }

        void clearCartChoice() {
            int opt;
            cout << "Clear which? (1=Cart 1, 2=Cart 2, 3=Both): ";
            cin >> opt;

            if (opt == 1) c1.clear();
            else if (opt == 2) c2.clear();
            else if (opt == 3) { c1.clear(); c2.clear(); }
            cout << "Cleared.\n";
        }

        void checkout() {
            if (c1.count == 0) {
                cout << "Cart 1 is empty.\n";
                return;
            }

            double totalDiscount = 0;
            double finalBill = 0;

            ofstream out("receipt.txt", ios::app);
            out << "--- RECEIPT ---\n";
            for (int i = 0; i < c1.count; i++) {
                double disc = c1.items[i]->getDiscount();
                double net = c1.items[i]->getPrice() - disc;
                totalDiscount += disc;
                finalBill += net;

                out << i + 1 << ". " << c1.items[i]->getType() << " "
                    << c1.items[i]->getTitle() << " - Rs." << net << endl;
            }
            out << "Items: " << c1.count << endl;
            out << "Total Discount Saved: Rs." << totalDiscount << endl;
            out << "Final Bill: Rs." << finalBill << "\n\n";
            out.close();

            cout << "Receipt appended to receipt.txt (Items: " << c1.count
                << ", Saved: Rs." << totalDiscount << ", Bill: Rs." << finalBill << ")\n";
        }

    public:
        void run() {
            loadCarts();
            int choice = 0;

            while (choice != 8) {
                cout << "\n1.Add to Cart 1  2.Add to Cart 2  3.Merge(C1+=C2)  4.Show Both  5.Clear  6.Save Carts  7.Checkout  8.Exit\nChoice: ";
                cin >> choice;

                if (choice == 1) addItem(c1);
                else if (choice == 2) addItem(c2);
                else if (choice == 3) {
                    c1 += c2;
                    cout << "Merged.\n";
                    saveCarts();
                }
                else if (choice == 4) { c1.show("Cart 1"); c2.show("Cart 2"); }
                else if (choice == 5) clearCartChoice();
                else if (choice == 6) saveCarts();
                else if (choice == 7) checkout();
                else if (choice == 8) saveCarts();
            }

            c1.clear();
            c2.clear();
        }
};

int main() {
    LibraryApp app;
    app.run();
    return 0;
}