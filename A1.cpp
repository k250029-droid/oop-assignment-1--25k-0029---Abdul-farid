#include <iostream>
#include <string>
using namespace std;

class Engine {
private:
    int horsepower;
    string fuelType;
    double displacement;
    string transmission;
    bool isHybrid;

public:
    Engine() : horsepower(0), fuelType("Petrol"), displacement(0.0),
               transmission("Manual"), isHybrid(false) {}

    Engine(int hp, string fuel, double cc, string trans, bool hybrid)
        : horsepower(hp), fuelType(fuel), displacement(cc),
          transmission(trans), isHybrid(hybrid) {}

    void start() const {
        cout << "Engine started. (" << horsepower << " HP, "
             << fuelType << ", " << displacement << "L)\n";
    }

    void printSpecs() const {
        cout << "  Engine  -> " << horsepower << " HP | "
             << fuelType << " | " << displacement << "L | "
             << transmission << (isHybrid ? " | Hybrid" : "") << "\n";
    }

    int getHP() const { return horsepower; }
    void setHP(int hp) { horsepower = hp; }
};

class Vehicle {
private:
    int id;
    string brand;
    string model;
    int year;
    double price;
    double mileage;
    Engine engine;

public:
    Vehicle() : id(0), year(0), price(0.0), mileage(0.0) {}

    Vehicle(int id, string brand, string model, int year,
            double price, double mileage, Engine eng)
        : id(id), brand(brand), model(model), year(year),
          price(price), mileage(mileage), engine(eng) {}

    void display() const {
        cout << "  [ID:" << id << "] " << year << " " << brand
             << " " << model << "\n"
             << "  Price   -> Rs." << price
             << "  |  Mileage: " << mileage << " km\n";
        engine.printSpecs();
    }

    void setPrice(double p) { price = p; }
    void setMileage(double m) { mileage = m; }
    string getBrand() const { return brand; }
    double getPrice() const { return price; }
    int getID() const { return id; }
};

class User {
protected:
    int userID;
    string name;
    string email;
    string password;
    string phone;

public:
    User() : userID(0) {}

    User(int id, string name, string email, string pass, string phone)
        : userID(id), name(name), email(email),
          password(pass), phone(phone) {}

    virtual void showProfile() const {
        cout << "[User #" << userID << "] " << name
             << " | " << email << " | " << phone << "\n";
    }

    void login() const {
        cout << name << " logged in successfully.\n";
    }

    string getName() const { return name; }
    virtual ~User() {}
};

class Buyer : public User {
private:
    Vehicle* favorites[5];
    int favCount;
    double walletBalance;

public:
    Buyer() : User(), favCount(0), walletBalance(0.0) {}

    Buyer(int id, string name, string email, string pass,
          string phone, double balance)
        : User(id, name, email, pass, phone),
          favCount(0), walletBalance(balance) {}

    bool addFavorite(Vehicle* v) {
        if (favCount >= 5) {
            cout << "Favorites list is full.\n";
            return false;
        }
        favorites[favCount++] = v;
        cout << "Added to favorites.\n";
        return true;
    }

    void viewFavorites() const {
        if (favCount == 0) {
            cout << name << " has no saved vehicles.\n";
            return;
        }
        cout << "\n--- " << name << "'s Favorites ---\n";
        for (int i = 0; i < favCount; i++)
            favorites[i]->display();
    }

    void topUp(double amount) {
        walletBalance += amount;
        cout << "Rs." << amount << " added. New balance: Rs."
             << walletBalance << "\n";
    }

    void messageSellerAbout(const Vehicle& v) const {
        cout << name << " sent a message about vehicle ID "
             << v.getID() << ".\n";
    }

    void showProfile() const override {
        User::showProfile();
        cout << "  Wallet balance: Rs." << walletBalance << "\n";
    }
};

class Seller : public User {
private:
    Vehicle listings[5];
    int listingCount;
    double rating;

public:
    Seller() : User(), listingCount(0), rating(0.0) {}

    Seller(int id, string name, string email, string pass, string phone)
        : User(id, name, email, pass, phone),
          listingCount(0), rating(0.0) {}

    bool addListing(Vehicle v) {
        if (listingCount >= 5) {
            cout << "Listing limit reached.\n";
            return false;
        }
        listings[listingCount++] = v;
        cout << "Vehicle listed successfully.\n";
        return true;
    }

    void viewListings() const {
        if (listingCount == 0) {
            cout << name << " has no active listings.\n";
            return;
        }
        cout << "\n--- " << name << "'s Listings ---\n";
        for (int i = 0; i < listingCount; i++)
            listings[i].display();
    }

    void updateRating(double r) {
        rating = r;
        cout << name << "'s rating updated to " << rating << "/5\n";
    }

    void showProfile() const override {
        User::showProfile();
        cout << "  Rating: " << rating << "/5"
             << " | Listings: " << listingCount << "\n";
    }

    int getListingCount() const { return listingCount; }
};

class Admin : public User {
private:
    static const string ROLE;

public:
    Admin(int id, string name, string email, string pass, string phone)
        : User(id, name, email, pass, phone) {}

    void approveListing(int listingID) const {
        cout << "[" << ROLE << "] Listing #" << listingID
             << " approved by " << name << ".\n";
    }

    void removeListing(int listingID) const {
        cout << "[" << ROLE << "] Listing #" << listingID
             << " has been removed.\n";
    }

    void suspendUser(const User& u) const {
        cout << "[" << ROLE << "] " << u.getName()
             << "'s account has been suspended.\n";
    }

    void viewReports() const {
        cout << "[" << ROLE << "] Loading platform reports...\n";
    }
};

const string Admin::ROLE = "ADMIN";

class Marketplace {
private:
    static int totalUsers;
    static int totalListings;
    User* users[10];
    int userCount;
    string name;

public:
    Marketplace(string name) : name(name), userCount(0) {}

    void registerUser(User* u) {
        if (userCount >= 10) {
            cout << "Platform is at user capacity.\n";
            return;
        }
        users[userCount++] = u;
        totalUsers++;
        cout << u->getName() << " registered on " << name << ".\n";
    }

    void listAllUsers() const {
        cout << "\n=== Registered Users on " << name << " ===\n";
        for (int i = 0; i < userCount; i++)
            users[i]->showProfile();
    }

    void searchByBrand(const string& brand) const {
        cout << "Searching listings for brand: " << brand << "...\n";
    }

    static int getTotalUsers() { return totalUsers; }
    static int getTotalListings() { return totalListings; }
};

int Marketplace::totalUsers = 0;
int Marketplace::totalListings = 0;

int main() {
    Engine e1(150, "Petrol", 1.8, "Automatic", false);
    Vehicle v1(1, "Toyota", "Corolla", 2020, 3500000, 50000, e1);
    Engine e2(180, "Hybrid", 2.0, "CVT", true);
    Vehicle v2(2, "Honda", "Insight", 2022, 5200000, 12000, e2);

    Seller s1(101, "Ali", "ali@gmail.com", "ali123", "0300-1234567");
    s1.addListing(v1);
    s1.addListing(v2);
    s1.updateRating(4.7);

    Buyer b1(201, "Ahmed", "ahmed@gmail.com", "ahmed111", "0311-9876543", 500000.0);
    b1.addFavorite(&v1);
    b1.messageSellerAbout(v1);
    b1.topUp(100000);

    Admin a1(301, "Zara", "admin@carmarket.pk", "securePass", "0322-0000011");

    Marketplace market("PakWheels Clone");
    market.registerUser(&s1);
    market.registerUser(&b1);

    cout << "\n";
    s1.login();
    s1.viewListings();

    cout << "\n";
    b1.login();
    b1.viewFavorites();

    cout << "\n";
    a1.approveListing(1);
    a1.viewReports();

    cout << "\n";
    market.listAllUsers();

    cout << "\nTotal registered users: " << Marketplace::getTotalUsers() << "\n";

    return 0;
}